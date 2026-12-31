/* Public C interface smoke test. No headers from the implementation. */
#include <IndustrialImaging.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#define CHECK(expr) do {if(!(expr)){fprintf(stderr,"Imaging failure %d: %s\n",__LINE__,#expr);return 1;}}while(0)
int main(int argc,char**argv){
    uint8_t packed[]={255,0,0,0,255,0,0,0, 0,0,255,255,255,255,0,0};
    IV2D_Frame frame={sizeof(frame),2,2,IV2D_BGR24,1,0,8,sizeof(packed),0,packed};
    uint8_t gray[4]={44};
    int i;
    CHECK(IV_Filter(&frame,IV_GRAY,0,0,gray,3)==IV2D_LIMIT && gray[0]==44);
    CHECK(!IV_Filter(&frame,IV_GRAY,0,0,gray,4));
    CHECK(gray[0]>gray[2] && gray[3]>gray[0] && gray[1]==255);
    for(i=IV_GRAY;i<=IV_OTSU;i++)CHECK(!IV_Filter(&frame,i,80,255,gray,4));
    frame.bytes=8;
    CHECK(IV_Filter(&frame,IV_INVERT,0,0,gray,4)==IV2D_INVALID);
    frame.bytes=sizeof(packed);
    {
        IV_Box roi={0,0,2,1};
        IV_Distribution stats;
        IV_Line line={0,0,1,0};
        uint64_t bins[256];
        uint16_t row[2]={1000,1000};
        uint32_t n=0;
        IV_Blob blob;
        CHECK(!IV_Stats(&frame,&roi,&stats,bins) && stats.count==2 && bins[255]==1);
        roi.bottom=3;
        CHECK(IV_Stats(&frame,&roi,&stats,bins)==IV2D_INVALID);
        CHECK(IV_Profile(&frame,line,row,1,&n)==IV2D_LIMIT && n==2 && row[0]==1000);
        CHECK(!IV_Profile(&frame,line,row,2,&n) && row[1]==255);
        CHECK(!IV_Blobs(&frame,240,255,1,&blob,1,&n) && n==1 && blob.area==1 && blob.centerX==1.5);
    }
    if(argc>1){
        uint32_t w,h;
        CHECK(!IV_LoadGray(L"sample.png",NULL,0,&w,&h) && w==2 && h==1);
        CHECK(!IV_LoadGray(L"sample.png",gray,4,&w,&h) && gray[0]==16 && gray[1]==255);
    }
    {
        IV3_Handle scene=0;
        IV_Point triangle[]={{-1,-1,0},{1,-1,0},{0,1,0}};
        IV_Point cloud[]={{-1,0,0},{0,0,0},{1,0,0}};
        IV_Point zero={0},axis={1,0,0};
        IV_Hit hit;
        static uint32_t pixels[128*128],before[128*128];
        CHECK(!IV3_Create(128,128,IV_SOFTWARE,&scene) && scene);
        CHECK(IV3_Mesh(scene,triangle,2,0)==IV2D_INVALID);
        CHECK(!IV3_Mesh(scene,triangle,3,0x7099ac));
        CHECK(!IV3_Background(scene,0x101116));
        CHECK(!IV3_Projection(scene,0));
        CHECK(!IV3_Fit(scene));
        CHECK(IV3_Render(scene,128,128,0,pixels,1)==IV2D_LIMIT);
        CHECK(!IV3_Render(scene,128,128,0,before,128*128));
        CHECK(!IV3_Pick(scene,64,64,&hit) && hit.id==1 && fabs(hit.position.z)<1e-8);
        CHECK(!IV3_Orbit(scene,31,15));
        CHECK(!IV3_Render(scene,128,128,0,pixels,128*128) && memcmp(before,pixels,sizeof(pixels)));
        CHECK(!IV3_Section(scene,zero,axis,0,0));
        CHECK(IV3_Zoom(scene,64,64,0)==IV2D_INVALID);
        CHECK(!IV3_Section(scene,zero,zero,0,0));
        CHECK(!IV3_Cloud(scene,cloud,3) && !IV3_Pick(scene,64,64,&hit) && hit.id==2);
        CHECK(!IV3_Render(scene,128,128,0,pixels,128*128));
        if(argc>1)CHECK(!IV3_Open(scene,L"part.stl",.001) && !IV3_Render(scene,128,128,1,pixels,128*128));
        CHECK(!IV3_Close(scene) && IV3_Fit(scene)==IV2D_INVALID);
    }
    puts("Imaging C client passed");
    return 0;
}
