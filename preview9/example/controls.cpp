#define NOMINMAX
#include <windows.h>
#include <wincodec.h>
#include <d2d1.h>
#include <wrl/client.h>
#include <IndustrialControls.h>
#include <IndustrialPlots.h>
#include <algorithm>
#include <cstdio>
#include <thread>
#include <vector>
using Microsoft::WRL::ComPtr;
#define TEST(expr) do { if(!(expr)){std::fprintf(stderr,"UI test failed at %d: %s\n",__LINE__,#expr);return 1;} } while(0)

int main(){
    TEST(SUCCEEDED(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED)));
    HWND host=CreateWindowExW(0,L"STATIC",L"",WS_POPUP,0,0,800,600,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    TEST(host && IU_Version()==18);
    IU_Handle child=IU_Create(host,101,{0,0,600,400},0);
    TEST(child && IU_Window(child) && !IU_Create(host,101,{0,0,100,100},0));
    auto overlay=IU_AttachOverlay(host,0);
    TEST(overlay && !IU_AttachOverlay(host,0));
    int crossThread=1;
    std::thread other([&]{crossThread=IU_Theme(child,1);});
    other.join();
    TEST(!crossThread);
    for(auto h:{child,overlay}){
        IU_Item a{};
        a.size=sizeof(a);a.maximum=100;a.value=50;a.opacity=255;
        a.kind=IU_TOGGLE;a.id=100;a.rect={16,16,80,28};a.text=L"Run";
        TEST(IU_Set(h,0,&a));
        if(h==overlay){
            IU_Message(h,WM_SIZE,0,0);
            TEST(IU_Message(h,WM_KEYDOWN,VK_F6,0));
            TEST(IU_Message(h,WM_KEYDOWN,VK_SPACE,0));
        }else{
            SendMessageW(HWND(IU_Window(h)),WM_KEYDOWN,VK_F6,0);
            SendMessageW(HWND(IU_Window(h)),WM_KEYDOWN,VK_SPACE,0);
        }
        IU_Event event{};
        TEST(IU_Poll(h,&event) && event.action==IU_CHANGE && event.id==100 && event.value==1);
        TEST(IU_Remove(h,0,100));
        const wchar_t* choices[]={L"A",L"B"};
        for(unsigned i=0;i<=IU_PROGRESS;i++){
            a.id=i+1;a.kind=i;a.rect={10,10+int(i)*34,140,30};a.text=L"A";
            a.choices=i==IU_COMBO?choices:nullptr;a.count=i==IU_COMBO?2:0;
            TEST(IU_Set(h,0,&a));
        }
        TEST(IU_Colors(h,0,1,0x182024,0xffffff,0x66ccff));
        int v=-1;
        TEST(IU_Read(h,0,10,nullptr,0,&v)==2 && v==50);
        TEST(IU_Theme(h,1) && !IU_Theme(h,999));
        TEST(IU_Panel(h,11,L"Data",{200,20,300,220}));
        const wchar_t* values[]={L"Name",L"Status",L"B",L"Pass",L"A",L"Review"};
        TEST(IU_Grid(h,11,values,3,2,nullptr));
        TEST(IU_Select(h,11,1,1,IU_CELL));
        TEST(IU_Sort(h,11,0,1));
        int row=-1,col=-1;
        TEST(IU_Selection(h,11,&row,&col) && row==1 && col==1);
        TEST(IU_Select(h,11,0,0,IU_ROW) && !IU_Select(h,11,80,0,IU_CELL));
        TEST(IU_Panel(h,12,L"Settings",{200,260,320,160}));
        IU_Property setting{1,IU_INTEGER,L"Count",L"4",nullptr,0,10,-1,nullptr,0};
        TEST(IU_Properties(h,12,&setting,1));
        TEST(IU_Commit(h,12,1,L"8") && !IU_Commit(h,12,1,L"11"));
        wchar_t text[16]{};
        TEST(IU_Read(h,12,1,text,16,nullptr)==2 && text[0]==L'8');
        TEST(IU_Panel(h,13,L"Tools",{510,10,260,240}));
        a.kind=IU_BUTTON;a.id=1;a.rect={4,4,84,24};
        TEST(IU_Set(h,13,&a));a.id=2;TEST(IU_Set(h,13,&a));
        uint32_t ids[]={1,2};
        IU_Page pages[]={{L"First",ids,1},{L"Second",ids+1,1}};
        TEST(IU_Tabs(h,13,pages,2,0) && IU_SelectTab(h,13,1));
        TEST(IU_Split(h,13,0,90,ids+1,1));
        TEST(IU_ShowPanel(h,13,0) && IU_ShowPanel(h,13,1));
        TEST(IU_Tree(h,{530,300,190,170}));
        TEST(IU_Node(h,0,1,L"Project",1) && IU_Node(h,1,2,L"Part",0) && IU_SelectNode(h,2));
        TEST(IU_Status(h,L"Ready"));
        int widths[]={70,80};
        TEST(IU_Toolbar(h,ids,widths,2));
        TEST(IU_Dock(h,13,IU_RIGHT) && IU_Dock(h,13,IU_FLOATING));
        TEST(!IU_Dock(h,13,999));
        TEST(IU_Panel(h,14,L"Extra",{10,10,240,160}) && IU_RemovePanel(h,14));
        MSG msg{};
        TEST(!IU_Translate(h,&msg));
    }
    {
        ComPtr<IWICImagingFactory> wic;
        ComPtr<IWICBitmap> bitmap;
        ComPtr<ID2D1Factory> factory;
        ComPtr<ID2D1RenderTarget> rt;
        TEST(SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&wic))));
        TEST(SUCCEEDED(wic->CreateBitmap(800,600,GUID_WICPixelFormat32bppPBGRA,WICBitmapCacheOnLoad,&bitmap)));
        TEST(SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,factory.GetAddressOf())));
        TEST(SUCCEEDED(factory->CreateWicBitmapRenderTarget(bitmap.Get(),D2D1::RenderTargetProperties(),&rt)));
        rt->BeginDraw();
        TEST(IU_Draw(overlay,rt.Get()));
        TEST(SUCCEEDED(rt->EndDraw()));
        std::vector<BYTE> bytes(800*600*4);
        TEST(SUCCEEDED(bitmap->CopyPixels(nullptr,3200,UINT(bytes.size()),bytes.data())));
        TEST(std::any_of(bytes.begin(),bytes.end(),[](BYTE b){return b!=0;}));
        TEST(IU_Discard(overlay));
    }
    auto dc=CreateCompatibleDC(nullptr);
    auto bmp=CreateBitmap(440,280,1,32,nullptr);
    auto prev=SelectObject(dc,bmp);
    double values[]={0,1,4,2,3,1,2,2,1};
    int bins[]={0,1,2,0,-1,1,0,0,0};
    for(unsigned style=0;style<=IP_SPLINE;style++)TEST(IP_Chart(dc,440,280,0,values,9,1,nullptr,style));
    for(int mode=0;mode<2;mode++){
        TEST(IP_Matrix(dc,440,280,0,values,3,3,mode));
        TEST(IP_Map(dc,440,280,0,bins,3,3,mode));
    }
    SelectObject(dc,prev);DeleteObject(bmp);DeleteDC(dc);
    TEST(IU_Close(overlay) && !IU_Close(overlay) && IsWindow(host));
    TEST(DestroyWindow(host) && !IU_Window(child) && !IU_Close(child));
    CoUninitialize();
    puts("UI controls, plots, overlay and lifetime passed");
}
