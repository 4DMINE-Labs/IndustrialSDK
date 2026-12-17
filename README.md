# Industrial UI

**Industrial UI**는 Industrial SDK의 Windows 검사 장비용 UI 라이브러리입니다. C++ · MFC · Win32 환경에서 사용할 수 있습니다.

검사 화면을 도킹 패널로 구성하고, 규격을 벗어난 측정값을 찾고, 높이 데이터를 입체적으로 살펴봅니다.

[![Industrial UI 컴포넌트 갤러리 — 기본 컨트롤, 데이터 그리드, MFC 도킹, 이벤트 로그, 실시간 차트, 히트맵](images/gallery.png)](images/gallery.png)

**[테마 9종 비교](#themes)　·　[Win32 예제](examples/preview.c)　·　[릴리스](https://github.com/4DMINE-Labs/IndustrialSDK/releases)**

## 검사 화면 갤러리

Industrial UI v0.1.68에서 모의 검사 데이터를 표시한 실제 실행 화면입니다. 이미지를 클릭하면 원본 크기로 볼 수 있습니다. **아래 기능은 전체 제품의 시연 범위이며, Community Preview 1은 테마와 버튼 색상 API를 제공합니다.**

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

<a id="themes"></a>
## Community Preview 1 · 테마 9종

기존 C, C++ 및 MFC 프로젝트에서 테마 색상과 버튼 상태별 색상을 조회할 수 있습니다. 아래 비교표는 각 테마의 실제 강조색, 성공·경고·오류 색상과 기본 버튼 색상을 보여 줍니다.

![Dark, Midnight Blue, Graphite, Slate, Mist, Sage, Linen, Light, High Contrast 테마 비교표](images/themes.svg)

### 예제 실행

[Win32 예제 코드](examples/preview.c)는 지금 확인할 수 있습니다. **실행에 필요한 SDK ZIP은 아직 공개 전입니다.** 배포가 시작되면 [Releases](https://github.com/4DMINE-Labs/IndustrialSDK/releases)에서 ZIP을 내려받아 압축을 풀고 Windows x64에서 `bin/preview.exe`를 실행하세요. 좌우 방향키로 테마를 바꿀 수 있습니다.

### 사용 조건과 문의

- [MIT 라이선스](examples/LICENSE)는 `examples/`의 소스와 빌드 스크립트에 적용됩니다.
- SDK는 개인의 비상업적 사용과 기업 내부 평가에 무료입니다. 상업적 개발, 사내 운영과 장비 납품은 별도 계약이 필요합니다. 배포본의 `LICENSE.txt`에서 세부 조건을 확인하세요.
- [도입 문의](https://github.com/4DMINE-Labs/IndustrialSDK/issues)에는 공개 가능한 내용만 남겨 주세요. 고객 정보나 소스 코드, 인증 키는 올리지 마세요.

개발사 [4DMINE](https://github.com/4DMINE-Labs) · © 2026 4DMINE. All rights reserved.
