#include <IndustrialProcessing.h>
#include <stdio.h>
#include <math.h>
#define CHECK(expr) do { if(!(expr)){fprintf(stderr,"Failed at %d\n",__LINE__);return 1;} } while(0)
int main(int argc,char** argv){
    uint32_t ms[]={5000,5000};
    IX_Handle s=0,m=0;
    IX_Status state;
    CHECK(IX_Create(ms,2,1,&s)==IR_OK && s);
    CHECK(IX_Command(s,IX_START)==0 && IX_Command(s,IX_START)!=0);
    CHECK(!IX_Tick(s,IX_RETRY,&state));
    CHECK(!IX_Tick(s,IX_WAIT,&state) && state.attempt==2);
    CHECK(!IX_Command(s,IX_PAUSE) && !IX_Tick(s,IX_ADVANCE,&state) && state.state==IX_PAUSED);
    CHECK(!IX_Command(s,IX_RESUME) && !IX_Tick(s,IX_ADVANCE,&state) && state.state==IX_COMPLETED);
    CHECK(!IX_Command(s,IX_RESET) && !IX_Command(s,IX_START));
    CHECK(!IX_Tick(s,IX_RETRY,&state) && !IX_Tick(s,IX_RETRY,&state) && state.state==IX_FAULTED);
    CHECK(!IX_Close(s) && IX_Get(s,&state)==IR_ARGUMENT);
    uint8_t bgr[]={0,0,255,255,0,0};
    float data[6],bad[]={1,0,1},rgb[]={0.5f,0.5f,0.5f};
    CHECK(IX_Prepare(bgr,5,2,1,1,NULL,NULL,data,6)==IR_BUFFER);
    CHECK(IX_Prepare(bgr,6,2,1,1,NULL,bad,data,6)==IR_ARGUMENT);
    CHECK(!IX_Prepare(bgr,6,2,1,1,rgb,rgb,data,6));
    CHECK(data[0]==1 && data[1]==-1 && data[4]==-1 && data[5]==1);
    float a[]={1,2,3,4},b[]={2,1};
    CHECK(IX_MatMul(a,4,b,2,2,2,1,data,1)==IR_BUFFER);
    CHECK(!IX_MatMul(a,4,b,2,2,2,1,data,6) && data[0]==4 && data[1]==10);
    IX_Score scores[2];
    float x[]={10000,10000,-10000};
    CHECK(!IX_TopK(x,3,scores,2) && scores[0].label==0 && scores[1].probability==0.5f);
    CHECK(IX_TopK(x,3,scores,4)==IR_ARGUMENT);
    if(argc>1){
        static float input[2*3*32*32];
        float output[4],single[2];
        for(int i=0;i<1024;i++)input[i]=1;
        CHECK(!IX_OpenModel(L"test-model.bin",2,32,&m));
        CHECK(IX_Close(m)==IR_ARGUMENT && IX_Predict(m,input,6144,2,output,3)==IR_BUFFER);
        CHECK(!IX_Predict(m,input,6144,2,output,4));
        CHECK(IX_Reload(m,L"missing-file.bin")==IR_ERROR);
        CHECK(!IX_Predict(m,input,3072,1,single,2));
        CHECK(fabs(single[0]-output[0])<0.001 && fabs(single[1]-output[1])<0.001);
        CHECK(!IX_Reload(m,L"test-model.bin") && !IX_Predict(m,input+3072,3072,1,single,2));
        CHECK(fabs(single[0]-output[2])<0.001 && fabs(single[1]-output[3])<0.001);
        CHECK(!IX_CloseModel(m) && IX_CloseModel(m)==IR_ARGUMENT);
    }
    puts("Processing C client passed");
    return 0;
}
