#include <IndustrialGpuAI.h>
#include <IndustrialProcessing.h>
#include <math.h>
#include <stdio.h>

#define REQUIRE(expr) do { if(!(expr)){fprintf(stderr,"Inference failed at %d\n",__LINE__);return 1;} } while(0)

static int compare(IGP_Handle d,const wchar_t* path,int side,int classes){
    IX_Handle host=0;
    IGP_Handle net=0;
    int n=side*side*3;
    static float input[2*224*224*3];
    float cpu[14],gpu[14],single[7];
    for(int i=0;i<2*n;i++)input[i]=(float)((i*37)%251)/250.f;
    input[0]=0;input[n]=1;
    REQUIRE(!IX_OpenModel(path,classes,side,&host));
    REQUIRE(!IGA_Open(d,path,classes,side,&net));
    REQUIRE(!IX_Predict(host,input,2*n,2,cpu,2*classes));
    REQUIRE(IGA_Predict(d,net,input,2*n,2,gpu,2*classes-1)==IR_BUFFER);
    REQUIRE(!IGA_Predict(d,net,input,2*n,2,gpu,2*classes));
    REQUIRE(IGA_Reload(d,net,L"missing-test.bin")==IR_ERROR);
    REQUIRE(!IGA_Predict(d,net,input+n,n,1,single,classes));
    double worst=0;
    for(int i=0;i<2*classes;i++){
        double error=fabs(cpu[i]-gpu[i]);
        if(error>worst)worst=error;
        if(i>=classes)REQUIRE(fabs(gpu[i]-single[i-classes])<0.0001);
    }
    printf("%d classes %dx%d max logit delta %.9g\n",classes,side,side,worst);
    REQUIRE(worst<0.0005);
    REQUIRE(!IGA_Reload(d,net,path));
    REQUIRE(!IGA_Predict(d,net,input,n,1,single,classes));
    for(int i=0;i<classes;i++)REQUIRE(fabs(cpu[i]-single[i])<0.0005);
    REQUIRE(!IGA_Close(d,net) && IGA_Close(d,net)==IR_ARGUMENT && !IX_CloseModel(host));
    return 0;
}

static int check(int backend,int fixtures){
    IGP_Handle device=0,net=0,source=0,tensor=0,result=0;
    int rc=IGP_Create(backend,&device);
    if(!fixtures && rc==IGP_UNAVAILABLE)return 0;
    REQUIRE(!rc);
    IGP_Info before,after;
    IGA_Info info;
    REQUIRE(!IGA_Demo(device,&net));
    REQUIRE(!IGA_Query(device,net,&info) && info.synthetic && info.classes==2 && info.stages==54);
    unsigned char rgb[32*32*3]={0};
    float logits[2];
    REQUIRE(!IGP_Allocate(device,sizeof rgb,&source));
    REQUIRE(!IGP_Allocate(device,4*sizeof rgb,&tensor));
    REQUIRE(!IGP_Allocate(device,sizeof logits,&result));
    REQUIRE(IGA_Run(device,net,tensor,1,result)==IR_ARGUMENT);
    REQUIRE(IGA_Run(device,net,tensor,0,result)==IR_ARGUMENT);
    for(int red=0;red<2;red++){
        for(int i=0;i<1024;i++)rgb[3*i]=(unsigned char)(red*255);
        REQUIRE(!IGP_Write(device,source,rgb,sizeof rgb));
        REQUIRE(!IGP_Query(device,&before));
        REQUIRE(!IGP_Prepare(device,source,32,32,0,NULL,NULL,tensor));
        REQUIRE(!IGA_Run(device,net,tensor,1,result));
        REQUIRE(!IGP_Query(device,&after) && after.dispatches==before.dispatches+55);
        REQUIRE(after.downloads==before.downloads && after.uploads==before.uploads);
        REQUIRE(!IGP_Read(device,result,logits,sizeof logits));
        REQUIRE(isfinite(logits[0]) && isfinite(logits[1]) && (logits[0]>logits[1])==red);
    }
    REQUIRE(!IGA_Query(device,net,&info) && info.images==2 && info.scratchBytes>0);
    REQUIRE(!IGA_Close(device,net));
    printf("Inference %ls\n",after.name);
    if(fixtures){
        REQUIRE(!compare(device,L"test-model.bin",32,2));
        REQUIRE(!compare(device,L"dense.bin",33,7));
        if(backend==IGP_HARDWARE)REQUIRE(!compare(device,L"dense.bin",224,7));
    }
    REQUIRE(!IGP_Close(device) && IGA_Query(device,net,&info)==IR_ARGUMENT);
    return 0;
}

int main(int argc,char** argv){
    REQUIRE(!check(IGP_WARP,argc>1));
    REQUIRE(!check(IGP_HARDWARE,argc>1));
    puts("AI device client passed");
    return 0;
}
