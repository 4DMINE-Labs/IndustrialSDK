# Industrial SDK · C++용 Modern MFC와 머신 비전

[English](README.md) · **한국어** · Community Preview 9 · Windows x64

갤러리에서 3D 부품을 열고 영상의 라인 프로파일을 측정한 뒤 CPU와 GPU 추론 결과를 비교해 보세요. 기존 MFC, Win32, C++ 프로젝트에서 C API를 호출할 수 있습니다.

**[Preview 9 ZIP 다운로드](downloads/IndustrialSDK-0.1.68-preview.9-win-x64.zip)** · [SHA-256](downloads/IndustrialSDK-0.1.68-preview.9-win-x64.zip.sha256) · [GitHub 릴리스](https://github.com/4DMINE-Labs/IndustrialSDK/releases/tag/v0.1.68-preview.9) · [시작 가이드](preview9/README.ko.md) · [사용 조건](preview9/LICENSE.txt)

![Preview 9 갤러리의 가상 부품 불량 검사 화면](images/industrial-sdk-preview9.png)

## 갤러리 체험

새 폴더에 ZIP 전체를 풀고 **bin/IndustrialGallery.exe**를 실행하세요. MFC를 포함한 Visual C++ x64 런타임이 필요합니다. GPU 예제는 Direct3D와 Windows ML을 사용하며 CUDA 설치는 필요 없습니다.

| 키 | 체험할 기능 | 예제 |
|---|---|---|
| 1–5 | 측정값 편집, 차트와 리본 명령 | [UI](preview9/example/controls.cpp) |
| 6 | 에지 및 연결 영역 검사 | [Vision](preview9/example/imaging.c) |
| 7 / 8 | 테마 파일 탐색기로 영상·모델 열기, 라인 프로파일 측정과 3D 회전 | [파일 선택](preview9/example/files_client.c) |
| 9 / 0 | 시퀀스 실행과 텐서 확인 | [Core·Compute](preview9/example/processing.c) |
| G / I | 행렬 연산 비교와 GPU 추론 | [GPU](preview9/example/gpu.c) |
| D / O | 검출 상자와 마스크 표시, ONNX 추론 | [AI](preview9/example/onnx_client.c) |

ONNX 예제 4개는 입출력 검사용 합성 모델입니다. 정확도 평가에는 현장 영상으로 검증한 모델이 필요합니다. 신뢰할 수 있는 파일만 열어 주세요.

## 프로젝트 빌드

MSVC v143, CMake, Ninja를 준비하고 Visual Studio x64 개발자 프롬프트에서 압축 해제 위치 또는 [preview9](preview9/README.ko.md) 폴더로 이동하세요.

~~~bat
cmake -S example -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
build\inspection.exe
build\files_client.exe --save
~~~

저장 예제는 경로만 반환합니다. 기존 프로젝트에는 [IndustrialBinary.props](preview9/IndustrialBinary.props) 또는 [CMake](preview9/example/CMakeLists.txt)를 적용하고 DLL을 실행 파일 옆에 두세요. AI 코딩 도구에는 같은 버전의 [manifest.json](preview9/manifest.json), 헤더, 예제를 함께 제공하세요.

## 버전과 호환성

| 버전 | 지원 범위 |
|---|---|
| [Preview 1–7](https://github.com/4DMINE-Labs/IndustrialSDK/releases) | 테마와 네이티브 컨트롤, MFC 작업창 |
| [Preview 8](https://github.com/4DMINE-Labs/IndustrialSDK/blob/v0.1.68-preview.8/README.ko.md) | MFC DataGrid, 리본, 도킹, CWinAppEx 호환 |
| **Preview 9** | 6개 모듈의 대표 API, DLL 함수 154개, 예제 10개와 테마 파일 탐색기 |

저장소 최상위에는 기존 Preview 8 MFC 키트를 유지합니다. Preview 9는 **preview9/** 폴더에 있습니다. 두 버전의 헤더와 라이브러리는 섞지 마세요. 앞으로 실사용 예제와 호환성 검증 범위를 확대할 예정입니다.

개인 비상업 목적과 도입 전 기술 평가는 [SDK 사용 조건](preview9/LICENSE.txt)에 따라 무료입니다. 상용 개발, 장비 배포와 재배포에는 별도 서면 허가가 필요합니다. [MIT 라이선스](preview9/example/LICENSE)는 예제 소스와 빌드 파일에만 적용됩니다. [호환성 문의](https://github.com/4DMINE-Labs/IndustrialSDK/issues) 시 비공개 자료는 제외해 주세요.

© 2026 4DMINE. All rights reserved.
