# Industrial SDK Community Preview 9 · Windows x64

Community Preview. See LICENSE.txt and THIRD_PARTY_NOTICES.txt. Keep this SDK separate from the Preview 8 MFC package.

Redistribution is not authorized. Keep the DLLs together, install the x64 Visual C++ runtime
including MFC and run bin/IndustrialGallery.exe. No camera, model weights or CUDA installation
is required. Samples are synthetic. Local files opened in the viewer stay on this machine.

## Explore the gallery

1–5 cover the inspection dashboard, recipe editor, trends, defect map and command ribbon.
6 shows scratch segmentation and Sobel edges. 7 opens images as Mono8. Use the wheel to zoom,
drag to pan, Shift-drag to add a rectangle or Ctrl-Shift-drag for a circle. Choose Line profile
and drag to measure a line in pixels. 8 opens STL (millimetres), embedded glTF or GLB.
Left-drag to orbit, right-drag to pan, wheel to zoom, click to pick. F fits, W toggles
wireframe. Section clips the scene. Point cloud switches to synthetic samples. Mesh restores
the sample part. D3D11 hardware is preferred with WARP fallback at creation.

## Build from an x64 Visual Studio developer prompt

    cmake -S example -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
    cmake --build build
    build\imaging.exe
    build\processing.exe
    build\gpu.exe
    build\inference.exe
    build\spatial.exe
    build\onnx_client.exe
    build\IndustrialGallery.exe --test
    build\IndustrialGallery.exe

Use IndustrialBinary.props for MSBuild or Industrial::Binary and industrial_binary_deploy with CMake.
Optional Industrial::NativeMfc uses static MFC and /MT in v143 x64 Release. The binary feature baseline is 25,
while runtime ABI 17, controls ABI 18 and viewer ABI 1 remain compatible. Never mix files across ZIPs.

## Imaging

Include IndustrialImaging.h. A return value of IV2D_OK (zero) means success.
Vision functions use Mono8 or convert RGB24, BGR24 and BGRA32 to luminance, up to 32 million pixels.
Use positive stride or zero for packed data. low/high thresholds are inclusive. Blob analysis uses
eight neighbours. Query output sizes with NULL and zero. IV_LoadGray decodes on each call.
Use IV2D_Attach on a Static HWND, submit frames from a producer and wait for IV2D_GetStats.lastId
to match before inspecting displayed data. Frame IDs must be unique for this check. Stop producers
before IV2D_Detach. Submit supports Mono16LE too. Never reuse a detached handle.

Create and destroy IV3 handles on one thread. Inputs are copied. Positions are metres, angles are
controlled by pixel deltas, colors are 0xRRGGBB, and the rendered output is BGRA8. Three consecutive
vertices form a triangle. Pick ID zero means no hit. Mesh IDs are scene IDs and cloud IDs are one-based.
Rendering reads pixels back from D3D11. Limit inputs to 2 million triangles or 5 million points.
Only open trusted local files. Clipping caps require closed triangle meshes.

## Other modules

IndustrialAdvanced.h provides editable grids, ribbon commands and bounded inspection history.
IndustrialControls.h exposes child controls and Direct2D overlays. IndustrialPlots.h draws
to HDC. IndustrialRuntime.h provides CPU inspection and inference with caller-supplied weights.
The included C and C++ examples use only consumer headers and binaries.

## Processing with IndustrialProcessing.h

9 steps through a simulated sequence with a 60 second deadline per step.
0 displays one channel at a time. The scale selection also applies to the classifier.
A runs a fixed linear example or an optional trusted two-class native MobileNet v2
state dictionary on synthetic 32 by 32 images. No trained weights are distributed.
The score is a softmax probability, not a calibrated inspection decision.

All calls return IR_OK on success. Treat handles as opaque and close them once.
Stop users of a handle before closing it. Use one owner for each sequence.
Use IX_Command to start, stop, pause after a step, resume, trip or reset.
Poll IX_Tick regularly with IX_WAIT while running. Deadlines are checked on ticks,
with no background watchdog. Inspect state after every tick including successful calls.
Steps are zero based. Reset terminal states before starting again. Not a safety controller.

IX_Prepare accepts packed RGB or BGR (up to 16 million pixels). Values are divided
by 255 before subtracting the mean and dividing by standard deviation.
IX_MatMul uses row-major Float32 matrices with each dimension in 1..4096.
IX_OpenModel accepts 2..65536 classes and a square side of 32..512.
IX_Reload keeps the current model on failure. IX_Predict requires exactly
batch × 3 × side × side finite floats, at most 6 million and up to 32 samples.
Reserve batch × classes output elements. Run IX_TopK separately for each row.
Ties prefer smaller zero-based labels. Run large workloads outside the UI thread.

## Direct3D 11 compute

Press G for GPU compute. Compare Float32 matrix multiplication followed by ReLU.
Each time is the median of three calls after one warm-up. Timing includes result
readback. Keep inputs excludes both uploads from the measured interval. The CPU
path uses IX_MatMul including its input copies. This is an end-to-end example,
not a kernel-only benchmark. Small jobs can take longer on a GPU.

Include IndustrialGpu.h and link IndustrialRuntime. IGP_Create selects a hardware
adapter with feature level 11.0, preferring more dedicated video memory.
IGP_UNAVAILABLE allows an explicit IGP_WARP retry. The gallery labels this CPU
software path WARP. No CUDA runtime or shader compiler is required by the client.
The existing IX_Predict classifier remains CPU based.

Create buffers with IGP_Allocate, then IGP_Write the full input. Buffer sizes
and transfer counters use bytes. Budget up to 128 MiB per buffer and 512 MiB of
logical buffers per device, with up to 1024 buffers. Leave room for staging.
Use exact sizes and a distinct output for each operation. IGP_Prepare accepts
packed RGB or BGR with dimensions 1..65535, subject to the size limits above.
IGP_MatMul dimensions are 1..4096. Use finite inputs and check results for
overflow. Threshold is inclusive. Submit dependent operations in order on the
same device. Dispatch is queued. IGP_Read blocks until the result is available.
Serialize each chain and finish calls before freeing buffers or closing the device.
Close and recreate the device after removal or execution failure.
Run gpu.exe --require-hardware for a check that fails if only WARP is available.

## GPU inference

Press I to run MobileNet v2 on a pair of synthetic RGB frames. The initial model
is a channel response check with synthetic weights. Open weights accepts trusted
two-class native dictionaries for 32 × 32 RGB. The displayed time includes host
transfers and excludes model loading, CPU comparison and the final softmax.
There are no trained weights in this package. Scores do not measure accuracy.

Include IndustrialGpuAI.h. Create an IGP device, then use IGA_Open with a native
MobileNet v2 state dictionary or IGA_Demo. Use IGA_Query for the model dimensions.
IGA_Predict uses host Float32 NCHW RGB data with the exact normalization used
for training. Provide batch × classes floats for output. Use IX_TopK per row.
For repeated inference use IGP_Allocate and IGP_Prepare or IGP_Write followed
by IGA_Run on exact-sized buffers. Only IGP_Read waits for the final output.
Use finite values and check outputs. Serialize model changes and all dependent
calls. IGA_Reload retains the prior model on load failure. Close the session
before the device. IGP_Close also releases any remaining sessions.

Supported ranges are 2..4096 classes, square sides 32..512, batches 1..32,
and up to eight sessions per device. The largest intermediate tensor may have
at most 16777216 floats. Reduce the batch on IR_BUFFER after checking sizes.
Scratch space grows on demand. IGA_Info accounts for weights and three scratch
buffers separately from IGP_Info user buffers. Images counts submitted samples.
WARP is software only. Use IGP_HARDWARE to require a physical device.

## GPU detection and semantic segmentation

Press D for Defect inspection. Toggle Boxes and Masks separately or generate a new
tray. The red and blue regions and color-sensitive weights are synthetic. The
percentages are sigmoid outputs for the chosen candidates, not measured accuracy.

Include IndustrialSpatial.h and use an IGP device. IGS_Layout validates a spec.
Each dimension is 1..4096, with at most 4194304 pixels, F = 1..16 features and
C = 1..8 foreground classes. IGS_Demo uses two features and two classes.
IGS_Open copies weights supplied as finite Float32 values. IGS_Reload keeps the
same spec and preserves the previous weights on failure. This compact network
has its own weight layout. It does not load general YOLO, U-Net or ONNX files.

1. Supply F rows of 28 values. Each row has 27 coefficients in RGB, y, x order
   for a zero-padded 3 by 3 cross-correlation, then bias. Apply ReLU.
2. Supply 2C+5 rows of F coefficients and one bias each for pointwise outputs.
   The first C+1 rows produce semantic logits including background at index zero.
   The next four predict left, top, right, bottom distances from the pixel center
   in input pixels, clamped to nonnegative values. The last C produce independent
   detection logits with sigmoid activation. See the custom C example.

IGS_Predict takes one RGB Float32 CHW frame. Use normalized values matching the
model. Allocate width × height UInt32 labels and up to min(tiles,1024) boxes.
The background label is zero. Box and foreground mask IDs start at one.
IGS_Run accepts 1..32 frames as contiguous NCHW device buffers subject to IGP
byte limits. Allocate distinct outputs of batch × headCount × 4 bytes and
batch × width × height × 4 bytes. One dispatch writes both outputs. IGP_Read
waits for completion. Serialize each chain. Close sessions before the device.

Each 16 by 16 tile emits one highest-scoring candidate. Ties prefer the earliest
pixel in row-major order. Nearby centers in one tile can be missed. Candidate
rows contain center x, center y, width, height and C scores. Call IGS_Decode
on each frame for CPU confidence filtering, clipping and class-aware NMS.
IoU above the supplied limit is suppressed. Results are capped at 1024.
Right and bottom are exclusive pixel edges. The mask is independent of NMS.

## ONNX with Windows ML

Press O to open the ONNX models page. Model selects one of four small generated
graphs, or opens a trusted ONNX file with the selected output layout. Open image
replaces the synthetic tray. Use CPU and Use GPU create new sessions. A failed
open keeps the previous session. The model name and adapter identify the active
session. The gallery runs synchronously and large models may block its UI.
Keep the four demo files next to the gallery executable. They illustrate output
contracts and contain no trained product weights. The detection demos use a
fixed grid and synthetic color scores. The mask demos have a small encoder,
skip connection and upsampling decoder.

Include IndustrialOnnx.h. Use IOX_Open, IOX_Query and IOX_Close on the same
thread. Close all handles before unloading the DLL. IOX_Reload uses the original
configuration. Query sizes again on success. IOX_LastError reports an HRESULT
when Windows ML supplied one. Load only trusted files. Model operators and
opset support depend on the installed Windows ML runtime. IOX_GPU requests a
high performance DirectX session and checks the hardware adapter. Individual
operators can still run on the CPU. IOX_CPU explicitly requests CPU execution.

One Float32 RGB NCHW input with batch 1 and one Float32 output of rank 1 to 4
are supported. Supply width and height for symbolic spatial dimensions. Zero
uses fixed model values. Inputs are limited to 4096 per axis and 4194304 pixels.
Opening runs a zero-input probe. Output shape must remain stable, at most
33554432 floats. IOX_RAW and IOX_Run let callers normalize and decode their own
tensor data. IOX_LoadRGB decodes the first frame as packed RGB8 via WIC.
Image helpers accept up to 16777216 source pixels and divide RGB by 255.

* IOX_YOLO8 expects [1,4+C,N]. IOX_YOLO5 expects [1,N,5+C] with objectness.
  Use decoded center x, center y, width and height in input pixels, followed by
  probabilities. At most 1024 classes and 100000 candidates. IOX_Detect uses
  nearest-neighbor letterboxing with padding 114, CPU class-aware NMS, and
  returns up to 1024 one-based labels in source pixels. Right and bottom are
  exclusive. On IR_BUFFER for boxes retry with the returned count.
* IOX_UNET expects [1,C,H,W] logits. IOX_Segment uses nearest-neighbor stretch
  and resamples the labels back to the source. A single channel uses zero as
  the threshold. IOX_BINARY_PROBABILITY expects one probability channel with
  threshold 0.5. Multiclass labels are zero-based, with zero treated as background
  by the gallery. Caller buffers hold one UInt32 per source pixel.

These helpers do not cover native training checkpoints, multiple output heads,
post-NMS exports, quantized I/O or instance masks. For custom preprocessing,
use IOX_Run. Windows ML sessions use host buffers and are separate from IGP.

## File picker

Open an image or mesh on pages 7 and 8. Run files_client.exe with --save to select an output path.
IF_Show opens a single-selection modal dialog on the calling UI thread. Zero-initialize IF_Options
and set size. Pass a separate UTF-16 output buffer. A save selection does not write the file.
Use IF_LIGHT for light mode. IF_MANAGE opts into file operations and drag and drop.
IF_NO_WATCH, IF_NO_DROP and IF_NO_EXPLORER turn off automatic refresh, drag and drop, and
Explorer integration respectively. Supply a root folder to limit navigation.
