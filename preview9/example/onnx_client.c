#include <IndustrialOnnx.h>
#include <math.h>
#include <stdio.h>
#define CHECK(e) do {if(!(e)){fprintf(stderr,"ONNX failed at %d HRESULT %08x\n",__LINE__,(unsigned)IOX_LastError());return 1;}} while(0)
enum { W=320,H=192,P=W*H };
static float input[P*3],cpu[P*3],gpu[P*3];
static unsigned char rgb[P*3];
static uint32_t labels[P];

static int check(const wchar_t* file,uint32_t task){
    IOX_Config config={IOX_CPU,task,0,0};
    IOX_Handle a=0,b=0;
    IOX_Info info;
    CHECK(!IOX_Open(file,&config,&a));
    config.backend=IOX_GPU;
    CHECK(!IOX_Open(file,&config,&b));
    CHECK(!IOX_Query(b,&info) && info.config.backend==IOX_GPU && info.config.width==W &&
          info.config.height==H && info.inputCount==P*3 && info.outputCount<=3*P);
    CHECK(IOX_Run(b,input,3*P,gpu,info.outputCount-1)==IR_BUFFER);
    CHECK(!IOX_Run(a,input,3*P,cpu,3*P) && !IOX_Run(b,input,3*P,gpu,3*P));
    double error=0;
    for(uint32_t i=0;i<info.outputCount;i++)error=fmax(error,fabs(cpu[i]-gpu[i]));
    printf("ONNX %ls on %ls max delta %.8g\n",file,info.adapter,error);
    CHECK(error<.002);
    CHECK(IOX_Reload(b,L"absent.onnx")!=IR_OK);
    if(task==IOX_YOLO8 || task==IOX_YOLO5){
        IGS_Box boxes[8];uint32_t n=0;
        CHECK(IOX_Detect(b,rgb,sizeof rgb,W,H,.5f,.4f,NULL,0,&n)==IR_BUFFER && n==2);
        CHECK(!IOX_Detect(b,rgb,sizeof rgb,W,H,.5f,.4f,boxes,8,&n) && n==2);
        CHECK(boxes[0].label==1 && boxes[0].left==12 && boxes[0].top==12 && boxes[0].right==36);
        CHECK(boxes[1].label==2 && boxes[1].left==60);
        CHECK(fabs(boxes[0].score-(task==IOX_YOLO8?1.:.8)/(1+exp(-5.)))<.002);
        CHECK(!IOX_Detect(b,rgb,sizeof rgb,W,H,.9999f,.4f,boxes,8,&n) && n==0);
        static unsigned char small[160*80*3];
        small[3*(4*160+12)]=255;
        CHECK(!IOX_Detect(b,small,sizeof small,160,80,.5f,.4f,boxes,8,&n) && n==1);
        CHECK(boxes[0].left==6 && boxes[0].top==0 && boxes[0].right==18 && boxes[0].bottom==10);
        CHECK(IOX_Segment(b,rgb,sizeof rgb,W,H,labels,P)==IR_ARGUMENT);
        CHECK(IOX_Reload(b,L"unet.onnx")==IOX_UNSUPPORTED);
    }else{
        CHECK(IOX_Segment(b,rgb,sizeof rgb,W,H,labels,P-1)==IR_BUFFER);
        CHECK(!IOX_Segment(b,rgb,sizeof rgb,W,H,labels,P));
        for(int i=0;i<P;i++)CHECK(labels[i]==(i==24*W+24?1u:i==40*W+72?(task==IOX_UNET?2u:1u):0u));
    }
    CHECK(!IOX_Run(b,input,3*P,gpu,3*P));
    CHECK(!IOX_Reload(b,file) && !IOX_Close(a) && !IOX_Close(b));
    CHECK(IOX_Query(b,&info)==IR_ARGUMENT);
    return 0;
}
int wmain(int argc,wchar_t** argv){
    if(argc>1){
        unsigned char data[6];
        uint32_t w=0,h=0;
        CHECK(!IOX_LoadRGB(argv[1],NULL,0,&w,&h) && w==2 && h==1);
        CHECK(IOX_LoadRGB(argv[1],data,5,&w,&h)==IR_BUFFER);
        CHECK(!IOX_LoadRGB(argv[1],data,6,&w,&h) && data[0]==16 && data[5]==255);
    }
    input[24*W+24]=1;input[2*P+40*W+72]=.875f;
    rgb[3*(24*W+24)]=255;rgb[3*(40*W+72)+2]=223;
    CHECK(!check(L"yolo8.onnx",IOX_YOLO8));
    CHECK(!check(L"yolo5.onnx",IOX_YOLO5));
    CHECK(!check(L"unet.onnx",IOX_UNET));
    CHECK(!check(L"binary.onnx",IOX_BINARY_PROBABILITY));
    IOX_Handle model=0;
    IOX_Config raw={IOX_CPU,IOX_RAW,1,1};
    CHECK(IOX_Open(L"unet.onnx",&raw,&model)==IOX_UNSUPPORTED);
    raw.width=raw.height=0;
    CHECK(!IOX_Open(L"unet.onnx",&raw,&model));
    CHECK(!IOX_Run(model,input,3*P,cpu,3*P) && !IOX_Close(model));
    puts("ONNX consumer passed");
    return 0;
}
