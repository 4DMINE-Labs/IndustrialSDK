// Consumer example. Only SDK declarations and Windows headers are used.
#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#pragma comment(lib,"dwmapi.lib")
#include <IndustrialAdvanced.h>
#include <IndustrialFiles.h>
#include <IndustrialImaging.h>
#include <IndustrialProcessing.h>
#include <IndustrialGpu.h>
#include <IndustrialGpuAI.h>
#include <IndustrialSpatial.h>
#include <IndustrialOnnx.h>
#include <chrono>
#include <commdlg.h>
#pragma comment(lib,"comdlg32.lib")
#include <IndustrialPlots.h>
#include <IndustrialUI_C.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <vector>
#include <thread>
#include <cstdio>

namespace {
using Text=std::wstring;
constexpr COLORREF paper=RGB(20,22,27),rail=RGB(27,30,36),stroke=RGB(48,52,62),
    ink=RGB(238,241,249),muted=RGB(158,169,190),accent=RGB(105,222,198);
constexpr const wchar_t* titles[]={L"Inspection",L"Recipe editor",L"Signal trends",L"Defect map",L"Command ribbon",L"Vision lab",L"2D viewer",L"3D viewer",L"Core sequence",L"Compute tensor",L"AI classifier",L"GPU compute",L"GPU inference",L"Defect inspection",L"ONNX models"};
constexpr const wchar_t* descriptions[]={
    L"Review recent frames and inspect rejected parts.",
    L"Double-click a value to edit. Press Enter to commit or Esc to cancel.",
    L"Compare two sensor channels across 96 samples.",
    L"Inspect bin distribution across the production lot.",
    L"Run a command or switch tabs to explore the ribbon.",
    L"Detect scratches on 32 simulated parts. Boxes mark high-intensity regions.",
    L"Shift + drag for a rectangle, Ctrl + Shift + drag for a circle. Drag to pan.",
    L"Drag to orbit, right-drag to pan, wheel to zoom. F fits, W toggles wireframe.",
    L"Step through four simulated operations. One retry is allowed per operation.",
    L"Explore a synthetic RGB image after conversion to planar Float32.",
    L"Compare two synthetic inputs or load a trusted two-class MobileNet v2 model.",
    L"Compare CPU and Direct3D 11 on identical inputs. Shorter bars mean less time.",
    L"Classify two synthetic frames. Open trusted two-class weights for a CPU comparison.",
    L"Compare detection boxes and semantic masks on a synthetic tray with demo weights.",
    L"Model opens a demo or your ONNX file. Use a trusted model matching the selected layout."
};
constexpr const wchar_t* actions[][3]={
    {L"Previous NG",L"Go live",L"Pause"},
    {L"Sort by limit",L"Increase limit",L"Reset"},
    {L"Line",L"Bars",L"Area"},
    {L"Wafer",L"Tray",L"New lot"},
    {L"Inspect",L"Review",L"Fold"},
    {L"Source",L"Edges",L"Threshold"},
    {L"Open image",L"Line profile",L"Clear & fit"},
    {L"Open model",L"Point cloud",L"Section"},
    {L"Start",L"Retry",L"Reset"},
    {L"Prev channel",L"Next channel",L"Scale ±1"},
    {L"Open weights",L"Swap input",L"Linear demo"},
    {L"Run again",L"Change size",L"Keep inputs"},
    {L"Open weights",L"Swap inputs",L"Demo"},
    {L"Boxes",L"Masks",L"New lot"},
    {L"Model  ▾",L"Open image",L"Use CPU"}
};
int scale=96;
int px(int x){return MulDiv(x,scale,96);}
void fill(HDC dc,RECT rect,COLORREF c){
    SetDCBrushColor(dc,c);FillRect(dc,&rect,HBRUSH(GetStockObject(DC_BRUSH)));
}
void box(HDC dc,int x,int y,int w,int h,COLORREF color,int radius=8){
    auto pen=SelectObject(dc,GetStockObject(NULL_PEN));
    auto brush=SelectObject(dc,GetStockObject(DC_BRUSH));
    SetDCBrushColor(dc,color);
    RoundRect(dc,x,y,x+w+1,y+h+1,px(radius*2),px(radius*2));
    SelectObject(dc,brush);SelectObject(dc,pen);
}
void label(HDC dc,const Text& text,int x,int y,int w,int h,int size,COLORREF color,
           int weight=400,UINT align=DT_LEFT){
    auto font=CreateFontW(-px(size),0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
    auto old=SelectObject(dc,font);
    SetTextColor(dc,color);SetBkMode(dc,TRANSPARENT);
    RECT r{x,y,x+w,y+h};
    DrawTextW(dc,text.c_str(),-1,&r,DT_VCENTER|DT_END_ELLIPSIS|DT_SINGLELINE|DT_NOPREFIX|align);
    SelectObject(dc,old);DeleteObject(font);
}
struct Imaging {
    HWND host{},canvas{};
    IV2D_Handle view{};
    IV3_Handle scene{};
    int width=640,height=360,filter=0;
    bool cloud=false,section=false,wire=false,software=false,lineMode=false,drag=false;
    POINT last{};
    std::vector<uint8_t> source;
    std::vector<uint32_t> pixels,geometry;
    std::vector<IV_Blob> objects;
    Text state;
    IV2D_Frame frame() const{
        return {sizeof(IV2D_Frame),uint32_t(width),uint32_t(height),IV2D_MONO8,0,0,
                uint64_t(width),source.size(),1,source.data()};
    }
    void generate(){
        source.assign(width*height,0);
        for(int y=0;y<height;y++)for(int x=0;x<width;x++){
            int u=x%80-40,v=y%90-45;
            double d=std::hypot(u,v);
            int k=(y/90)*8+x/80;
            int level=27+(x*3+y*5)%7;
            if(d<30)level=75+int(12*cos(d));
            if(d<24)level=155+int(27*cos(atan2(v,u)+.75)+8*sin(d*1.7));
            if(d<12)level=39;
            if((k==5 || k==19 || k==25) && std::abs(u-v)<4 && d<27)level=245;
            source[y*width+x]=uint8_t(level);
        }
    }
    bool update(int mode){
        auto f=frame();
        std::vector<uint8_t> mono(source.size());
        int op=mode==1?IV_SOBEL:mode==2?IV_THRESHOLD:IV_GRAY;
        if(IV_Filter(&f,op,225,255,mono.data(),mono.size()))return false;
        uint32_t count=0;
        if(IV_Blobs(&f,225,255,10,nullptr,0,&count))return false;
        objects.resize(count);
        if(count && IV_Blobs(&f,225,255,10,objects.data(),count,&count))return false;
        pixels.resize(mono.size());
        for(size_t i=0;i<pixels.size();i++)pixels[i]=mono[i]*0x10101u;
        filter=mode;return true;
    }
    bool init(HWND parent){
        host=parent;
        canvas=CreateWindowW(L"STATIC",L"",WS_CHILD|WS_CLIPCHILDREN,0,0,640,360,
            host,HMENU(103),GetModuleHandleW(nullptr),nullptr);
        if(!canvas || IV2D_Attach(canvas,128*1024*1024,&view))return false;
        IV2D_Background(view,0x0d1117);
        generate();
        auto f=frame();
        return IV2D_Submit(view,&f)==IV2D_OK && update(0);
    }
    void close(){
        if(view)IV2D_Detach(view);
        if(scene)IV3_Close(scene);
        view=nullptr;scene=0;
    }
    bool loadPart(bool points){
        std::vector<IV_Point> a;
        constexpr double pi=3.141592653589793;
        if(points){
            for(int y=-128;y<=128;y++)for(int x=-128;x<=128;x++){
                double u=x/128.,v=y/128.,r=std::hypot(u,v);
                if(r<.34 || r>1)continue;
                double z=.010*cos(r*14)+.005*sin(5*atan2(v,u))+.001*cos(9*x+4*y);
                a.push_back({.1*u,.1*v,z});
            }
            if(IV3_Cloud(scene,a.data(),uint32_t(a.size())))return false;
        }else{
            auto quad=[&](IV_Point a0,IV_Point b,IV_Point c,IV_Point d){
                a.insert(a.end(),{a0,b,c,a0,c,d});
            };
            auto ring=[&](double cx,double cy,double inner,double outer,double z0,double z1,int n){
                auto p=[&](int i,double r,double z){
                    double theta=(i%n)*2*pi/n;
                    return IV_Point{cx+r*cos(theta),cy+r*sin(theta),z};
                };
                for(int i=0;i<n;i++){
                    int j=i+1;
                    quad(p(i,outer,z1),p(j,outer,z1),p(j,inner,z1),p(i,inner,z1));
                    quad(p(i,inner,z0),p(j,inner,z0),p(j,outer,z0),p(i,outer,z0));
                    quad(p(i,outer,z0),p(j,outer,z0),p(j,outer,z1),p(i,outer,z1));
                    quad(p(i,inner,z1),p(j,inner,z1),p(j,inner,z0),p(i,inner,z0));
                }
            };
            ring(0,0,.036,.1,-.016,.009,128);
            ring(0,0,.036,.052,.009,.028,128);
            for(int i=0;i<10;i++){
                double t=i*pi*.2,cx=.077*cos(t),cy=.077*sin(t);
                ring(cx,cy,.004,.013,.009,.012,32);
                ring(cx,cy,.004,.010,.012,.021,6);
            }
            if(IV3_Mesh(scene,a.data(),uint32_t(a.size()),0x8eaad6))return false;
        }
        cloud=points;wire=section=false;state.clear();
        IV3_Section(scene,{},{},0,0);
        if(IV3_Fit(scene))return false;
        RECT r{};GetClientRect(host,&r);
        return !IV3_Zoom(scene,(r.right-px(266))*.5,(r.bottom-px(206))*.5,1.42);
    }
    bool start3D(int w,int h,bool warp){
        if(scene)return true;
        software=warp || IV3_Create(w,h,IV_GPU,&scene)!=IV2D_OK;
        if(software && IV3_Create(w,h,IV_SOFTWARE,&scene))return false;
        if(IV3_Background(scene,0x0d1117) || !loadPart(false)){
            IV3_Close(scene);scene=0;return false;
        }
        return true;
    }
    bool draw3D(HDC dc,int x,int y,int w,int h){
        if(!scene || w<=0 || h<=0 || int64_t(w)*h>32000000)return false;
        geometry.resize(size_t(w)*h);
        if(IV3_Render(scene,w,h,wire,geometry.data(),geometry.size()))return false;
        BITMAPINFO bi{};auto& b=bi.bmiHeader;
        b.biSize=sizeof(b);b.biWidth=w;b.biHeight=-h;b.biPlanes=1;b.biBitCount=32;
        return SetDIBitsToDevice(dc,x,y,w,h,0,0,0,h,geometry.data(),&bi,DIB_RGB_COLORS)!=0;
    }
    void preview(HDC dc,int x,int y,int w,int h){
        double factor=std::min(double(w)/width,double(h)/height);
        int dw=int(width*factor),dh=int(height*factor);
        fill(dc,{x,y,x+w,y+h},RGB(13,17,23));x+=(w-dw)/2;y+=(h-dh)/2;
        BITMAPINFO bi{};auto& b=bi.bmiHeader;
        b.biSize=sizeof(b);b.biWidth=width;b.biHeight=-height;b.biPlanes=1;b.biBitCount=32;
        StretchDIBits(dc,x,y,dw,dh,0,0,width,height,pixels.data(),&bi,DIB_RGB_COLORS,SRCCOPY);
        if(filter==1)return;
        auto p=CreatePen(PS_SOLID,px(2),RGB(255,126,99));
        auto old=SelectObject(dc,p);auto brush=SelectObject(dc,GetStockObject(NULL_BRUSH));
        for(auto& obj:objects){
            auto r=obj.bounds;
            Rectangle(dc,x+r.left*dw/width-5,y+r.top*dh/height-5,x+r.right*dw/width+5,y+r.bottom*dh/height+5);
        }
        SelectObject(dc,brush);SelectObject(dc,old);DeleteObject(p);
    }
    void open(bool model){
        wchar_t path[4096]{};
        IF_Options pick{sizeof(pick)};
        pick.owner=host;
        pick.flags=IF_MANAGE;
        pick.title=model?L"Open 3D model":L"Open inspection image";
        pick.filterName=model?L"3D models":L"Images";
        pick.patterns=model?L"*.stl;*.glb;*.gltf":L"*.png;*.jpg;*.jpeg;*.bmp;*.tif;*.tiff";
        int result=IF_Show(&pick,path,4096,nullptr);
        if(result!=IF_OK){
            if(result!=IF_CANCEL)MessageBoxW(host,L"Cannot select this file",pick.title,MB_ICONWARNING);
            return;
        }
        if(model){
            if(!scene || IV3_Open(scene,path,.001)){state=L"Model load failed";return;}
            wire=cloud=section=false;IV3_Section(scene,{},{},0,0);
        }else{
            uint32_t w=0,h=0;
            if(IV_LoadGray(path,nullptr,0,&w,&h)){state=L"Image load failed";return;}
            std::vector<uint8_t> gray(size_t(w)*h);
            if(IV_LoadGray(path,gray.data(),gray.size(),&w,&h)){state=L"Image load failed";return;}
            IV2D_Frame f{sizeof(f),w,h,IV2D_MONO8,0,0,w,gray.size(),2,gray.data()};
            if(IV2D_Submit(view,&f)){state=L"Frame rejected";return;}
            IV2D_Tool(view,IV_CLEAR);lineMode=false;
        }
        state.clear();
    }
    Text details(){
        if(!state.empty())return state;
        IV_Line l{};
        if(lineMode && !IV2D_Line(view,&l))
            return L"Length   "+std::to_wstring(int(std::hypot(l.x1-l.x0,l.y1-l.y0)))+L" px";
        uint32_t n=0;IV2D_Regions(view,nullptr,0,&n);
        return lineMode?L"Drag to measure":std::to_wstring(n)+L" regions   /   Wheel to zoom";
    }
};


struct Processing {
    IX_Handle seq{},model{};
    IX_Status state{};
    int channel=0,pattern=0;
    bool standard=false;
    Text message;
    float tensor[3*32*32]{};
    IX_Score scores[2]{};
    bool compute(){
        uint8_t image[32*32*3];
        for(int i=0;i<1024;i++){
            int x=i%32,y=i/32;
            bool disk=(x-16)*(x-16)+(y-16)*(y-16)<144;
            image[3*i]=uint8_t(disk?(pattern?64:224):24);
            image[3*i+1]=uint8_t(x*8);
            image[3*i+2]=uint8_t(disk?(pattern?224:64):32);
        }
        float half[]={.5f,.5f,.5f};
        return !IX_Prepare(image,sizeof image,32,32,0,standard?half:nullptr,standard?half:nullptr,tensor,3072);
    }
    bool predict(){
        if(!compute())return false;
        float logits[2]={};
        if(model){
            if(IX_Predict(model,tensor,3072,1,logits,2))return false;
        }else{
            float means[3]={},weights[]={4,-4,0,0,-4,4};
            for(int i=0;i<3072;i++)means[i/1024]+=tensor[i]/1024;
            if(IX_MatMul(means,3,weights,6,1,3,2,logits,2))return false;
        }
        return !IX_TopK(logits,2,scores,2);
    }
    bool init(){
        uint32_t ms[]={60000,60000,60000,60000};
        return !IX_Create(ms,4,1,&seq) && predict();
    }
    void close(){
        if(model)IX_CloseModel(model);
        if(seq)IX_Close(seq);
    }
    bool valid=true;
    void act(HWND hwnd,int page,int k){
        message.clear();
        if(page==8){
            int error=0;
            if(k==0){
                if(state.state>=IX_COMPLETED)error=IX_Command(seq,IX_RESET);
                if(!error)error=state.state==IX_RUNNING?IX_Tick(seq,IX_ADVANCE,&state):IX_Command(seq,IX_START);
            }else if(k==1)error=IX_Tick(seq,IX_RETRY,&state);
            else error=IX_Command(seq,state.state==IX_RUNNING?IX_STOP:IX_RESET);
            if(error)message=L"Command unavailable in this state";
            IX_Get(seq,&state);
            return;
        }
        if(page==9){
            if(k<2)channel=(channel+(k?1:2))%3;
            else standard=!standard;
            valid=compute();
            return;
        }
        if(!k){
            wchar_t path[1024]{};
            OPENFILENAMEW d{sizeof d};
            d.hwndOwner=hwnd;d.lpstrFile=path;d.nMaxFile=1024;
            d.lpstrFilter=L"Native MobileNet v2 (2 classes)\0*.bin\0\0";
            d.Flags=OFN_FILEMUSTEXIST|OFN_NOCHANGEDIR;
            if(!GetOpenFileNameW(&d))return;
            if(model?IX_Reload(model,path):IX_OpenModel(path,2,32,&model)){
                message=L"Load failed. Current session retained.";
                return;
            }
        }else if(k==1)pattern^=1;
        else if(model){IX_CloseModel(model);model=0;}
        valid=predict();
    }
    Text paint(HDC dc,int page,int x,int y,int w,int h){
        box(dc,x,y,w,h,rail);
        x+=px(30);w-=px(60);
        if(page==8){
            const wchar_t* names[]={L"Ready",L"Running",L"Pausing",L"Paused",L"Completed",L"Stopped",L"Faulted"};
            const wchar_t* steps[]={L"Acquire frame",L"Prepare tensor",L"Run inference",L"Store result"};
            label(dc,names[state.state],x,y+px(18),w,px(48),26,ink,600);
            for(int i=0;i<4;i++){
                int row=y+px(82)+i*(h-px(106))/4;
                bool active=state.step==i && state.state==IX_RUNNING;
                bool done=state.state==IX_COMPLETED || i<int(state.step);
                box(dc,x,row,w,px(55),active?RGB(35,62,63):paper);
                label(dc,(i<9?L"0":L"")+std::to_wstring(i+1),x+px(18),row,px(36),px(55),14,muted);
                label(dc,steps[i],x+px(70),row,w-px(220),px(55),16,ink,550);
                label(dc,active?L"ACTIVE":done?L"DONE":state.step==i && state.state==IX_FAULTED?L"FAULT":L"—",
                      x+w-px(120),row,px(100),px(55),13,active||done?accent:muted,600,DT_RIGHT);
            }
            return message.empty()?L"Run "+std::to_wstring(state.run)+L"    /    Attempt "+std::to_wstring(state.attempt):message;
        }
        if(!valid)return L"Processing failed";
        int size=std::min(h-px(90),w/2-px(22));
        int top=y+(h-size)/2;
        for(int i=0;i<1024;i++){
            auto value=[&](int c){float t=tensor[c*1024+i];return int((standard?(t+1)/2:t)*255+.5f);};
            int r=value(0),g=value(1),b=value(2);
            if(page==9){if(channel!=0)r=0;if(channel!=1)g=0;if(channel!=2)b=0;}
            int a=i%32,j=i/32;
            fill(dc,{x+a*size/32,top+j*size/32,x+(a+1)*size/32,top+(j+1)*size/32},RGB(r,g,b));
        }
        x+=w/2+px(18);w=w/2-px(18);
        int mid=y+h/2;
        if(page==9){
            const wchar_t* planes[]={L"Red channel",L"Green channel",L"Blue channel"};
            label(dc,planes[channel],x,mid-px(135),w,px(50),23,ink,600);
            label(dc,L"Float32   /   3 × 32 × 32",x,mid-px(83),w,px(32),15,muted);
            auto p=tensor+channel*1024;
            auto mm=std::minmax_element(p,p+1024);
            const float values[]={*mm.first,p[528],*mm.second};
            const wchar_t* labels[]={L"Minimum",L"Center",L"Maximum"};
            for(int i=0;i<3;i++){
                int row=mid-px(20)+i*px(43);
                wchar_t v[32];swprintf_s(v,L"%.4f",values[i]);
                label(dc,labels[i],x,row,w/2,px(36),15,muted);
                label(dc,v,x+w/2,row,w/2,px(36),16,accent,600,DT_RIGHT);
            }
            return standard?L"RGB   /   Range −1 to 1":L"RGB   /   Range 0 to 1";
        }
        label(dc,model?L"MobileNet v2":L"Linear demo",x,mid-px(115),w,px(42),22,ink,600);
        for(int i=0;i<2;i++){
            int row=mid-px(48)+i*px(77);
            wchar_t v[48];swprintf_s(v,L"Class %u     %.2f%%",scores[i].label,100.*scores[i].probability);
            label(dc,v,x,row,w,px(35),16,ink);
            box(dc,x,row+px(41),w,px(9),stroke);
            int width=int(scores[i].probability*w);
            if(width)box(dc,x,row+px(41),width,px(9),i?muted:accent);
        }
        return message.empty()?(model?L"CPU model   /   Synthetic input":L"Fixed weights   /   Synthetic input"):message;
    }
};


struct Accelerator {
    IGP_Handle device{},a{},b{},product{},activation{};
    IGP_Info info{};
    int side=256;
    bool resident=false,valid=false;
    double cpuMs=0,deviceMs=0,delta=0;
    Text failure;
    void close(){
        if(device)IGP_Close(device);
        device=a=b=product=activation=0;
        valid=false;
    }
    bool run(bool software){
        valid=false;
        failure=L"Compute device unavailable";
        if(!device){
            int rc=IGP_Create(software?IGP_WARP:IGP_HARDWARE,&device);
            if(!software && rc==IGP_UNAVAILABLE)rc=IGP_Create(IGP_WARP,&device);
            if(rc)return false;
        }
        failure=L"Buffer or execution error";
        const int count=side*side;
        const uint64_t bytes=sizeof(float)*count;
        for(auto key:{&a,&b,&product,&activation}){
            if(!*key && IGP_Allocate(device,bytes,key)){close();return false;}
        }
        std::vector<float> x(count),y(count),cpu(count),gpu(count);
        for(int i=0;i<count;i++){
            x[i]=float((i*37)%103-51)/103;
            y[i]=float((i*79)%113-56)/113;
        }
        auto upload=[&]{return !IGP_Write(device,a,x.data(),bytes) && !IGP_Write(device,b,y.data(),bytes);};
        auto host=[&]{
            if(IX_MatMul(x.data(),count,y.data(),count,side,side,side,cpu.data(),count))return false;
            for(auto& f:cpu)f=std::max(0.f,f);
            return true;
        };
        auto dispatch=[&]{
            return (resident || upload()) && !IGP_MatMul(device,a,b,side,side,side,product)
                && !IGP_Activate(device,product,IGP_RELU,0,activation)
                && !IGP_Read(device,activation,gpu.data(),bytes);
        };
        using Clock=std::chrono::steady_clock;
        auto time=[&](auto& fn,double& ms){
            if(!fn())return false;
            double times[3];
            for(auto& t:times){
                auto start=Clock::now();
                if(!fn())return false;
                t=std::chrono::duration<double,std::milli>(Clock::now()-start).count();
            }
            std::sort(times,times+3);ms=times[1];return true;
        };
        if((resident && !upload()) || !time(host,cpuMs) || !time(dispatch,deviceMs) ||
           IGP_Query(device,&info))return false;
        delta=0;
        for(int i=0;i<count;i++){
            if(!std::isfinite(gpu[i]) || !std::isfinite(cpu[i]))return false;
            delta=std::max(delta,std::abs(double(cpu[i])-gpu[i]));
        }
        valid=true;
        return delta<=0.0001;
    }
    Text paint(HDC dc,int x,int y,int width,int height){
        box(dc,x,y,width,height,rail);
        if(!valid){
            label(dc,failure,x,y,width,height,20,ink,600,DT_CENTER);
            return L"Run again to retry";
        }
        x+=px(32);width-=px(64);
        label(dc,info.name,x,y+px(22),width,px(42),22,ink,600);
        auto dimension=std::to_wstring(side);
        label(dc,dimension+L" × "+dimension+L"    /    Float32    /    Matrix multiply + ReLU",
              x,y+px(66),width,px(28),14,muted);
        for(int i=0;i<2;i++){
            int row=y+height/2-px(86)+i*px(88);
            double ms=i?deviceMs:cpuMs;
            wchar_t value[64];swprintf_s(value,L"%.3f ms",ms);
            label(dc,i?(info.software?L"WARP":L"GPU"):L"CPU",x,row,width/2,px(36),16,ink,600);
            label(dc,value,x+width/2,row,width/2,px(36),16,ink,600,DT_RIGHT);
            box(dc,x,row+px(46),width,px(13),stroke);
            box(dc,x,row+px(46),std::max(1,int(width*ms/std::max({cpuMs,deviceMs,0.000001}))),
                px(13),i?accent:RGB(148,164,246));
        }
        wchar_t comparison[128];
        swprintf_s(comparison,L"Max absolute error   %.3g      /      %s",delta,delta<=0.0001?L"PASS":L"CHECK");
        label(dc,comparison,x,y+height-px(88),width,px(34),16,delta<=0.0001?accent:RGB(255,137,130),600);
        label(dc,resident?L"Inputs on device. Includes output readback.":L"Includes both uploads and output readback.",
              x,y+height-px(52),width,px(28),14,muted);
        return L"Median of 3   /   1 warm-up";
    }
};


struct Inference {
    IGP_Handle device{},model{};
    IX_Handle cpu{};
    IGP_Info adapter{};
    IGA_Info info{};
    IX_Score ranks[2][2]{};
    bool valid=false,reverse=false;
    double elapsed=0,error=0;
    Text message;
    void close(){
        if(cpu)IX_CloseModel(cpu);
        if(device)IGP_Close(device);
        cpu=device=model=0;
        valid=false;
    }
    bool load(const wchar_t* path,bool testing){
        if(!device){
            int rc=IGP_Create(testing?IGP_WARP:IGP_HARDWARE,&device);
            if(rc==IGP_UNAVAILABLE && !testing)rc=IGP_Create(IGP_WARP,&device);
            if(rc || IGP_Query(device,&adapter))return false;
        }
        IGP_Handle next=0;
        IX_Handle host=0;
        if(path){
            if(IGA_Open(device,path,2,32,&next))return false;
            if(IX_OpenModel(path,2,32,&host)){IGA_Close(device,next);return false;}
        }else if(IGA_Demo(device,&next))return false;
        if(cpu)IX_CloseModel(cpu);
        if(model)IGA_Close(device,model);
        cpu=host;model=next;
        return true;
    }
    bool predict(){
        valid=false;
        message=L"Inference failed";
        std::vector<float> input(2*3*32*32,0);
        std::fill_n(input.begin()+(reverse?0:3072),1024,1.f);
        float logits[4]{};
        auto start=std::chrono::steady_clock::now();
        if(IGA_Predict(device,model,input.data(),input.size(),2,logits,4))return false;
        elapsed=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
        if(IGA_Query(device,model,&info))return false;
        for(int i=0;i<2;i++)if(IX_TopK(logits+2*i,2,ranks[i],2))return false;
        if(cpu){
            float reference[4]{};
            if(IX_Predict(cpu,input.data(),input.size(),2,reference,4))return false;
            error=0;
            for(int i=0;i<4;i++)error=std::max(error,std::abs(double(reference[i])-logits[i]));
        }
        message.clear();valid=true;
        return true;
    }
    void act(HWND hwnd,int k,bool testing){
        if(k==1)reverse=!reverse;
        if(!k){
            wchar_t path[1024]{};
            OPENFILENAMEW dlg{sizeof dlg};dlg.hwndOwner=hwnd;dlg.lpstrFile=path;dlg.nMaxFile=1024;
            dlg.Flags=OFN_FILEMUSTEXIST|OFN_NOCHANGEDIR;
            dlg.lpstrFilter=L"Trusted MobileNet v2 (2 classes)\0*.bin\0\0";
            if(!GetOpenFileNameW(&dlg))return;
            if(!load(path,testing)){message=L"Load failed. Session unchanged.";return;}
        }else if((k==2 || !model) && !load(nullptr,testing)){
            message=L"Demo unavailable";return;
        }
        predict();
    }
    Text paint(HDC dc,int x,int y,int w,int h){
        box(dc,x,y,w,h,rail);
        if(!valid){
            label(dc,message,x,y,w,h,18,ink,500,DT_CENTER);
            return L"Select Demo to retry";
        }
        x+=px(28);w-=px(56);
        label(dc,adapter.name,x,y+px(20),w,px(42),21,ink,600);
        wchar_t line[156];
        swprintf_s(line,L"MobileNet v2    /    %u stages    /    Batch 2    /    %.3f ms",info.stages,elapsed);
        label(dc,line,x,y+px(60),w,px(30),15,muted);
        for(int i=0;i<2;i++){
            int row=y+px(112)+i*(h-px(180))/2;
            int rh=(h-px(180))/2-px(12);
            bool red=i!=int(reverse);
            box(dc,x,row,w,rh,paper);
            int cy=row+rh/2;
            box(dc,x+px(20),cy-px(32),px(64),px(64),stroke);
            box(dc,x+px(21),cy-px(31),px(62),px(62),red?RGB(255,0,0):RGB(0,0,0));
            label(dc,red?L"Red":L"Black",x+px(100),cy-px(22),px(92),px(44),16,ink,600);
            int start=x+px(198);
            swprintf_s(line,L"Class %u     %.2f%%",ranks[i][0].label,100.*ranks[i][0].probability);
            label(dc,line,start,cy-px(31),w-px(230),px(32),16,ink,600);
            box(dc,start,cy+px(12),w-px(230),px(10),stroke);
            box(dc,start,cy+px(12),int((w-px(230))*ranks[i][0].probability),px(10),accent);
        }
        if(cpu)swprintf_s(line,L"Loaded weights    /    CPU max logit difference %.3g",error);
        else swprintf_s(line,L"Synthetic weights    /    Channel response test");
        label(dc,line,x,y+h-px(58),w,px(36),15,muted);
        return message.empty()?L"32 × 32 RGB   /   Includes transfers":message;
    }
};


struct SpatialLab {
    std::vector<float> generate(){
        std::vector<float> input(3*P);
        mask.resize(P);source.resize(P);
        for(int i=0;i<P;i++){
            int x=i%W,y=i/W,j=(y/64)*5+x/64;
            int u=x%64-32,v=y%64-32;
            double r=std::hypot(u,v);
            int shade=24+(x*3+y*11)%5;
            if(r<27)shade=52;
            if(r<25)shade=136-v*2-u;
            if(r<22)shade=74-v;
            if(r<20)shade=106+int(20*std::cos(r*.9))-v;
            if(r<12)shade=167+v;
            int red=shade,green=shade,blue=shade;
            int k=(j+lot*4)%15;
            bool pit=k==2 || k==10,chip=k==6 || k==14;
            int dx=u-8,dy=v+8;
            double d=pit?std::hypot(dx,dy):std::hypot(dx*.86,(dy-dx*.48)*2.1);
            if((pit || chip) && d<=10){
                int intensity=250-int(13*d);
                red=pit?intensity:32;green=24;blue=pit?32:intensity;
            }
            source[i]=(red<<16)|(green<<8)|blue;
            input[i]=red/255.f;input[P+i]=green/255.f;input[2*P+i]=blue/255.f;
        }
        return input;
    }
    static constexpr int W=320,H=192,P=W*H;
    IGP_Handle device{},model{};
    IGP_Info adapter{};
    bool showBoxes=true,showMask=true,valid=false;
    unsigned lot=0,count=0,area=0;
    std::vector<uint32_t> source,mask,frame;
    IGS_Box objects[128]{};
    void close(){
        if(device)IGP_Close(device);
        device=model=0;
    }
    bool run(bool testing){
        valid=false;
        if(!device){
            int rc=IGP_Create(testing?IGP_WARP:IGP_HARDWARE,&device);
            if(rc==IGP_UNAVAILABLE && !testing)rc=IGP_Create(IGP_WARP,&device);
            if(rc || IGP_Query(device,&adapter))return false;
        }
        if(!model && IGS_Demo(device,W,H,&model))return false;
        auto input=generate();
        if(IGS_Predict(device,model,input.data(),input.size(),.60f,.35f,objects,128,&count,mask.data(),P))return false;
        area=unsigned(std::count_if(mask.begin(),mask.end(),[](auto id){return id!=0;}));
        return valid=true;
    }
    Text paint(HDC dc,int x,int y,int w,int h){
        box(dc,x,y,w,h,rail);
        if(!valid)return L"Unavailable. Try New lot.";
        label(dc,adapter.name,x+px(18),y+px(6),w-px(265),px(38),14,ink,600);
        label(dc,L"Pit",x+w-px(164),y+px(6),px(60),px(38),14,RGB(255,163,110),600);
        label(dc,L"Chip",x+w-px(86),y+px(6),px(68),px(38),14,accent,600);
        int dw=std::min(w-px(32),(h-px(66))*W/H),dh=dw*H/W;
        int ox=x+(w-dw)/2,oy=y+px(46)+(h-px(60)-dh)/2;
        frame=source;
        if(showMask)for(int i=0;i<P;i++)if(mask[i]){
            auto color=mask[i]==1?0xffa36eu:0x69dec6u;
            frame[i]=((source[i]&0xfcfcfc)>>2)+3*((color&0xfcfcfc)>>2);
        }
        BITMAPINFO bmp{};auto& hdr=bmp.bmiHeader;
        hdr.biSize=sizeof hdr;hdr.biWidth=W;hdr.biHeight=-H;hdr.biPlanes=1;hdr.biBitCount=32;
        StretchDIBits(dc,ox,oy,dw,dh,0,0,W,H,frame.data(),&bmp,DIB_RGB_COLORS,SRCCOPY);
        if(showBoxes)for(unsigned i=0;i<count;i++){
            auto& o=objects[i];
            auto color=o.label==1?RGB(255,163,110):accent;
            auto pen=CreatePen(PS_SOLID,px(2),color);
            auto old=SelectObject(dc,pen),brush=SelectObject(dc,GetStockObject(NULL_BRUSH));
            int l=ox+int(dw*o.left/W),t=oy+int(dh*o.top/H);
            Rectangle(dc,l,t,ox+int(dw*o.right/W),oy+int(dh*o.bottom/H));
            SelectObject(dc,brush);SelectObject(dc,old);DeleteObject(pen);
            label(dc,std::to_wstring(int(o.score*100+.5f))+L"%",l,t-px(21),px(50),px(20),13,color,650);
        }
        return std::to_wstring(count)+L" defects    /    "+std::to_wstring(area)+L" px";
    }
};


struct OnnxLab {
    IOX_Handle session{};
    IOX_Info info{};
    Text file,notice;
    uint32_t width=0,height=0,objects=0,area=0;
    std::vector<uint8_t> rgb;
    std::vector<uint32_t> frame;
    std::vector<IGS_Box> boxes=std::vector<IGS_Box>(1024);
    bool valid=false;
    const wchar_t* names[4]={L"YOLO v8",L"YOLO v5",L"U-Net",L"Binary mask"};
    const wchar_t* files[4]={L"yolo8.onnx",L"yolo5.onnx",L"unet.onnx",L"binary.onnx"};
    void close(){if(session)IOX_Close(session);session=0;}
    Text demo(int task){
        wchar_t path[32768]{};
        GetModuleFileNameW(nullptr,path,32768);
        Text dir=path;
        return dir.substr(0,dir.find_last_of(L"\\/")+1)+files[task-1];
    }
    bool load(Text path,uint32_t task,uint32_t backend){
        IOX_Config cfg{backend,task,0,0};
        IOX_Handle next=0;
        int rc=IOX_Open(path.c_str(),&cfg,&next);
        if(rc){
            wchar_t msg[128];
            swprintf_s(msg,L"Open failed   /   %d   /   %08X",rc,unsigned(IOX_LastError()));
            notice=msg;return false;
        }
        close();session=next;file=path;
        IOX_Query(session,&info);
        return predict();
    }
    void sample(){
        SpatialLab tray;
        tray.generate();
        width=tray.W;height=tray.H;
        rgb.resize(size_t(width)*height*3);
        size_t i=0;
        for(auto v:tray.source){
            rgb[i++]=uint8_t(v>>16);rgb[i++]=uint8_t(v>>8);rgb[i++]=uint8_t(v);
        }
    }
    bool predict(){
        valid=false;objects=area=0;
        if(rgb.empty())sample();
        if(!session){notice=L"Select a model";return false;}
        frame.resize(size_t(width)*height);
        for(size_t i=0;i<frame.size();i++)
            frame[i]=(uint32_t(rgb[3*i])<<16)|(uint32_t(rgb[3*i+1])<<8)|rgb[3*i+2];
        int rc=0;
        if(info.config.task<=IOX_YOLO5){
            rc=IOX_Detect(session,rgb.data(),rgb.size(),width,height,.50f,.45f,boxes.data(),1024,&objects);
        }else{
            std::vector<uint32_t> labels(frame.size());
            rc=IOX_Segment(session,rgb.data(),rgb.size(),width,height,labels.data(),labels.size());
            for(size_t i=0;i<labels.size();i++)if(labels[i]){
                ++area;
                auto color=labels[i]==1?0xffa36eu:labels[i]==2?0x69dec6u:0x92a5fau;
                frame[i]=((frame[i]&0xfcfcfc)>>2)+3*((color&0xfcfcfc)>>2);
            }
        }
        if(rc){notice=L"Inference error   /   "+std::to_wstring(rc);return false;}
        notice=info.config.task<=IOX_YOLO5?std::to_wstring(objects)+L" objects":std::to_wstring(area)+L" foreground px";
        return valid=true;
    }
    void act(HWND hwnd,int k){
        if(k==2){
            load(file.empty()?demo(1):file,session?info.config.task:1,
                 session && info.config.backend==IOX_CPU?IOX_GPU:IOX_CPU);
            return;
        }
        int task=0;
        if(!k){
            auto menu=CreatePopupMenu();
            for(int i=0;i<4;i++)AppendMenuW(menu,MF_STRING,i+1,(Text(L"Demo   /   ")+names[i]).c_str());
            AppendMenuW(menu,MF_SEPARATOR,0,nullptr);
            for(int i=0;i<4;i++)AppendMenuW(menu,MF_STRING,i+5,(Text(L"Open ONNX   /   ")+names[i]).c_str());
            AppendMenuW(menu,MF_SEPARATOR,0,nullptr);
            AppendMenuW(menu,MF_STRING,9,L"Restore tray");
            POINT pt;GetCursorPos(&pt);
            int cmd=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_NONOTIFY,pt.x,pt.y,0,hwnd,nullptr);
            DestroyMenu(menu);
            if(!cmd)return;
            if(cmd==9){sample();predict();return;}
            if(cmd<=4){load(demo(cmd),cmd,session?info.config.backend:IOX_GPU);return;}
            task=cmd-4;
        }
        wchar_t path[2048]{};
        OPENFILENAMEW dlg{sizeof dlg};dlg.hwndOwner=hwnd;dlg.lpstrFile=path;dlg.nMaxFile=2048;
        dlg.Flags=OFN_FILEMUSTEXIST|OFN_NOCHANGEDIR;
        dlg.lpstrFilter=task?L"Trusted ONNX\0*.onnx\0\0":L"Images\0*.png;*.jpg;*.jpeg;*.bmp;*.tif;*.tiff\0\0";
        if(!GetOpenFileNameW(&dlg))return;
        if(task){load(path,task,session?info.config.backend:IOX_GPU);return;}
        uint32_t w=0,h=0;
        if(IOX_LoadRGB(path,nullptr,0,&w,&h)){notice=L"Cannot open image";return;}
        std::vector<uint8_t> pixels(size_t(w)*h*3);
        if(IOX_LoadRGB(path,pixels.data(),pixels.size(),&w,&h)){notice=L"Cannot decode image";return;}
        pixels.resize(size_t(w)*h*3);
        rgb.swap(pixels);width=w;height=h;predict();
    }
    Text paint(HDC dc,int x,int y,int w,int h){
        box(dc,x,y,w,h,rail);
        if(!valid){label(dc,notice,x,y,w,h,17,ink,500,DT_CENTER);return L"Choose a model or backend";}
        label(dc,Text(names[info.config.task-1])+L"    /    "+file.substr(file.find_last_of(L"\\/")+1),
              x+px(18),y+px(6),w/2-px(20),px(38),14,ink,600);
        label(dc,info.adapter,x+w/2,y+px(6),w/2-px(18),px(38),13,accent,500,DT_RIGHT);
        double factor=std::min(double(w-px(32))/width,double(h-px(66))/height);
        int dw=std::max(1,int(width*factor)),dh=std::max(1,int(height*factor));
        int ox=x+(w-dw)/2,oy=y+px(46)+(h-px(60)-dh)/2;
        BITMAPINFO bmp{};auto& hdr=bmp.bmiHeader;
        hdr.biSize=sizeof hdr;hdr.biWidth=LONG(width);hdr.biHeight=-LONG(height);hdr.biPlanes=1;hdr.biBitCount=32;
        StretchDIBits(dc,ox,oy,dw,dh,0,0,width,height,frame.data(),&bmp,DIB_RGB_COLORS,SRCCOPY);
        for(uint32_t i=0;i<objects;i++){
            auto& o=boxes[i];
            auto color=o.label==1?RGB(255,163,110):accent;
            auto pen=CreatePen(PS_SOLID,px(2),color);
            auto old=SelectObject(dc,pen),brush=SelectObject(dc,GetStockObject(NULL_BRUSH));
            int l=ox+int(factor*o.left),t=oy+int(factor*o.top);
            Rectangle(dc,l,t,ox+int(factor*o.right),oy+int(factor*o.bottom));
            SelectObject(dc,brush);SelectObject(dc,old);DeleteObject(pen);
            label(dc,L"#"+std::to_wstring(o.label)+L"  "+std::to_wstring(int(o.score*100+.5f))+L"%",
                  l,std::max(oy,t-px(21)),px(85),px(20),13,color,650);
        }
        return notice;
    }
};

struct Gallery {
    OnnxLab onnx;
    SpatialLab lab;
    Inference ai;
    Accelerator gpu;
    Processing proc;
    Imaging im;
    bool testing=false;
    bool inside(POINT pt)const{
        return pt.x>=left() && pt.x<left()+span() && pt.y>=top() && pt.y<top()+height();
    }
    HWND host{};
    IA_Handle dashboard{},ribbon{};
    IU_Handle editor{};
    int page=0,w=0,h=0,hover=-1,plot=0,lot=1;
    uint64_t signal=0;
    bool paused=false,wafer=true,folded=false,ascending=true;
    uint64_t sequence=0;
    Text note=L"";
    std::vector<uint8_t> picture,mask;
    int left()const{return px(238);}
    int span()const{return w-left()-px(28);}
    int top()const{return px(108);}
    int height()const{return h-top()-px(98);}
    RECT action(int i)const{
        int x=w-px(28+(3-i)*134);
        return {x,h-px(65),x+px(126),h-px(27)};
    }
    int hit(POINT pt)const{
        for(int i=0;i<15;i++){
            RECT r{px(12),px(125+i*31),px(198),px(155+i*31)};
            if(PtInRect(&r,pt))return i;
        }
        for(int i=0;i<3;i++){auto r=action(i);if(PtInRect(&r,pt))return 20+i;}
        return -1;
    }
    bool sample(){
        ++sequence;
        constexpr int nx=384,ny=240;
        picture.resize(nx*ny*3);mask.resize(nx*ny);
        bool reject=sequence%9==0;
        for(int y=0;y<ny;y++)for(int x=0;x<nx;x++){
            int i=y*nx+x;
            double dx=x-192,dy=y-120,d=sqrt(dx*dx+dy*dy);
            double a=atan2(dy,dx)+sequence*.025;
            double phase=remainder(a,3.14159265/4);
            double radial=d*cos(phase)-78,delta=d*sin(phase);
            bool hole=radial*radial+delta*delta<78;
            bool metal=d>43 && d<107 && !hole;
            bool scratch=reject && abs(dx-55+dy*.19)<2 && abs(dy)<23;
            int l=metal?int(145+28*cos(a*2)+7*sin(d*2.8)):23;
            if(abs(d-103)<1 || abs(d-48)<1 || abs(d-94)<1)l=207;
            if(scratch)l=37;
            mask[i]=scratch?255:0;
            picture[3*i]=uint8_t(l+16);picture[3*i+1]=uint8_t(l+7);picture[3*i+2]=uint8_t(l);
        }
        IA_Frame frame{sizeof(IA_Frame),uint32_t(reject?IA_REJECT:IA_PASS),sequence,10.,
            14.+4*sin(sequence*.21)+(reject?8.:0.),nx,ny,picture.data(),mask.data(),picture.size(),mask.size()};
        frame.metrics=7;
        frame.cpuPercent=22.+6*sin(sequence*.13);
        frame.gpuPercent=48.+9*sin(sequence*.19);
        frame.memoryPercent=38.+2*sin(sequence*.04);
        return IA_Submit(dashboard,&frame)!=0;
    }
    bool bind(){
        const wchar_t* units[]={L"mm",L"px",L"deg"};
        IG_Column cols[]={{L"Inspection",176,IG_READONLY},{L"Limit",100,IG_DECIMAL,0,500},
            {L"Unit",88,IG_CHOICE,0,0,units,3},{L"Enabled",100,IG_CHECK}};
        const wchar_t* data[]={
            L"Bore diameter",L"28.50",L"mm",L"1", L"Edge angle",L"12.00",L"deg",L"1",
            L"Surface scratch",L"6.00",L"px",L"1", L"Pitch circle",L"84.00",L"mm",L"0",
            L"Concentricity",L"0.05",L"mm",L"1", L"Chamfer",L"1.25",L"mm",L"1",
            L"Offset",L"0.12",L"mm",L"1", L"Outer diameter",L"107.00",L"mm",L"1"};
        return IG_Bind(editor,1,cols,4,data,8) && IU_Select(editor,1,0,1,IU_CELL);
    }
    bool init(HWND window){
        host=window;
        dashboard=IA_Dashboard(96,48*1024*1024);
        for(int i=0;i<54;i++)if(!sample())return false;
        editor=IU_Create(host,101,{0,0,700,430},0);
        if(!editor || !IU_Panel(editor,1,L"Station 01   /   Tolerances",{10,10,608,348}) || !bind())return false;
        IA_Command commands[]={
            {1,1,11,IU_ICON_OPEN,IA_QUICK,L"Inspect",L"Recipe",L"Open"},
            {1,1,12,IU_ICON_SAVE,IA_QUICK,L"Inspect",L"Recipe",L"Save"},
            {1,2,13,IU_ICON_CAMERA,0,L"Inspect",L"Capture",L"Capture"},
            {1,2,14,IU_ICON_START,IA_TOGGLE,L"Inspect",L"Capture",L"Run"},
            {1,2,15,IU_ICON_TRIGGER,IA_SMALL,L"Inspect",L"Capture",L"Trigger"},
            {1,2,16,IU_ICON_SETTINGS,IA_SMALL,L"Inspect",L"Capture",L"Options"},
            {1,3,17,IU_ICON_ALARM,IA_TOGGLE,L"Inspect",L"Alerts",L"Alarm"},
            {2,4,21,IU_ICON_CHART,0,L"Review",L"Analysis",L"Trends"},
            {2,4,22,IU_ICON_INSPECT,0,L"Review",L"Analysis",L"Inspect"},
            {2,4,23,IU_ICON_FIT,0,L"Review",L"Analysis",L"Fit"}};
        ribbon=IA_Ribbon(host,102,0,commands,UINT(std::size(commands)));
        if(!ribbon || !im.init(host) || !proc.init())return false;
        resize();return true;
    }
    void close(){
        onnx.close();lab.close();ai.close();gpu.close();proc.close();im.close();IA_Close(ribbon);IU_Close(editor);IA_Release(dashboard);
        ribbon=dashboard=editor=0;
    }
    void resize(){
        RECT r{};GetClientRect(host,&r);w=r.right;h=r.bottom;
        if(!ribbon || !w || !h)return;
        MoveWindow(im.canvas,left(),top(),span(),height(),TRUE);
        ShowWindow(im.canvas,page==6?SW_SHOWNA:SW_HIDE);
        auto child=HWND(IU_Window(editor));
        MoveWindow(child,left(),top(),span(),height(),TRUE);
        ShowWindow(child,page==1?SW_SHOWNA:SW_HIDE);
        IA_Resize(ribbon,left(),top(),span());
        ShowWindow(GetDlgItem(host,102),page==4?SW_SHOWNA:SW_HIDE);
        InvalidateRect(host,nullptr,FALSE);
    }
    void events(){
        IU_Event e{};
        while(IU_Poll(editor,&e))if(e.action==IU_EDITED)
            note=L"Saved in memory  /  Row "+std::to_wstring(e.value+1);
        uint32_t cmd=0;int checked=0;
        while(IA_Next(ribbon,&cmd,&checked)){
            note=L"Command "+std::to_wstring(cmd)+(checked?L"   ·   On":L"   ·   Received");
        }
    }
    void choose(int id){
        if(id>=0 && id<15){
            page=id;proc.message.clear();if(page==10)proc.valid=proc.predict();note.clear();im.state.clear();resize();
            if(page==14 && !onnx.session)onnx.load(onnx.demo(1),1,testing?IOX_CPU:IOX_GPU);
            if(page==13 && !lab.valid)lab.run(testing);
            if(page==12 && !ai.valid)ai.act(host,2,testing);
            if(page==11 && !gpu.valid)gpu.run(testing);
            if(page==7 && !im.start3D(span(),height(),testing))im.state=L"3D device unavailable";
            return;
        }
        if(id<20 || id>22)return;
        int k=id-20;
        if(page==0){
            if(k==0)note=IA_Browse(dashboard,1,1)?L"":L"Oldest retained reject";
            if(k==1){IA_Select(dashboard,0);paused=false;note.clear();}
            if(k==2)paused=!paused;
        }else if(page==1){
            if(k==0){IU_Sort(editor,1,1,ascending);ascending=!ascending;}
            if(k==1){
                int row,col;wchar_t value[64]{};
                if(IU_Selection(editor,1,&row,&col) && IG_Read(editor,1,row,1,value,64)){
                    wchar_t next[64];swprintf_s(next,L"%.2f",_wtof(value)+.01);
                    if(!IG_Write(editor,1,row,1,next))note=L"Limit out of range";
                }
            }
            if(k==2 && bind())note=L"Defaults restored";
        }else if(page==2)plot=k;
        else if(page==3){if(k==2)++lot;else wafer=k==0;}
        else if(page==5){if(!im.update(k))im.state=L"Inspection failed";}
        else if(page==6){
            im.state.clear();
            if(!k)im.open(false);
            if(k==1){
                bool next=!im.lineMode;
                if(!IV2D_Tool(im.view,next?IV_PROFILE:IV_ROI))im.lineMode=next;
            }
            if(k==2){IV2D_Tool(im.view,IV_CLEAR);IV2D_Fit(im.view);im.lineMode=false;}
        }else if(page==7 && im.scene){
            if(!k)im.open(true);
            if(k==1 && !im.loadPart(!im.cloud))im.state=L"Geometry rejected";
            if(k==2){
                IV_Point axis=im.section?IV_Point{}:IV_Point{0,1,0};
                if(!IV3_Section(im.scene,{},axis,1,0xf2b766))im.section=!im.section;
            }
        }
        else if(page==14)onnx.act(host,k);
        else if(page==13){
            if(!k)lab.showBoxes=!lab.showBoxes;
            else if(k==1)lab.showMask=!lab.showMask;
            else {++lab.lot;lab.run(testing);}
        }
        else if(page==12)ai.act(host,k,testing);
        else if(page==11){
            if(k==1){gpu.close();gpu.side=gpu.side==512?128:gpu.side*2;}
            if(k==2)gpu.resident=!gpu.resident;
            gpu.run(testing);
        }
        else if(page>=8)proc.act(host,page,k);
        else if(page==4){
            if(k<2)IA_Tab(ribbon,k+1);
            else {folded=!folded;IA_Fold(ribbon,folded);resize();}
        }
        InvalidateRect(host,nullptr,FALSE);
    }
    bool paint(HDC dc){
        if(w<px(800)||h<px(480))return false;
        fill(dc,{0,0,w,h},paper);
        fill(dc,{0,0,px(210),h},rail);
        fill(dc,{px(209),0,px(210),h},stroke);
        for(int i=0;i<3;i++)box(dc,px(23+i*7),px(32+i*3),px(4),px(25-i*6),
            i==1?accent:RGB(144,165,250),2);
        label(dc,L"SDK Gallery",px(58),px(19),px(145),px(46),21,ink,650);
        label(dc,L"Industrial SDK / Preview 9",px(24),px(65),px(175),px(18),12,muted);
        label(dc,L"WORKSPACES",px(24),px(110),px(170),px(24),11,muted,600);
        for(int i=0;i<15;i++){
            int y=px(125+i*31);
            if(i==page || hover==i)box(dc,px(12),y,px(186),px(30),i==page?RGB(35,62,63):stroke);
            label(dc,(i<9?L"0":L"")+std::to_wstring(i+1),px(24),y,px(29),px(30),12,i==page?accent:muted);
            label(dc,titles[i],px(52),y,px(144),px(30),14,i==page?accent:ink,550);
        }
        if(h>=px(660))label(dc,L"1–9, 0, A, G, I, D, O",px(24),h-px(63),px(166),px(30),13,muted);
        label(dc,titles[page],left(),px(21),span()-px(150),px(42),28,ink,650);
        label(dc,descriptions[page],left(),px(65),span(),px(24),14,muted);
        box(dc,w-px(158),px(34),px(130),px(28),RGB(34,59,59),14);
        label(dc,page==14?(!onnx.session?L"UNAVAILABLE":onnx.info.config.backend==IOX_CPU?L"CPU":L"GPU"):page==13?(!lab.valid?L"UNAVAILABLE":lab.adapter.software?L"WARP":L"GPU"):page==12?(!ai.valid?L"UNAVAILABLE":ai.adapter.software?L"WARP":L"GPU"):page==11?(!gpu.valid?L"UNAVAILABLE":gpu.info.software?L"WARP":L"GPU"):page==6?L"IMAGE":page==7?(im.software?L"SOFTWARE":L"D3D11"):page==10?(proc.model?L"CPU MODEL":L"LINEAR DEMO"):page==9?L"CPU":L"SIMULATION",w-px(158),px(34),px(130),px(28),11,accent,650,DT_CENTER);
        bool ok=true;
        Text status=note;
        if(page==0){
            ok=IA_Draw(dashboard,dc,{left(),top(),span(),height()},0,1,1)!=0;
            IA_Summary summary{};IA_Get(dashboard,&summary);
            if(status.empty())status=Text(summary.live?(paused?L"Paused":L"Live"):L"Pinned")+
                L"    /    Frame "+std::to_wstring(summary.selected);
        }else if(page==2 || page==3){
            int saved=SaveDC(dc);SetViewportOrgEx(dc,left(),top(),nullptr);
            if(page==2){
                double data[192];uint32_t colors[]={0x67dcca,0x91a9ff};
                for(int i=0;i<96;i++){
                    double t=(i+signal)*.115;
                    data[2*i]=36+9*sin(t)+3*cos(2*t);
                    data[2*i+1]=22+6*sin(t+1)+cos(3*t);
                }
                ok=IP_Chart(dc,span(),height(),0,data,96,2,colors,plot+1)!=0;
                status=L"2 channels   /   96 samples";
            }else{
                int bins[576];
                for(int i=0;i<576;i++)bins[i]=((i*31+lot*7)%71<4)?1+i%3:0;
                ok=IP_Map(dc,span(),height(),0,bins,24,24,wafer)!=0;
                status=L"Lot "+std::to_wstring(lot)+L"   /   24 × 24";
            }
            RestoreDC(dc,saved);
        }else if(page==4){
            int y=top()+IA_Height(ribbon)+px(30);
            box(dc,left(),y,span(),px(122),rail);
            label(dc,L"COMMAND EVENT",left()+px(24),y+px(20),span()-px(48),px(24),12,accent,600);
            label(dc,note.empty()?L"Choose a ribbon command":note,left()+px(24),y+px(46),span()-px(48),px(54),22,ink,600);
            status=L"Local events only";
        }else if(page==5){
            im.preview(dc,left(),top(),span(),height());
            status=im.state.empty()?std::to_wstring(im.objects.size())+L" defects   /   32 parts":im.state;
        }else if(page==6){
            status=im.details();
        }else if(page==7){
            ok=im.draw3D(dc,left(),top(),span(),height());
            status=ok?(im.state.empty()?(im.cloud?L"Height scan":L"Triangle mesh"):im.state):L"3D rendering failed";
        }else if(page==14)status=onnx.paint(dc,left(),top(),span(),height());
        else if(page==13)status=lab.paint(dc,left(),top(),span(),height());
        else if(page==12)status=ai.paint(dc,left(),top(),span(),height());
        else if(page==11)status=gpu.paint(dc,left(),top(),span(),height());
        else if(page>=8)status=proc.paint(dc,page,left(),top(),span(),height());
        else if(status.empty())status=L"8 checks   /   In memory";
        label(dc,status,left(),h-px(65),span()-px(416),px(38),13,muted,500);
        for(int i=0;i<3;i++){
            auto r=action(i);
            bool selected=(page==13 && ((i==0 && lab.showBoxes) || (i==1 && lab.showMask))) || (page==5 && im.filter==i) || (page==7 && im.section && i==2) || (page==2 && plot==i) || (page==3 && i==(wafer?0:1));
            box(dc,r.left,r.top,r.right-r.left,r.bottom-r.top,selected?accent:hover==20+i?RGB(66,72,88):stroke);
            Text name=actions[page][i];
            if(page==14 && i==2 && onnx.session && !onnx.info.config.backend)name=L"Use GPU";
            if(page==11 && i==2 && gpu.resident)name=L"With uploads";
            if(page==8 && proc.state.state==IX_RUNNING && i!=1)name=i?L"Stop":L"Advance";
            if(page==9 && i==2 && proc.standard)name=L"Scale 0–1";
            if(page==0 && i==2 && paused)name=L"Resume";
            if(page==6 && i==1 && im.lineMode)name=L"ROI mode";
            if(page==7 && i==1 && im.cloud)name=L"Mesh";
            if(page==7 && i==2 && im.section)name=L"Full scene";
            if(page==4 && i==2 && folded)name=L"Expand";
            label(dc,name,r.left,r.top,r.right-r.left,r.bottom-r.top,13,selected?paper:ink,550,DT_CENTER);
        }
        return ok;
    }
} app;

LRESULT CALLBACK proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    switch(msg){
    case WM_ERASEBKGND:return 1;
    case WM_GETMINMAXINFO:
        reinterpret_cast<MINMAXINFO*>(lp)->ptMinTrackSize={px(940),px(660)};return 0;
    case WM_SIZE:if(app.host && !IsIconic(hwnd))app.resize();return 0;
    case WM_PAINT:{
        PAINTSTRUCT ps{};auto dc=BeginPaint(hwnd,&ps);
        if(app.host && app.w && app.h){
            auto mem=CreateCompatibleDC(dc);
            auto bmp=CreateCompatibleBitmap(dc,app.w,app.h);
            auto prev=SelectObject(mem,bmp);
            app.paint(mem);
            BitBlt(dc,0,0,app.w,app.h,mem,0,0,SRCCOPY);
            SelectObject(mem,prev);DeleteObject(bmp);DeleteDC(mem);
        }
        EndPaint(hwnd,&ps);return 0;
    }
    case WM_TIMER:{
        auto before=app.note;
        app.events();
        if(app.page==0 && !app.paused)app.sample();
        if(app.page==2)++app.signal;
        if(app.page==4){
            RECT r{};GetWindowRect(GetDlgItem(hwnd,102),&r);
            if(r.bottom-r.top!=IA_Height(app.ribbon)){
                app.folded=IA_Height(app.ribbon)<px(80);
                app.resize();
            }
        }
        if(app.note!=before || app.page==0 || app.page==2 || app.page==6)InvalidateRect(hwnd,nullptr,FALSE);
        return 0;
    }
    case WM_MOUSEWHEEL:{
        POINT p{GET_X_LPARAM(lp),GET_Y_LPARAM(lp)};ScreenToClient(hwnd,&p);
        if(app.page==7 && app.inside(p)){
            IV3_Zoom(app.im.scene,p.x-app.left(),p.y-app.top(),std::pow(1.15,GET_WHEEL_DELTA_WPARAM(wp)/120.));
            InvalidateRect(hwnd,nullptr,FALSE);
        }
        return 0;
    }
    case WM_LBUTTONDOWN:case WM_RBUTTONDOWN:{
        POINT p{GET_X_LPARAM(lp),GET_Y_LPARAM(lp)};
        if(app.page==7 && app.inside(p)){
            SetFocus(hwnd);SetCapture(hwnd);app.im.last=p;app.im.drag=true;
            IV_Hit hit{};
            app.im.state.clear();
            if(!IV3_Pick(app.im.scene,p.x-app.left(),p.y-app.top(),&hit) && hit.id){
                wchar_t info[128];
                swprintf_s(info,L"XYZ    %.2f    %.2f    %.2f mm",hit.position.x*1000,hit.position.y*1000,hit.position.z*1000);
                app.im.state=info;
            }
            InvalidateRect(hwnd,nullptr,FALSE);
        }
        return 0;
    }
    case WM_CAPTURECHANGED:app.im.drag=false;return 0;
    case WM_MOUSEMOVE:{
        if(app.im.drag && app.page==7){
            POINT p{GET_X_LPARAM(lp),GET_Y_LPARAM(lp)};
            auto fn=(wp&MK_RBUTTON)?IV3_Pan:IV3_Orbit;
            fn(app.im.scene,p.x-app.im.last.x,p.y-app.im.last.y);
            app.im.last=p;InvalidateRect(hwnd,nullptr,FALSE);return 0;
        }
        int next=app.hit({GET_X_LPARAM(lp),GET_Y_LPARAM(lp)});
        if(next!=app.hover){app.hover=next;InvalidateRect(hwnd,nullptr,FALSE);}
        if(next>=0)SetCursor(LoadCursor(nullptr,IDC_HAND));
        return 0;
    }
    case WM_RBUTTONUP:case WM_LBUTTONUP:
        if(app.im.drag){ReleaseCapture();app.im.drag=false;return 0;}
        if(msg==WM_LBUTTONUP)app.choose(app.hit({GET_X_LPARAM(lp),GET_Y_LPARAM(lp)}));return 0;
    case WM_KEYDOWN:
        if(app.page==7 && (wp=='F'||wp=='W')){
            if(wp=='F')IV3_Fit(app.im.scene);else app.im.wire=!app.im.wire;
            InvalidateRect(hwnd,nullptr,FALSE);return 0;
        }
        if(wp>='1' && wp<='9'){app.choose(int(wp-'1'));return 0;}
        if(wp=='O'){app.choose(14);return 0;}
        if(wp=='D'){app.choose(13);return 0;}
        if(wp=='I'){app.choose(12);return 0;}
        if(wp=='G'){app.choose(11);return 0;}
        if(wp=='0'||wp=='A'){app.choose(wp=='0'?9:10);return 0;}break;
    case WM_CLOSE:KillTimer(hwnd,1);app.close();DestroyWindow(hwnd);return 0;
    case WM_DESTROY:PostQuitMessage(0);return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
int test(HWND hwnd){
    auto r=app.ribbon,b=app.dashboard;
    if(!IA_Invoke(r,14))return 10;
    uint32_t cmd=0;int checked=0;
    if(!IA_Next(r,&cmd,&checked)||cmd!=14||!checked)return 11;
    if(!IA_Enable(r,14,0)||IA_Invoke(r,14)||!IA_Tab(r,2)||!IA_Invoke(r,21))return 12;
    int full=IA_Height(r);
    if(!IA_Fold(r,1)||IA_Height(r)>=full||!IA_Fold(r,0))return 13;
    if(!IA_Select(b,18)||!app.sample())return 14;
    IA_Summary s{};
    if(!IA_Get(b,&s)||s.selected!=18||s.live||s.rejected!=6||!IA_Browse(b,1,1))return 15;
    if(!IA_Get(b,&s)||s.selected!=9||!IA_Select(b,0))return 16;
    auto g=app.editor;
    if(!IU_Sort(g,1,1,1)||!IU_Select(g,1,0,1,IU_CELL))return 20;
    wchar_t buf[80]{};
    if(IG_Write(g,1,0,0,L"No")||IG_Write(g,1,0,1,L"800")||
       IG_Paste(g,1,L"77\tbad")||!IG_Read(g,1,0,1,buf,80)||wcscmp(buf,L"28.50"))return 21;
    if(!IG_Paste(g,1,L"30.75\tpx")||!IG_Read(g,1,0,1,buf,80)||wcscmp(buf,L"30.75"))return 22;
    if(!IG_Write(g,1,0,1,L"27.25")||!IU_Select(g,1,0,1,IU_CELL)||
       !IG_Copy(g,1,buf,80)||wcscmp(buf,L"27.25"))return 23;
    auto dc=GetDC(hwnd);auto mem=CreateCompatibleDC(dc);
    auto bmp=CreateCompatibleBitmap(dc,app.w,app.h);
    auto prev=SelectObject(mem,bmp);
    bool ok=true;
    for(int i=0;i<15;i++){
        app.choose(i);
        ok=app.paint(mem) && ok;
    }
    if(!app.onnx.valid || app.onnx.objects!=4)return 90;
    if(!app.onnx.load(app.onnx.demo(3),3,IOX_CPU) || !app.onnx.area || !app.paint(mem))return 91;
    app.choose(13);
    if(!app.lab.valid || !app.lab.adapter.software || app.lab.count!=4 || !app.lab.area)return 80;
    app.choose(20);app.choose(21);app.choose(22);
    if(app.lab.showMask || app.lab.showBoxes || !app.lab.valid || app.lab.count!=4 || !app.paint(mem))return 81;
    app.choose(12);
    if(!app.ai.valid || !app.ai.adapter.software || app.ai.ranks[0][0].label!=1 || app.ai.ranks[1][0].label!=0)return 70;
    app.choose(21);
    if(!app.ai.valid || app.ai.ranks[0][0].label!=0 || !app.paint(mem))return 71;
    app.choose(11);
    if(!app.gpu.valid || app.gpu.delta>1e-4 || !app.gpu.info.software)return 60;
    app.choose(22);
    if(!app.gpu.valid || !app.gpu.resident || app.gpu.delta>1e-4 || !app.paint(mem))return 61;
    app.choose(8);app.choose(20);app.choose(20);
    if(app.proc.state.step!=1 || !app.paint(mem))return 50;
    app.choose(9);app.choose(21);app.choose(22);
    if(!app.proc.standard || app.proc.channel!=1 || !app.proc.valid || !app.paint(mem))return 51;
    app.choose(10);auto first=app.proc.scores[0].label;app.choose(21);
    if(!app.proc.valid || first==app.proc.scores[0].label || !app.paint(mem))return 52;
    app.choose(7);
    auto frame=app.im.frame();
    if(app.im.objects.size()!=3 || !app.im.update(1) || !app.im.update(2))return 40;
    IV_Box box{0,0,80,90};IV_Distribution dist{};uint64_t bins[256]{};
    if(IV_Stats(&frame,&box,&dist,bins)||dist.count!=7200)return 41;
    MSG pending{};
    while(PeekMessageW(&pending,nullptr,WM_APP+128,WM_APP+128,PM_REMOVE))DispatchMessageW(&pending);
    uint32_t found=0;
    IV2D_Stats stats{sizeof(IV2D_Stats)};
    if(IV2D_GetStats(app.im.view,&stats)||stats.lastId!=1 ||
       IV2D_Analyze(app.im.view,225,255,10,&found)||found!=3 ||
       IV2D_Tool(app.im.view,IV_PROFILE)||IV2D_Tool(app.im.view,IV_CLEAR))return 42;
    if(!app.im.loadPart(true) || IV3_Orbit(app.im.scene,32,24) ||
       IV3_Pan(app.im.scene,3,-4) || IV3_Zoom(app.im.scene,100,70,1.25) ||
       !app.paint(mem))return 43;
    if(!app.im.loadPart(false))return 44;
    app.choose(22);
    if(!app.im.section || !app.paint(mem))return 45;
    SelectObject(mem,prev);DeleteObject(bmp);DeleteDC(mem);ReleaseDC(hwnd,dc);
    auto history=IA_Dashboard(2,8);
    if(!history)return 30;
    uint8_t pixel[3]={1,2,3};
    IA_Frame sample{sizeof(IA_Frame),IA_PASS,1,10,1,1,1,pixel,nullptr,3,0};
    sample.metrics=1;sample.cpuPercent=101;
    if(IA_Submit(history,&sample))return 31;
    sample.cpuPercent=50;sample.bgrBytes=2;
    if(IA_Submit(history,&sample))return 32;
    sample.bgrBytes=3;
    if(!IA_Submit(history,&sample) || IA_Submit(history,&sample) || !IA_Select(history,1))return 33;
    bool submitted=true;
    std::thread producer([&]{
        for(int i=2;i<=200;i++){
            sample.id=i;
            if(!IA_Submit(history,&sample))submitted=false;
        }
    });
    for(int i=0;i<100;i++)ok=IA_Get(history,&s) && s.retained<=2 && s.selected==1 && ok;
    producer.join();
    if(!submitted || !IA_Get(history,&s) || s.passed!=200 || s.selected!=1 || s.retained!=2 ||
       IA_Select(history,1) || !IA_Select(history,0) || !IA_Get(history,&s) || s.selected!=200 ||
       !IA_Release(history) || IA_Get(history,&s))return 34;
    if(!ok || !IA_Reset(b) || !IA_Get(b,&s) || s.retained || s.passed)return 24;
    return 0;
}
}

int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR args,int show){
    bool testing=wcscmp(args,L"--test")==0;
    SetProcessDPIAware();
    scale=GetDpiForSystem();
    WNDCLASSW wc{};
    wc.hInstance=instance;wc.lpfnWndProc=proc;wc.lpszClassName=L"IndustrialGallery25";
    wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
    if(!RegisterClassW(&wc))return 1;
    RECT work{0,0,px(1140),px(760)};
    SystemParametersInfoW(SPI_GETWORKAREA,0,&work,0);
    int initialWidth=std::min(px(1140),int(work.right-work.left));
    int initialHeight=std::min(px(760),int(work.bottom-work.top));
    auto window=CreateWindowW(wc.lpszClassName,L"Industrial SDK   /   Gallery",
        WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,work.left+(work.right-work.left-initialWidth)/2,
        work.top+(work.bottom-work.top-initialHeight)/2,initialWidth,initialHeight,nullptr,nullptr,instance,nullptr);
    if(!window)return 2;
    BOOL dark=TRUE;
    DwmSetWindowAttribute(window,20,&dark,sizeof(dark));
    DwmSetWindowAttribute(window,35,&paper,sizeof(paper));
    app.testing=testing;
    if(!app.init(window)){SendMessageW(window,WM_CLOSE,0,0);return 3;}
    if(testing){
        auto result=test(window);
        SendMessageW(window,WM_CLOSE,0,0);
        return result;
    }
    SetTimer(window,1,100,nullptr);
    ShowWindow(window,show);
    MSG msg{};
    while(GetMessageW(&msg,nullptr,0,0)>0){
        if(IU_Translate(app.editor,&msg))continue;
        TranslateMessage(&msg);DispatchMessageW(&msg);
    }
    return int(msg.wParam);
}
