# Industrial SDK · C++용 Modern MFC와 머신 비전

[English](README.md) · **한국어** · Windows x64 · 0.1.68-preview.8

기존 MFC 프로젝트에서 검사 화면을 개선해 보세요. **Community Preview 8**로 대화상자 리소스와 장비 제어 코드를 유지하면서 다크 테마, 셀 편집, 리본 메뉴와 도킹 창을 적용할 수 있습니다.

**[Community Preview 8 다운로드 · Windows x64 ZIP](https://raw.githubusercontent.com/4DMINE-Labs/IndustrialSDK/v0.1.68-preview.8/downloads/4DMINE-IndustrialUI-0.1.68-preview.8-win-x64.zip)**　·　[SHA-256](downloads/4DMINE-IndustrialUI-0.1.68-preview.8-win-x64.zip.sha256)

[릴리스 안내](https://github.com/4DMINE-Labs/IndustrialSDK/releases/tag/v0.1.68-preview.8) · [Visual Studio 연동](#내-mfc-프로젝트에-적용하기) · [AI 개발 가이드](#ai) · [로드맵](#roadmap) · [사용 조건](LICENSE.txt)

**설치 없이 체험하기** · ZIP 전체를 풀고 `bin/CommunityGallery.exe`를 실행하세요. 개인 비상업적 사용과 도입 전 사내 기술 평가는 무료입니다. 상업 개발과 장비 배포에는 별도 서면 허가가 필요합니다.

| 해 볼 작업 | 갤러리에서 | 예제 코드 |
|---|---|---|
| 테마와 검사 판정 비교 | **1–9**로 테마 선택, **T**로 허용오차 전환 | [Win32 테마](examples/preview.c) |
| 기존 표의 측정값 편집 | **F2**로 열고 Value 셀을 두 번 클릭한 뒤 Enter 또는 Esc | [MFC DataGrid](examples/02_MFC_Theme/main.cpp) |
| 리본과 도킹 창 사용 | **F3**으로 열고 Stations 제목을 드래그 | [MFC 작업창](examples/03_MFC_Native/main.cpp) |

![산업용 검사 갤러리에서 테마와 허용오차에 따라 12.04 mm 판정이 변하는 모습](images/mfc-ui-themes.gif)

시뮬레이션 측정값은 12.04 mm로 같습니다. 기준값 12.00 mm에서 허용오차를 ±0.05 mm에서 ±0.02 mm로 좁히면 판정이 바뀝니다.

## Preview 9 · 배포 준비 중

가상 부품의 영상을 읽고 검사 결과를 표시하는 과정을 Windows x64 갤러리에서 살펴보고 C와 C++ 예제로 직접 구현할 수 있도록 준비하고 있습니다. **현재 다운로드는 Preview 8입니다.** 아래 기능은 별도 패키지에서 검증하고 있습니다.

| 모듈 | Preview 9에서 체험할 기능 |
|---|---|
| Core | 가상 검사 시퀀스 실행과 시간 초과 확인 |
| Vision | 흑백 영상 이진화, 연결 영역 분석, 에지 확인 |
| Viewer | 2D 라인 프로파일 측정과 3D 메시 위치 선택 |
| Compute | 텐서 전처리와 CPU·Direct3D 연산 비교 |
| AI | 합성 ONNX 모델을 이용한 객체 검출과 영상 분할 |
| UI | 표 편집, 측정값 차트, 영상 위에 오버레이 표시 |

후보 패키지에는 API 헤더, 라이브러리, 오프라인 갤러리와 CMake 예제가 들어 있습니다. ONNX 예제 모델은 입출력 확인용입니다. 실제 검사에는 현장 영상으로 검증한 모델이 필요합니다. 기존 Preview 8과 새 SDK는 별도 폴더에서 사용하세요.

## 네이티브 리본과 도킹 창

> **호환성 안내** · `CWinApp`과 `CWinAppEx`를 모두 지원합니다. 레지스트리 키나 프로필 이름이 없으면 프레임 설정 복원과 저장을 건너뜁니다. 기존 설정이 있으면 MFC 동작을 유지합니다. **`lib/IndustrialMfc.lib`를 교체하고 앱을 정리한 뒤 다시 빌드해 링크하세요.** DLL 교체만으로는 수정이 적용되지 않습니다. CMake에서 `-DMINE_MFC=ON`으로 `NativeWorkspace`와 `NativeWorkspaceEx`를 함께 빌드할 수 있습니다.

갤러리에서 **F3**를 누르거나 `bin/NativeWorkspace.exe`를 실행하세요. 리본에서 **Setup**은 검사 설정, **Theme**은 다음 테마, **Menu**는 네이티브 팝업을 엽니다. Stations 창의 제목을 끌어 분리하고 다시 도킹해 보세요.

| 앱 구성 | 사용할 파일 |
|---|---|
| 기존 HWND와 CListCtrl 확장 | [MineUI.h](include/MineUI.h), MineUI.lib, MineUI.dll |
| MFC 네이티브 클래스 확장 | [IndustrialMfc.h](include/IndustrialMfc.h), IndustrialMfc.lib |

[Visual Studio 예제](examples/03_MFC_Native/NativeWorkspace.vcxproj)와 [연동 코드](examples/03_MFC_Native/main.cpp)를 참고하세요. C++ 확장은 Windows x64, Unicode, MSVC v143 Release, 정적 MFC와 /MT 조합용입니다. Visual Studio에서 IndustrialUI.props를 적용하거나 CMake에서 IndustrialUI::Mfc를 링크하세요. 앱도 정적 MFC와 /MT로 빌드합니다. 개발용 헤더에 구현 코드를 포함하지 않습니다.

- 앱의 InitInstance에서 IndustrialMfc::Install을 한 번 호출합니다. MFC 전역 비주얼 관리자를 설정하므로 기존 관리자와 함께 쓸 때는 적용 범위를 확인하세요.
- NewFrame으로 만든 프레임에서 AddRibbon과 AddPane을 호출합니다. 일반 MFC 리본 탭과 패널에 명령을 추가하고 BindContent로 도킹 창에 자식을 연결합니다. 드래그 표시와 갱신 주기는 DragPolicy로 조절합니다.
- NewDialog의 초기화 콜백에서 편집창, 콤보, 체크박스, 슬라이더, 진행률, 스크롤바, 로그 목록을 연결합니다. Tree와 Tabs는 트리와 탭을 생성된 리소스에 연결합니다. VirtualGrid는 LVS_OWNERDATA 보고서 목록에 정렬·셀 선택을 제공합니다. 저장형 목록의 편집과 TSV는 아래 C API를 사용하세요.
- UI 스레드에서 사용합니다. 자식 객체의 수명은 호스트가 관리합니다. 창을 파괴한 뒤 프레임은 DeleteFrame, 대화상자는 delete로 해제합니다. 시스템 제목 표시줄 색상은 Windows의 DWM 지원에 따라 달라집니다.

## MFC Native DataGrid

갤러리에서 **F2**로 MFC 예제를 열고 오른쪽 Value 열을 더블클릭하세요. 표에 포커스가 있으면 **F2**로도 편집합니다. Enter 또는 포커스 이동으로 확정하고 Esc로 취소합니다. **Row mode**는 전체 행을 선택합니다. Shift+클릭 또는 Shift+방향키로 범위를 늘리고 Ctrl+A로 전체 선택, Ctrl+C/V로 복사·붙여넣기합니다. 예제는 모의 데이터이며 검사 위치나 탭을 바꾸면 값이 다시 채워집니다.

기존 CListCtrl에 열과 행을 추가한 다음 UI 스레드에서 다음 코드를 실행하세요. 테마는 선택 사항입니다.

```cpp
#include <MineUI.h>
bool EnableMeasurements(CListCtrl& list) {
    HWND h = list.GetSafeHwnd();
    if (!MineGridAttachV1(h, 0)) return false;
    if (MineGridSetEditableV1(h, 1, 1) && MineGridSelectV1(h, 0, 1, 0, 1))
        return true;
    MineGridDetachV1(h);
    return false;
}
```

- 유니코드 보고서 형식(LVS_REPORT)의 저장형 텍스트 목록 전용입니다. 가상 목록, 콜백 텍스트, 소유자 그리기, LVS_EDITLABELS는 지원하지 않습니다. SDK는 데이터를 복제해 별도 모델로 관리하지 않습니다. 앱은 기존 목록에서 값을 읽습니다.
- 열과 행은 0부터 시작합니다. 모든 열은 처음에 읽기 전용입니다. 열 추가·삭제 후 쓰기 권한을 다시 지정하세요. 행 구조 변경·정렬 시 선택을 초기화합니다. MineGridGetSelectionV1으로 기준점과 활성 셀을 읽고 MineGridSetRowModeV1으로 모드를 바꿉니다. MineGridBeginEditV1과 MineGridEndEditV1으로 편집을 제어합니다.
- MineGridExportV1은 종료 문자를 포함한 UTF-16 길이를 돌려줍니다. MineGridPasteV1은 활성 셀부터, 행 모드에서는 0열부터 직사각형 TSV를 씁니다. 표시 순서와 무관하게 논리 열 번호를 사용합니다. 셀 내 탭·줄바꿈과 따옴표 이스케이프 형식은 지원하지 않습니다. 최대 65,536셀, 1,048,576 UTF-16 단위, 셀당 32,767 단위입니다. 보호 열이나 범위 초과가 있으면 쓰기 전에 거부합니다.
- 부모 변경이나 DLL 해제 전에 MineGridDetachV1을 호출하세요. 창 파괴 시 자동 해제됩니다. 자체 구현·Overlay DataGrid는 포함하지 않습니다.

## 내 MFC 프로젝트에 적용하기

ZIP을 풀고 Visual Studio 속성 관리자에서 x64 구성별로 [IndustrialUI.props](IndustrialUI.props)를 추가하세요. 헤더 경로와 MineUI.lib 링크를 설정하고 빌드한 앱 옆으로 MineUI.dll을 복사합니다. 별도 SDK 설치는 필요 없습니다. CMake에서는 IndustrialUI_DIR을 압축 해제 폴더로 지정하고 `find_package(IndustrialUI CONFIG REQUIRED)`와 `industrial_ui_attach(MyApp)`을 호출하세요. [Visual Studio 예제](examples/02_MFC_Theme/MfcTheme.vcxproj)를 열고 Release x64로 빌드해도 됩니다.

`#include <MineUI.h>`를 추가하고 컨트롤 생성 후 UI 스레드에서 호출하세요. IDC_DIAMETER는 앱의 리소스 ID로 바꿉니다. [MFC 예제](examples/02_MFC_Theme/main.cpp)는 검사 결과에 따라 라벨 색도 바꿉니다.

```cpp
HWND edit = ::GetDlgItem(GetSafeHwnd(), IDC_DIAMETER);
MineThemeV1 colors{};
if (MineApplyControlThemeV1(edit, 0) && MineGetControlPaletteV1(edit, &colors)) {
    colors.surface = 0x202630;
    colors.text = 0xF2F5FA;
    if (!MineSetControlPaletteV1(edit, &colors))
        MineDetachControlThemeV1(edit);
}
```

일반 CWnd 아래에서도 컨트롤별로 적용할 수 있습니다. 대화상자 테마를 바꾸거나 해제해도 개별 설정은 유지됩니다. 부모 변경이나 DLL 해제 전에 각 컨트롤에 MineDetachControlThemeV1을 호출해 상속 상태 또는 원래 상태로 되돌리세요. 팔레트는 복사됩니다. MineSetControlFontV1에 넘긴 HFONT는 nullptr로 초기화하거나 개별 테마를 해제할 때까지 앱에서 유지하세요. WM_DPICHANGED에서 MineGetWindowDpiV1과 MineScaleDipV1으로 배치를 다시 계산하세요. Community는 기본 네이티브 컨트롤 전용이며 Custom과 Overlay UI는 제외됩니다.

## Preview 8로 직접 검사해 보기

![Community Preview 8 검사 갤러리](images/community-preview8.png)

ZIP 전체를 새 폴더에 풀고 `bin/CommunityGallery.exe`를 실행하세요. Visual Studio 없이 **1~9** 또는 방향키로 테마를 선택하세요. **T**를 누르거나 허용 오차를 클릭하면 모의 측정값 12.04 mm가 기준 12.00 mm에서 ±0.05 mm일 때 PASS, ±0.02 mm일 때 FAIL로 바뀝니다.

**C** 또는 **Next palette**로 버튼 6개의 색상만 바꿔 보세요. 왼쪽에서 테마를 다시 선택하면 전체 색상으로 돌아갑니다. **F2**로 연 MFC 예제에서는 검사 결과에 따라 라벨 색상이 바뀝니다.

**F1**은 Win32, **F2**는 MFC 예제를 선택한 테마로 엽니다. 명령줄에서도 `bin\MfcTheme.exe --theme=3` 또는 `bin\preview.exe --theme=3`으로 세 번째 테마를 지정할 수 있습니다. 허용 오차는 각 예제에서 따로 설정합니다.

진행률 표시와 슬라이더는 이중 버퍼로 그립니다. C API 22개와 네이티브 MFC C++ 라이브러리을 제공합니다. Windows x64용 미서명 프리뷰입니다.


> 아래 이미지는 전체 제품의 개발 화면입니다. Community 갤러리에서 F2로 편집 그리드를, F3으로 리본과 도킹 예제를 열 수 있습니다. 자체 구현 도킹·그리드, 차트, Vision 기능은 포함되지 않습니다.

[![Industrial UI 컴포넌트 갤러리 — 기본 컨트롤, 데이터 그리드, MFC 도킹, 이벤트 로그, 실시간 차트, 히트맵](images/gallery.png)](images/gallery.png)

**[개발 로드맵](#roadmap)　·　[MFC 화면 개선](#mfc)　·　[AI 개발 가이드](#ai)　·　[테마 9종 비교](#themes)　·　[Win32 예제](examples/preview.c)　·　[릴리스](https://github.com/4DMINE-Labs/IndustrialSDK/releases)**

**직접 연결하기**　[공개 선언 헤더](include/MineUI.h)를 포함하고 `lib/MineUI.lib`를 링크한 뒤 `bin/MineUI.dll`을 실행 파일 옆에 두세요. [C 콘솔](examples/01_HelloWorld/main.c)과 [MFC 대화상자](examples/02_MFC_Theme/main.cpp) 예제에서 사용법을 확인할 수 있습니다.

<a id="mfc"></a>
## 기본 MFC 컨트롤 사용법

![검사 진행률을 보여 주는 MFC 그룹 상자와 라디오 버튼, 슬라이더, 진행 막대](images/community-cycle.png)

예제 하단 **Inspection cycle**에서 **Remaining**을 선택하면 완료율 65%가 잔여율 35%로 바뀝니다. 슬라이더를 끌거나 포커스를 준 뒤 방향키를 누르면 진행 막대와 숫자가 함께 바뀝니다. **Completed**를 선택하면 다시 완료율을 표시합니다. 테마를 바꿔도 선택한 모드와 슬라이더 위치는 유지됩니다.

| 컨트롤 | 테마 적용 범위 |
|---|---|
| GroupBox · CButton | 그룹 제목과 테두리 |
| RadioButton · CButton | 선택 표시, 레이블, 키보드 포커스 |
| ProgressBar · CProgressCtrl | 실제 범위에 따른 진행률과 일시 정지·오류 상태 색상 |
| Slider · CSliderCtrl | 트랙, 손잡이, 눈금과 포커스 표시 |

창 생성 전에 `InitCommonControlsEx`에 `ICC_PROGRESS_CLASS`와 `ICC_BAR_CLASSES`를 포함하세요. 진행 상태 색상은 공용 컨트롤 v6에서 지원합니다. 무한 진행 막대, 누름 단추형 또는 오른쪽 표시형 라디오 버튼, 선택 구간이나 손잡이 숨김 스타일을 쓰는 슬라이더는 기존 그리기를 유지합니다.

## 트리·목록·탭 사용하기

![MFC 예제의 탭과 검사 스테이션 트리, 측정값 목록](images/community-mfc.png)

오른쪽 트리에서 **Station 02**를 선택하면 아래 목록에 측정값이 표시됩니다. **Measurements**와 **Limits** 탭으로 측정값과 허용 범위를 전환하세요. 목록 행을 선택한 채 테마를 바꿔도 선택 상태가 유지됩니다. 왼쪽 지름 입력은 별도의 모의 검사입니다.

| 컨트롤 | 테마 적용 범위 |
|---|---|
| TreeView · CTreeCtrl | 트리 배경과 글자색 |
| ListCtrl · CListCtrl | 목록 배경, 글자색과 글자 배경색 |
| TabControl · CTabCtrl | 상단 한 줄 텍스트 탭과 선택 강조선 |

[예제 리소스](examples/02_MFC_Theme/dialog.rc)처럼 컨트롤을 배치하고 창을 만들기 전에 공용 컨트롤을 초기화하세요. 보고서 보기에서는 일반 텍스트 열 헤더에도 테마가 적용됩니다. 열 너비 조절은 기존 방식대로 동작합니다. 아이콘이나 정렬 표시가 있는 헤더, 스크롤바, 트리·목록의 선택 강조색은 Windows 기본 표시를 유지합니다. 소유자 그리기 목록과 이미지·다중 행·세로·소유자 그리기 탭은 기존 그리기를 유지합니다. 테마를 해제하면 트리와 목록의 원래 색상이 복원됩니다.

## 대화상자에 테마 적용하기

`MineUI.h`를 포함하고 `CDialog::OnInitDialog()` 호출 후 아래 코드를 실행합니다. [검사 예제](examples/02_MFC_Theme/main.cpp)에서 허용오차를 바꾸고 검사 버튼을 누르면 기존 메시지 처리를 확인할 수 있습니다. 기본 입력값 12.04 mm에서 Run inspection을 누르면 PASS가 표시됩니다. Tight tolerance를 체크한 뒤 다시 누르면 FAIL로 바뀝니다.

```cpp
if (!MineApplyDialogThemeV1(GetSafeHwnd(), 0)) {
    TRACE(_T("Theme unavailable\n"));
}
```

UI 스레드에서 0~8번 테마를 선택하세요. 다른 번호로 다시 호출하면 입력값과 체크 상태를 유지합니다. 기본 Unicode 대화상자의 배경과 바로 아래에 있는 일반 텍스트 버튼, Edit, 드롭다운 목록형 ComboBox(`CBS_DROPDOWNLIST`), CheckBox를 지원합니다. Edit는 글자색과 배경색이 변경됩니다. 제목 표시줄과 기본 테두리 등 일부 요소는 Windows가 그립니다. 소유자 그리기 컨트롤은 직접 처리하세요.

동적으로 컨트롤을 추가했다면 다시 적용합니다. 기본 외관으로 돌릴 때는 `MineDetachDialogThemeV1(GetSafeHwnd())`를 호출합니다. 창이 종료되면 자동 해제됩니다. 컨트롤의 부모를 바꾸거나 DLL을 먼저 언로드할 때는 그 전에 해제하세요. 두 함수 모두 성공하면 1, 실패하면 0을 반환합니다.

## 기존 MFC 프로젝트에서 시작하세요

검사 항목이 늘면서 카메라 영상은 작아지고, 불량 원인을 찾으려면 여러 창을 오가게 됩니다. 이때 프로그램 전체를 다시 만들 필요가 있을까요?

Industrial UI는 익숙한 Visual C++ 프로젝트 안에서 **기존 컨트롤을 확장하거나 필요한 부분에 새 컨트롤을 추가**할 수 있도록 설계했습니다.

| 바꾸고 싶은 화면 | MFC에서 적용하는 방법 |
|:---|:---|
| 작업자가 매일 쓰는 설정 창 | 기존 대화상자 리소스와 컨트롤 ID를 유지하고 버튼, 입력창, 콤보박스에 공통 테마를 연결합니다. |
| 카메라 영상이 좁아진 검사 창 | MFC 도킹 패널에 속성과 결과를 배치합니다. 설정할 때는 패널을 펼치고 검사 중에는 숨겨 영상 공간을 확보합니다. |
| 숫자만 길게 늘어선 측정 결과 | 기존 검사 결과를 데이터 그리드와 차트에 연결해 불합격 항목과 측정값의 변화를 한 화면에서 확인합니다. |

직접 그리는 버튼은 `MineGetButtonV1`으로 색상을 조회할 수 있습니다.

대화상자와 도킹 패널을 확장하는 MFC 클래스는 아래 전체 제품 시연에 사용했습니다. 이 클래스들은 공유 MFC·Unicode·C++20 환경을 기준으로 하며, 구형 Visual Studio에서의 호환성은 아직 검증하지 않았습니다.

## 검사 화면 갤러리

Industrial UI v0.1.68에서 모의 검사 데이터를 표시한 실제 실행 화면입니다. 이미지를 클릭하면 원본 크기로 볼 수 있습니다. **아래 기능은 전체 제품의 시연 범위이며, Community Preview 8에는 기본 MFC 컨트롤, 리본·도킹과 네이티브 그리드 예제가 포함됩니다.**

### 공통 툴팁과 F1 도움말 · 개발 화면

검사 시작 전에 **Stop**에 마우스를 올리면 버튼이 비활성화된 이유가 표시됩니다. **Start**로 모의 검사를 시작하면 같은 툴팁에서 경고가 사라집니다. **F1**로 자세한 설명을 열고 **Esc**로 닫을 수 있습니다. 갤러리의 MFC 입력란과 캔버스 위 Overlay 입력란은 같은 도움말을 사용합니다.

![Stop 버튼을 활성화하는 조건이 표시된 툴팁](images/control-help.png)

현재 내부 개발 기능으로 Community Preview 8에는 포함되지 않습니다.

### 리본 툴팁과 F1 도움말 · 개발 화면

**Start**에 마우스를 올리면 선택한 행의 검사 프로파일과 단축키가 표시됩니다. 모의 검사를 시작하기 전에 **Stop**을 가리키면 사용할 수 없는 이유도 확인할 수 있습니다. **F1**으로 자세한 설명을 열고 **Esc**로 돌아갑니다.

![검사 프로파일과 명령 설명, 단축키를 표시하는 Start 툴팁](images/ribbon-help.png)

Native·Custom·Overlay 리본에서 같은 도움말을 사용합니다. 개발자는 이미지와 직접 그린 콘텐츠를 추가하고 앱의 F1 도움말에 연결할 수 있습니다. Community Preview 8에는 포함되지 않습니다.

### 리본 갤러리에서 스타일 미리 보기 · 개발 화면

Native·Custom·Overlay 리본에서 **F6**을 누르거나 **Theme** 옆 화살표를 선택하세요. 썸네일에 마우스를 올리면 테마, 높이 지도의 컬러맵, 프로파일 선 스타일이 검사 화면에 미리 표시됩니다. 클릭이나 **Enter**로 적용하고 **Esc**로 취소합니다.

![검사 지도와 프로파일 위에서 Mist 테마를 미리 보는 갤러리](images/ribbon-gallery.png)

개발자는 아이콘, 비트맵 또는 직접 그린 썸네일을 등록할 수 있습니다. 내부 갤러리 기능으로 Community Preview 8에는 포함되지 않습니다.

### File 메뉴와 Backstage 화면 · 개발 화면

Native·Custom·Overlay 리본 갤러리에서 **File**을 선택하거나 **Alt+F**를 누르세요. 모의 검사 프로젝트를 저장하고 최근 파일을 다시 열거나 테마와 리본 프로필을 바꿀 수 있습니다. **Esc**를 누르면 검사 화면으로 돌아갑니다.

![프로젝트 작업과 최근 파일, 테마, 설정을 제공하는 Backstage 화면](images/ribbon-backstage.png)

프로젝트 파일에는 검사 설정과 화면 위치를 저장하며 영상과 측정 이력은 제외합니다. 개발자는 앱에 필요한 작업 페이지를 추가할 수 있습니다. 내부 갤러리 기능으로 Community Preview 8에는 포함되지 않습니다.

### 반응형 리본 · 개발 화면

검사 창의 폭을 줄이면 표면 처리 도구가 그룹 버튼으로 접힙니다. 버튼을 눌러 명령을 선택하고, 더 좁은 화면에서는 **•••**로 그룹을 찾을 수 있습니다. 창을 넓히면 원래 배치로 돌아갑니다.

![검사와 카메라 설정 옆에 접힌 그룹이 표시된 Custom 리본](images/ribbon-responsive.png)

Native·Custom·Overlay 리본에 그룹별 축소 우선순위를 지정할 수 있습니다. Native의 패널 크기는 MFC가 결정합니다. Custom과 Overlay는 가용 폭과 화면 배율에 맞춰 그룹 단위로 접힙니다. 내부 갤러리 기능으로 Community Preview 8에는 포함되지 않습니다.

### 리본 KeyTips · 개발 화면

Native·Custom·Overlay 리본에서 **Alt**를 눌렀다 놓으면 탭과 빠른 실행의 접근 키가 표시됩니다. 기본 배치에서 **Alt → I → A → S**를 차례로 누르면 모의 검사가 시작되고 **Alt → 2**를 누르면 정지합니다.

방향키와 **Enter**로 탐색하고 **Esc**로 돌아갑니다. **F2**로 현재 프로필의 접근 키를 바꿀 수 있습니다. 내부 갤러리에서 시연하는 기능으로 Community Preview 8에는 포함되지 않습니다.

![탭 6개와 빠른 실행 명령 4개의 접근 키](images/ribbon-keytips.png)

### 리본 명령 검색 · 개발 화면

Native·Custom·Overlay 리본 갤러리에서 **Ctrl+Shift+P**를 누르고 명령이나 탭·그룹 이름을 입력하세요. 예를 들어 **grid display**를 입력하면 Display 그룹의 Grid를 찾을 수 있습니다. 방향키로 선택하고 **Enter**로 실행하거나 **Esc**로 취소합니다.

현재 배치를 기준으로 검색하며 단축키와 실행 가능 여부를 함께 표시합니다. 내부 갤러리에서 시연하는 기능으로 Community Preview 8 다운로드에는 포함되지 않습니다.

![Inspection 탭의 명령 경로와 단축키를 보여 주는 검색창](images/ribbon-search.png)

### 리본 편집기와 프로필 · 개발 화면

설비 설정용 탭과 검사용 탭을 만들어 보세요. 그룹을 탭으로 끌어 옮기고 명령을 다른 그룹에 놓으면 이동합니다. **Ctrl**을 누른 채 명령을 끌면 복사합니다. **New profile**로 작업별 배치를 따로 관리할 수 있습니다.

내부 갤러리에서 **F9** 또는 **Settings → Customize**로 편집기를 엽니다. 탭·그룹·명령 순서와 빠른 실행 목록, 시작 탭을 바꿀 수 있습니다. **Apply once**는 현재 창에만 적용합니다. **Save and apply**를 선택하면 다음 실행에도 같은 배치로 열립니다.

Native·Custom·Overlay 리본의 배치를 사용자별로 따로 저장합니다. Overlay는 위치와 불투명도도 복원합니다. 검사 설정과 측정값은 저장하지 않습니다. 편집기는 Community Preview 8 다운로드에 포함되지 않습니다.

![탭, 그룹, 명령, 빠른 실행 목록을 조정하는 리본 편집기](images/ribbon-layout.png)

### Overlay 리본 · 개발 화면

모의 높이 지도 위에 리본을 겹쳐 표시합니다. 점무늬 손잡이로 옮겨도 검사 화면의 크기는 유지됩니다. 핀으로 자동 접기를 켜거나 리본 위에서 **Ctrl + 마우스 휠**로 배경 불투명도를 조절합니다. **F8**로 리본을 숨기면 가려진 위치도 클릭해 측정할 수 있습니다.

![모의 높이 지도 위의 반투명 리본과 단면 그래프 및 검사 결과](images/overlay-ribbon.png)

### 자체 구현 리본 · 개발 화면

모의 높이 지도에서 행을 클릭하면 단면 그래프와 검사 결과가 함께 바뀝니다. **Peak**와 **Valley**로 최고점과 최저점에 커서를 옮길 수 있습니다. Multi 아이콘과 다단 입력 컨트롤을 조합했으며, 창이 좁아지면 남은 명령을 더보기 메뉴로 옮깁니다.

세 리본 갤러리 모두 모의 데이터를 사용하는 내부 개발 화면입니다. Community Preview 8 다운로드에는 포함되지 않습니다.

![자체 리본과 모의 높이 지도, 단면 그래프 및 검사 결과](images/custom-ribbon.png)

### MFC 네이티브 리본 · 개발 화면

네이티브 리본도 같은 6개 탭과 Multi 아이콘, 테마 9종을 사용합니다. 카메라를 선택하고 노출 시간과 게인을 조절한 뒤 원본과 이동 평균 단면을 비교할 수 있습니다. 첫 화면에서 **Measurement → Strict**를 선택하면 허용오차가 ±30 µm에서 ±10 µm로 바뀌면서 판정도 PASS에서 FAIL로 바뀝니다. **Standard**로 원래 값을 복원합니다. 그래프를 확대해도 전체 행을 기준으로 판정합니다.

![검사 명령과 모의 표면 프로파일이 있는 MFC 네이티브 리본](images/native-ribbon.png)

| 도킹 레이아웃 | 검사 데이터 그리드 |
|:---|:---|
| [![도킹된 프로젝트 및 속성 패널과 플랜지 검사 결과](images/docking.png)](images/docking.png) | [![측정값 셀 선택, 열 정렬과 판정 목록](images/standard.png)](images/standard.png) |
| 도면에서 빨간색으로 표시한 홀과 하단의 불합격 항목을 함께 확인합니다. | 검사 항목별 측정값을 정렬하고 셀을 선택해 편집합니다. |

| 실시간 신호 분석 | SPC 공정 관리 |
|:---|:---|
| [![센서 두 채널의 파형과 A·B 측정 커서](images/chart-analysis.png)](images/chart-analysis.png) | [![I-MR 관리도와 규격 이탈 지점, 공정능력 지수](images/spc.png)](images/spc.png) |
| 두 커서 사이의 시간차와 센서별 신호 변화를 읽습니다. | 관리도에서 이상 지점을 찾고 Cp·Cpk·Pp·Ppk를 확인합니다. |

| 열 분포와 등고선 | 3D 표면 측정 |
|:---|:---|
| [![온도 구간별 등고선을 겹쳐 표시한 히트맵](images/contour-overlay.png)](images/contour-overlay.png) | [![81×49 높이 데이터의 3D 표면과 밀리미터 색상 범례](images/surface.png)](images/surface.png) |
| 같은 온도의 지점을 선으로 연결해 고온 영역의 경계를 살펴봅니다. | 표면을 회전하고 확대해 높이 차이를 밀리미터 단위로 확인합니다. |

<a id="ai"></a>
## AI와 함께 개발하기

지금은 [공개 Win32 예제](examples/preview.c)를 열고 코딩 에이전트에 이렇게 요청해 보세요.

> 테마가 바뀔 때 버튼 색상이 어떻게 결정되는지 설명해 줘. `MineGetButtonV1`을 호출하는 부분을 찾아 기본·호버·누름·비활성 상태의 플래그를 표로 정리해 줘.

**Community Preview ZIP**에는 코드 작성부터 검증까지 이어지는 자료가 들어 있습니다.

| 작업 | SDK에서 확인할 자료 |
|:---|:---|
| 사용 가능한 기능 찾기 | `ai/sdk-index.json`에서 함수 원형, 인자 범위, 반환값과 실패 원인 후보를 조회합니다. |
| 프로젝트에 연결하기 | `AGENTS.md`의 빌드 절차와 `include/MineUI.h`의 실제 선언을 대조합니다. |
| 생성한 코드 검증하기 | `ai/inspect.cpp`와 `examples/preview.c`를 창 없이 실행해 결과를 비교합니다. |

Windows x64에서 검증한 C++14 예제는 첫 테마의 강조색을 읽고, 범위를 벗어난 테마 번호가 거부되는지 확인합니다.

```text
9 themes; accent=95A8FF; invalid index rejected
```

<a id="themes"></a>
## Community Preview 8 · 테마 9종

기존 C, C++ 및 MFC 프로젝트에서 테마 색상과 버튼 상태별 색상을 조회할 수 있습니다. 아래 비교표는 각 테마의 실제 강조색, 성공·경고·오류 색상과 기본 버튼 색상을 보여 줍니다.

![Dark, Midnight Blue, Graphite, Slate, Mist, Sage, Linen, Light, High Contrast 테마 비교표](images/themes.svg)

### 예제 실행

**예제 다시 빌드하기**　Windows SDK가 설치된 Visual Studio x64 Native Tools 명령 프롬프트에서 압축을 푼 폴더 또는 저장소 루트로 이동하세요. `examples\build.cmd`로 C 콘솔과 Win32 예제를 빌드합니다. MFC 구성 요소가 설치되어 있다면 `examples\build.cmd --mfc`로 MFC 예제까지 빌드할 수 있습니다. 검증 환경은 MSVC v143 x64 Release입니다.

<a id="roadmap"></a>
## 개발 로드맵

**현재 다운로드 · Community Preview 8** (`0.1.68-preview.8`, Windows x64). Preview는 내려받을 수 있는 배포판 번호이고 Phase는 개발 단계입니다. 내부 개발 항목은 현재 배포판에 포함되지 않습니다.

[Preview 9 모듈별 계획](#preview-9--배포-준비-중)을 확인하세요.

### Community 배포 이력

| 배포판 | 패키지 버전 | 추가된 기능 |
|---|---|---|
| Preview 1 | `0.1.68-preview.1` | 테마 9종, 버튼 상태별 색상, API 색인과 실행 예제 |
| Preview 2 | `0.1.68-preview.2` | 기존 MFC 대화상자에 테마 적용·해제 |
| Preview 3 | `0.1.68-preview.3` | TreeView, ListCtrl, TabControl |
| Preview 4 | `0.1.68-preview.4` | GroupBox, RadioButton, ProgressBar, Slider 추가로 기본 MFC 컨트롤 총 12종 지원 |
| Preview 5 | `0.1.68-preview.5` | 검사 갤러리, 예제 간 테마 전달, 진행률 표시·슬라이더 이중 버퍼링 |
| Preview 6 | `0.1.68-preview.6` | 개별 컨트롤 테마·팔레트·글꼴·DPI, Visual Studio와 CMake 연동 |
| Preview 7 | `0.1.68-preview.7` | 네이티브 리본·도킹·MFC 컨트롤 확장, CListCtrl 편집과 TSV |
| **Preview 8** | `0.1.68-preview.8` | CWinAppEx 초기화 및 종료 오류 수정 |

Preview 5에서는 버튼 상태 조합 576개와 C11·C++14 예제를 검증하고 DLL이 제공하는 함수 5개를 API 색인과 대조했습니다.

### 개발 단계

| 단계 | 개발 내용 |
|---|---|
| Phase 0.3 | 공개 C 헤더에서 AI용 API 색인 자동 생성 |
| Phase 0.3.1 | Preview 1에 SDK, 갤러리와 C·Win32·MFC 실행 예제 패키징 |
| Phase 0.3.2 | Community 배포판과 전체 제품의 내부 빌드 분리 |
| Phase 0.3.3 | Preview 2에 MFC 대화상자 테마 적용·해제 추가로 C API 총 5개 제공 |
| Phase 0.3.4 | Preview 3에서 트리·목록·탭 테마 지원 확대 |
| Phase 0.3.5 | Preview 4에서 C API 5개를 유지하며 기본 MFC 컨트롤 12종 지원 |

### 내부 개발 · Preview 8 미포함

| 상태 | 단계 | 개발 내용 |
|---|---|---|
| **내부 개발** | Phase 0.3.6 · 리본 공통 모델 | 탭·그룹·분할 버튼과 빠른 실행 도구 모음이 명령을 공유합니다. 단축키, 토글 상태와 작업별 탭을 관리합니다. |
| **내부 개발** | Phase 0.3.7 · MFC 네이티브 리본 | 탭, 명령 그룹, 테마 분할 버튼과 작업별 커서 도구를 MFC에 연결했습니다. |
| **내부 개발** | Phase 0.3.8 · 자체 구현 리본 | 색상과 크기 설정, 키보드 이동, 더보기 메뉴를 지원합니다. |
| **내부 개발** | Phase 0.3.9 · 리본 복합 입력과 배치 | 두 리본에 같은 값 검증과 명령 상태 관리 규칙을 적용했습니다. 자체 리본은 열마다 1~3단으로 배치합니다. |
| **내부 개발** | Phase 0.3.10 · 표면 검사 리본 갤러리 | 네이티브·자체 리본에서 모의 높이 지도와 단면 그래프, 허용오차 판정을 연동했습니다. |
| **내부 개발** | Phase 0.3.11 · Overlay 리본 | 캔버스 위에서 리본을 이동하고 배경 불투명도와 자동 접기를 조절합니다. |
| **내부 개발** | Phase 0.3.12 · 리본 사용자 정의 | 리본별 배치 편집, 사용자별 저장, 자동 복원과 기본 배치 초기화를 지원합니다. |
| **내부 개발** | Phase 0.3.13 · 리본 편집기 | 탭·그룹 생성, 이름 변경과 삭제, 드래그 정렬, 사용자별 프로필 전환을 지원합니다. |
| **내부 개발** | Phase 0.3.14 · 리본 명령 검색 | 명령·탭·그룹 이름으로 검색하고 키보드로 실행할 수 있습니다. |
| **내부 개발** | Phase 0.3.15 · 리본 KeyTips | Alt로 리본을 탐색하고 입력값과 프로필별 접근 키를 변경합니다. |
| **내부 개발** | Phase 0.3.16 · 반응형 리본 | 창 폭에 따라 버튼을 압축하고 우선순위별로 그룹을 접어 팝업으로 제공합니다. |
| **내부 개발** | Phase 0.3.17 · Ribbon Backstage | File 메뉴에서 모의 검사 프로젝트, 최근 파일, 테마, 프로필을 관리하고 사용자 정의 작업 페이지를 등록할 수 있습니다. |
| **내부 개발** | Phase 0.3.18 · Ribbon Gallery | 테마·컬러맵·선 스타일 실시간 미리보기, 키보드 선택과 사용자 정의 썸네일을 지원합니다. |
| **내부 개발** | Phase 0.3.19 · 리본 도움말 | 이미지와 단축키를 포함한 툴팁, 비활성 사유와 명령별 F1 도움말을 지원합니다. |
| **내부 개발** | Phase 0.3.20 · 공통 도움말 | MFC와 Overlay에서 툴팁과 F1 도움말을 공유하고 트리 노드와 그리드 셀을 구분합니다. |

### 향후 공개 검토 항목

- 명령줄 도구와 프로젝트 생성, 빌드 검사
- AI 개발 지침과 MCP 연동
- 모듈 선택, 의존성 확인과 Visual Studio 버전별 호환성 검증
- 기존 MFC 프로젝트에 도킹과 데이터 그리드를 단계적으로 적용하는 가이드

제공 범위와 무료·상용 조건은 릴리스별로 확정합니다. 우선 지원이 필요한 컨트롤이나 Visual Studio 버전이 있다면 [Issues](https://github.com/4DMINE-Labs/IndustrialSDK/issues)에 알려 주세요. 고객 프로젝트나 인증 키는 올리지 마세요.

## 사용 조건과 문의

- [MIT 라이선스](examples/LICENSE)는 `examples/`의 소스와 빌드 스크립트에 적용됩니다.
- SDK는 개인 비상업적 사용과 기업의 도입 전 내부 기술 평가에만 무료입니다. 상업적 개발, 사내 운영과 장비 납품은 별도 계약이 필요합니다. [이용 조건](LICENSE.txt)에서 세부 조건을 확인하세요.
- [도입 문의](https://github.com/4DMINE-Labs/IndustrialSDK/issues)에는 공개 가능한 내용만 남겨 주세요. 고객 정보나 소스 코드, 인증 키는 올리지 마세요.

개발사 [4DMINE](https://github.com/4DMINE-Labs) · © 2026 4DMINE. All rights reserved.
