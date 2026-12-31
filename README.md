# Industrial SDK · Modern MFC and machine vision for C++

**English** · [한국어](README.ko.md) · Community Preview 9 · Windows x64

Open a part in 3D, measure a line on an image, then compare CPU and GPU inference in one desktop gallery. Use C APIs from C++, Win32 or an existing MFC application.

**[Download Preview 9 ZIP](downloads/IndustrialSDK-0.1.68-preview.9-win-x64.zip)** · [SHA-256](downloads/IndustrialSDK-0.1.68-preview.9-win-x64.zip.sha256) · [GitHub Release](https://github.com/4DMINE-Labs/IndustrialSDK/releases/tag/v0.1.68-preview.9) · [API guide](preview9/README.md) · [Terms](preview9/LICENSE.txt)

![Defect inspection with synthetic parts in the Preview 9 gallery](images/industrial-sdk-preview9.png)

## Try it in the gallery

Extract the entire ZIP to a new folder and run **bin/IndustrialGallery.exe**. Install the x64 Visual C++ runtime with MFC. GPU examples use Direct3D and Windows ML. No CUDA installation is required.

| Key | Try this | Code |
|---|---|---|
| 1–5 | Edit a measurement, plot results and explore ribbon commands | [UI controls](preview9/example/controls.cpp) |
| 6 | Inspect edges and connected regions | [Vision](preview9/example/imaging.c) |
| 7 / 8 | Open an image or mesh in the themed file picker, measure a line or orbit a 3D part | [File picker](preview9/example/files_client.c) |
| 9 / 0 | Step through a sequence and inspect a tensor | [Core and Compute](preview9/example/processing.c) |
| G / I | Compare matrix operations and run GPU inference | [GPU](preview9/example/gpu.c) |
| D / O | Toggle detections and masks or run ONNX inference | [AI](preview9/example/onnx_client.c) |

The four included ONNX models are synthetic interface tests. Use a model validated on your own images for accuracy studies. Open only trusted files.

## Build a desktop app

Use an x64 Visual Studio developer prompt with MSVC v143, CMake and Ninja. From the extracted ZIP root or the [preview9](preview9/README.md) directory, run

~~~bat
cmake -S example -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
build\inspection.exe
build\files_client.exe --save
~~~

The save example returns a path without writing a file. For your own project, import [IndustrialBinary.props](preview9/IndustrialBinary.props) or use [CMake](preview9/example/CMakeLists.txt). Keep DLLs beside your executable. For AI-assisted coding, point your assistant at [manifest.json](preview9/manifest.json), the headers and the examples in that same version.

## Versions and compatibility

| Version | Scope |
|---|---|
| [Previews 1–7](https://github.com/4DMINE-Labs/IndustrialSDK/releases) | Themes, native controls and MFC workspace |
| [Preview 8](https://github.com/4DMINE-Labs/IndustrialSDK/blob/v0.1.68-preview.8/README.md) | Native MFC DataGrid, ribbon and docking, including CWinAppEx support |
| **Preview 9** | Six module families, 154 DLL exports, 10 client examples and the themed file picker |

The repository root retains the Preview 8 MFC kit. Preview 9 lives under **preview9/**. Keep both sets of headers and libraries separate. The new package exposes selected APIs from each family. More examples and compatibility testing are planned.

Personal non-commercial use and pre-adoption technical evaluation are free under the [SDK terms](preview9/LICENSE.txt). Commercial development, equipment deployment and redistribution require separate written permission. The [MIT license](preview9/example/LICENSE) covers example source and build files only. [Report a compatibility issue](https://github.com/4DMINE-Labs/IndustrialSDK/issues) without attaching private data.

© 2026 4DMINE. All rights reserved.
