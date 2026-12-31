#include <IndustrialSpatial.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#define CHECK(e) do {if(!(e)){fprintf(stderr,"Spatial failed at %d\n",__LINE__);return 1;}} while(0)

static int sweep(IGP_Handle d){
    /* Exercise every possible winning lane in a single frame. */
    enum { P=256*256 };
    static float input[3*P],rows[256*6];
    IGP_Handle net=0,x=0,y=0,z=0;
    CHECK(!IGS_Demo(d,256,256,&net));
    for(int k=0;k<256;k++)input[(k/16)*17*256+(k%16)*17]=1.f;
    CHECK(!IGP_Allocate(d,sizeof input,&x) && !IGP_Allocate(d,sizeof rows,&y) && !IGP_Allocate(d,P*4,&z));
    CHECK(!IGP_Write(d,x,input,sizeof input) && !IGS_Run(d,net,x,1,y,z));
    CHECK(!IGP_Read(d,y,rows,sizeof rows));
    for(int k=0;k<256;k++){
        float* r=rows+6*k;
        CHECK(r[0]==(k%16)*17+.5f && r[1]==(k/16)*17+.5f);
        CHECK(r[2]==23 && r[3]==23 && r[4]>.99f && r[5]<.01f);
    }
    CHECK(!IGS_Close(d,net) && !IGP_Free(d,x) && !IGP_Free(d,y) && !IGP_Free(d,z));
    return 0;
}

static int run(int backend,int required){
    enum { W=35,H=19,P=W*H,T=6 };
    IGP_Handle d=0,m=0,x=0,y=0,z=0;
    IGP_Info a,b;
    IGS_Info info;
    IGS_Box boxes[T];
    float input[6*P]={0},heads[2*T*6]={0};
    uint32_t mask[2*P],n=0;
    int rc=IGP_Create(backend,&d);
    if(!required && rc==IGP_UNAVAILABLE)return 0;
    CHECK(!rc && !sweep(d));
    CHECK(!IGS_Demo(d,W,H,&m));
    CHECK(!IGS_Query(d,m,&info) && info.tiles==T && info.weightCount==83 && info.headCount==36);
    CHECK(!IGP_Allocate(d,sizeof input,&x) && !IGP_Allocate(d,sizeof heads,&y) && !IGP_Allocate(d,sizeof mask,&z));
    CHECK(IGS_Run(d,m,x,2,y,z)==IR_ARGUMENT);
    input[0]=1;input[2*P+P-1]=.9f;input[3*P+16]=.8f;
    CHECK(!IGP_Write(d,x,input,sizeof input) && !IGP_Query(d,&a));
    CHECK(IGS_Run(d,m,x,1,y,z)==IR_BUFFER && IGS_Run(d,m,x,2,y,y)==IR_ARGUMENT);
    CHECK(!IGS_Run(d,m,x,2,y,z) && !IGP_Query(d,&b));
    CHECK(b.dispatches==a.dispatches+1 && b.uploads==a.uploads && b.downloads==a.downloads);
    CHECK(!IGP_Read(d,y,heads,sizeof heads) && !IGP_Read(d,z,mask,sizeof mask));
    for(int i=0;i<2*P;i++){
        int q=i/P*3*P+i%P;
        float r=input[q]-input[q+P],blue=input[q+2*P]-input[q+P];
        CHECK(mask[i]==(r>.25f?1u:blue>.25f?2u:0u));
    }
    CHECK(IGS_Decode(&info.spec,heads,36,.5f,.4f,NULL,0,&n)==IR_BUFFER && n==2);
    CHECK(!IGS_Decode(&info.spec,heads,36,.5f,.4f,boxes,T,&n) && n==2);
    CHECK(boxes[0].label==1 && boxes[0].left==0 && boxes[0].top==0 && boxes[0].right==12);
    CHECK(boxes[1].label==2 && boxes[1].right==W && boxes[1].bottom==H);
    CHECK(fabs(boxes[0].score-1/(1+exp(-5.)))<1e-6);
    CHECK(!IGS_Decode(&info.spec,heads+36,36,.5f,.4f,boxes,T,&n) && n==1 && boxes[0].left==5);
    memcpy(heads+6,heads,6*sizeof(float));
    memcpy(heads+12,heads,6*sizeof(float));
    heads[16]=0;heads[17]=.95f;
    CHECK(!IGS_Decode(&info.spec,heads,36,.5f,.4f,boxes,T,&n) && n==3);
    CHECK(!IGS_Decode(&info.spec,heads,36,1,.4f,boxes,T,&n) && !n);
    CHECK(IGS_Decode(&info.spec,heads,36,NAN,.4f,boxes,T,&n)==IR_ARGUMENT);
    CHECK(IGS_Predict(d,m,input,3*P,.5f,.4f,boxes,T,&n,mask,P-1)==IR_BUFFER);
    CHECK(!IGS_Predict(d,m,input,3*P,.5f,.4f,boxes,T,&n,mask,P) && n==2);
    CHECK(!IGS_Close(d,m));

    /* A custom off-center kernel. Compare all labels to a scalar CPU reference. */
    IGS_Spec s={W,H,1,1};
    float weights[42]={0};
    weights[3]=.75f;weights[4]=.25f;
    weights[29]=.45f;weights[30]=1;
    weights[33]=2;weights[35]=3;weights[37]=4;weights[39]=5;
    weights[40]=8;weights[41]=-4;
    CHECK(!IGS_Open(d,&s,weights,42,&m));
    weights[3]=NAN;
    CHECK(IGS_Reload(d,m,weights,42)==IR_ARGUMENT);
    for(int i=0;i<P;i++)input[i]=(i%11)/10.f;
    CHECK(!IGS_Predict(d,m,input,3*P,.5f,.4f,boxes,T,&n,mask,P) && n);
    for(int i=0;i<P;i++){
        float v=(i%W?.75f*input[i-1]:0)+.25f*input[i];
        CHECK(mask[i]==(v>.45f?1u:0u));
    }
    memset(weights,0,sizeof weights);
    CHECK(!IGS_Reload(d,m,weights,42));
    CHECK(!IGS_Predict(d,m,input,3*P,.5f,.4f,boxes,T,&n,mask,P) && n==0);
    for(int i=0;i<P;i++)CHECK(mask[i]==0);
    CHECK(!IGP_Close(d) && IGS_Query(d,m,&info)==IR_ARGUMENT);
    printf("Spatial %ls passed\n",b.name);
    return 0;
}
int main(int argc,char** argv){
    CHECK(!run(IGP_WARP,1));
    CHECK(!run(IGP_HARDWARE,argc>1));
    return 0;
}
