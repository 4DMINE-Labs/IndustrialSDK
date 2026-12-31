#include <IndustrialRuntime.h>
#include <IndustrialUI_C.h>
#include <IndustrialSite.h>
#include <industrial/vision_viewer.h>
#include <stdio.h>

int main(void) {
    unsigned char image[] = {4,5,4,205,205,205}, mask[6];
    uint64_t histogram[256];
    IndustrialThemeV1 theme;
    IndustrialCapabilityV1 stats;
    double samples[] = {9,10,11};
    float anomaly[] = {0,1};
    uint32_t pixels[2];
    if (IR_Version()!=17 || IV2D_Version()!=1) return 1;
    if (IR_Inspect(image,6,3,2,mask,6,histogram)!=IR_OK ||
        histogram[4]!=2 || histogram[205]!=3 || mask[0]!=0 || mask[5]!=255) return 2;
    if (IR_Inspect(image,5,3,2,mask,6,histogram)!=IR_BUFFER) return 3;
    if (!IndustrialGetThemeV1(0,&theme) || theme.window==theme.text) return 4;
    if (!IndustrialSiteStudyV1(samples,1,3,7,13,&stats) || stats.mean!=10) return 5;
    if (IR_Heatmap(anomaly,2,1,2,1,pixels,2)!=IR_OK || pixels[0] || !pixels[1]) return 6;
    printf("SDK %u: 3 bright pixels, mean %.2f, theme accent %06X\n",
        IR_Version(),stats.mean,theme.accent);
    return 0;
}
