#include <IndustrialGpu.h>
#include <IndustrialProcessing.h>
#include <math.h>
#include <stdio.h>

#define CHECK(expr) do { if(!(expr)){fprintf(stderr,"GPU check failed at %d\n",__LINE__);return 1;} } while(0)

static int run(int backend,int required) {
    IGP_Handle d=0,src=0,data=0,w=0,logits=0,result=0;
    IGP_Info info;
    int rc=IGP_Create(backend,&d);
    if(!required && rc==IGP_UNAVAILABLE){puts("Hardware unavailable");return 0;}
    CHECK(!rc && !IGP_Query(d,&info) && info.software==(uint32_t)backend);
    printf("Compute %ls\n",info.name);
    enum { width=17,height=13,n=width*height,classes=19 };
    unsigned char img[3*n];
    float cpu[3*n],gpu[3*n],weights[n*classes],reference[3*classes],scores[3*classes];
    float mean[]={.4f,.5f,.6f},sd[]={.1f,.2f,.3f},invalid[]={0,1,1};
    for(int i=0;i<3*n;i++)img[i]=(unsigned char)(i*13);
    for(int i=0;i<n*classes;i++)weights[i]=(i%17-8)/128.f;
    CHECK(IGP_Allocate(d,0,&src)==IR_ARGUMENT);
    CHECK(!IGP_Allocate(d,sizeof img,&src) && !IGP_Allocate(d,sizeof gpu,&data));
    CHECK(!IGP_Allocate(d,sizeof weights,&w) && !IGP_Allocate(d,sizeof scores,&logits));
    CHECK(!IGP_Allocate(d,sizeof scores,&result));
    CHECK(IGP_Read(d,data,gpu,sizeof gpu)==IR_ARGUMENT);
    CHECK(IGP_Write(d,src,img,sizeof img-1)==IR_BUFFER);
    CHECK(!IGP_Write(d,src,img,sizeof img) && !IGP_Write(d,w,weights,sizeof weights));
    CHECK(IGP_Prepare(d,src,width,height,0,mean,invalid,data)==IR_ARGUMENT);
    CHECK(IGP_Prepare(d,src,width+1,height,0,mean,sd,data)==IR_BUFFER);
    CHECK(!IGP_Prepare(d,src,width,height,1,mean,sd,data));
    CHECK(!IGP_MatMul(d,data,w,3,n,classes,logits));
    CHECK(!IGP_Activate(d,logits,IGP_SIGMOID,0,result));
    CHECK(!IGP_Query(d,&info) && info.dispatches==3 && !info.downloads && info.uploads==sizeof img+sizeof weights);
    CHECK(!IX_Prepare(img,sizeof img,width,height,1,mean,sd,cpu,3*n));
    CHECK(!IX_MatMul(cpu,3*n,weights,n*classes,3,n,classes,reference,3*classes));
    CHECK(IGP_Read(d,result,scores,sizeof scores-1)==IR_BUFFER);
    CHECK(!IGP_Read(d,result,scores,sizeof scores));
    CHECK(!IGP_Read(d,data,gpu,sizeof gpu));
    for(int i=0;i<3*n;i++)CHECK(fabs(gpu[i]-cpu[i])<2e-6);
    double error=0;
    for(int i=0;i<3*classes;i++){
        double delta=fabs(scores[i]-1/(1+exp(-reference[i])));
        CHECK(delta<2e-5);
        if(delta>error)error=delta;
    }
    printf("max abs difference %.9g\n",error);
    CHECK(IGP_Activate(d,result,IGP_RELU,0,result)==IR_ARGUMENT);
    CHECK(!IGP_Activate(d,logits,IGP_RELU,0,result) && !IGP_Read(d,result,scores,sizeof scores));
    for(int i=0;i<3*classes;i++)CHECK(fabs(scores[i]-fmax(0,reference[i]))<2e-5);
    CHECK(!IGP_Activate(d,result,IGP_THRESHOLD,-1,logits) && !IGP_Read(d,logits,scores,sizeof scores));
    for(int i=0;i<3*classes;i++)CHECK(scores[i]==1);
    CHECK(!IGP_Free(d,src) && IGP_Free(d,src)==IR_ARGUMENT);
    CHECK(!IGP_Close(d) && IGP_Query(d,&info)==IR_ARGUMENT);
    return 0;
}
int main(int argc,char** argv){
    CHECK(!run(IGP_WARP,1));
    CHECK(!run(IGP_HARDWARE,argc>1));
    puts("GPU C client passed");
    return 0;
}
