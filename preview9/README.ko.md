# Industrial SDK Community Preview 9

Windows x64 공개 프리뷰입니다. Preview 8과 다른 폴더에 압축을 풀고 두 패키지의 헤더와 LIB, DLL을 섞지 마세요. 사용 범위는 LICENSE.txt를 확인하세요.

1. Visual C++ x64 런타임과 MFC가 설치된 PC에서 bin/IndustrialGallery.exe를 실행하세요.
2. 숫자 6은 영상 검사, 7은 2D 영상과 ROI, 8은 3D 형상, 9는 시퀀스, 0은 텐서 처리 예제입니다.
3. Visual Studio x64 개발자 프롬프트에서 아래 명령을 실행하세요. CMake와 Ninja가 필요합니다.

~~~bat
cmake -S example -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
build\inspection.exe
build\IndustrialGallery.exe --test
~~~

manifest.json에 모듈별 대표 함수와 DLL별 공개 함수, 파일 해시가 있습니다. GPU 및 Windows ML 지원 환경에서는 build\onnx_client.exe를 build 폴더에서 실행하세요. 포함된 ONNX 파일은 입출력 검사용 합성 모델입니다. 실제 검사 정확도 평가에는 별도 학습 모델과 검증 영상이 필요합니다. 지원 형식과 제약은 README.md를 참고하세요.

7번 영상과 8번 모델 열기에서 파일 탐색기를 사용합니다. files_client.exe --save는 저장 경로만 선택합니다. IF_MANAGE로 파일 관리와 드래그 기능을 켭니다. API 옵션은 IndustrialFiles.h를 참고하세요.
