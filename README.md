# Industrial SDK · Modern MFC and machine vision for C++

**English** · [한국어](README.ko.md) · Community Preview 8 · 0.1.68-preview.8 · Windows x64

Build an inspection screen on Windows with the MFC project you already have. **Community Preview 8** adds dark themes, editable lists, ribbon commands and docking panes while keeping your dialog resources and machine-control code.

**[Download Community Preview 8 for Windows x64](https://raw.githubusercontent.com/4DMINE-Labs/IndustrialSDK/v0.1.68-preview.8/downloads/4DMINE-IndustrialUI-0.1.68-preview.8-win-x64.zip)** · [SHA-256](downloads/4DMINE-IndustrialUI-0.1.68-preview.8-win-x64.zip.sha256)

[Release notes](https://github.com/4DMINE-Labs/IndustrialSDK/releases/tag/v0.1.68-preview.8) · [Visual Studio setup](#use-in-your-own-x64-mfc-application) · [AI development guide](#ai-assisted-development) · [Roadmap](#roadmap) · [Terms](LICENSE.txt)

**Try it without installing anything.** Extract the full ZIP and run `bin/CommunityGallery.exe`. Personal non-commercial use and internal pre-adoption technical evaluation are free. Commercial development and equipment deployment require separate written permission.

| Try this | In the gallery | Sample code |
|---|---|---|
| Compare themes and inspection results | Press **1–9** to choose a theme and **T** to change tolerance | [Win32 themes](examples/preview.c) |
| Edit a measurement in an existing list | Press **F2**, double-click a Value cell, then press Enter or Esc | [MFC DataGrid](examples/02_MFC_Theme/main.cpp) |
| Arrange a ribbon workspace | Press **F3** and drag the Stations caption to undock the pane | [MFC workspace](examples/03_MFC_Native/main.cpp) |

![Industrial UI gallery changing themes and tolerance for a simulated 12.04 mm measurement](images/mfc-ui-themes.gif)

The reading stays at 12.04 mm. Tightening the tolerance around a 12.00 mm target from ±0.05 mm to ±0.02 mm changes the result from pass to fail.

## Preview 9 · In preparation

The next package brings six modules into a single Windows x64 gallery. Follow a simulated part from image input to a result on screen, then build the same steps from C and C++ examples. **Preview 8 remains the current download.** The features below are being tested separately.

| Module | What to try in Preview 9 |
|---|---|
| Core | Advance a simulated inspection sequence and check timeouts |
| Vision | Threshold a grayscale image, find connected regions and inspect edges |
| Viewer | Measure a 2D line profile or pick a point on a 3D mesh |
| Compute | Prepare tensors and compare CPU and Direct3D calculations |
| AI | Run detection and segmentation with synthetic ONNX test models |
| UI | Edit results in a grid, plot measurements and draw overlays |

The candidate includes API headers, libraries, an offline gallery and CMake examples. The ONNX fixtures exercise the interface. Production inspection requires a model validated on your own images. Keep Preview 8 and the upcoming SDK in separate directories.

## Native MFC ribbon and docking

> **Compatibility** · Both `CWinApp` and `CWinAppEx` are supported. When the registry key or profile name is missing, the frame skips workspace restore and save. Configured apps retain MFC behavior. **Replace `lib/IndustrialMfc.lib`, clean, rebuild and relink your app.** Replacing the DLL alone will not apply this fix. Build both `NativeWorkspace` and `NativeWorkspaceEx` with CMake using `-DMINE_MFC=ON`.

Press **F3** in the gallery or run `bin/NativeWorkspace.exe`. Choose **Setup** for inspection settings, **Theme** to change the palette, or **Menu** for a native popup. Drag the Stations caption to float or dock the pane.

| Application | Files |
|---|---|
| Existing HWND and CListCtrl extensions | [MineUI.h](include/MineUI.h), MineUI.lib, MineUI.dll |
| Native MFC classes | [IndustrialMfc.h](include/IndustrialMfc.h), IndustrialMfc.lib |

Open the [Visual Studio project](examples/03_MFC_Native/NativeWorkspace.vcxproj) or review the [integration example](examples/03_MFC_Native/main.cpp). The C++ extension targets Windows x64 Unicode, MSVC v143 Release, static MFC and /MT. Import IndustrialUI.props or link IndustrialUI::Mfc in CMake. Build the app with matching static MFC and /MT settings.

- Call IndustrialMfc::Install once in InitInstance. This sets the application-wide MFC visual manager. Check compatibility if your app already uses another manager.
- Use AddRibbon and AddPane with a NewFrame host. Populate MFC ribbon categories and panels, attach a child via BindContent and tune drag previews with DragPolicy.
- In the NewDialog initialization callback, bind edit fields, combos, checks, sliders, progress bars, scrollbars and the event log. Tree and Tabs attach to existing resources. VirtualGrid supports sorting and cell selection on LVS_OWNERDATA report lists. Use the C API below for stored-text editing and TSV.
- Use the owning UI thread. Child pointers are borrowed. After window destruction, release frames with DeleteFrame and dialogs with delete. Native caption colors depend on Windows DWM support.

## MFC Native DataGrid

Press **F2** in the gallery to open the MFC example. Double-click a Value cell or press **F2** in the list. Enter or leaving the editor commits, Esc cancels. Check **Row mode** to select entire rows. Extend with Shift+click or Shift+arrows. Use Ctrl+A and Ctrl+C/V for selection and clipboard operations. The sample reloads simulated values on station or tab changes.

After populating an existing CListCtrl, use the following on its UI thread. The theme is optional.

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

- Unicode LVS_REPORT lists with stored text only. For the C API, virtual lists, callback text, owner drawing and LVS_EDITLABELS are unsupported. Values stay in the original list.
- Use zero-based logical indices. All columns start read-only. Reapply permissions after adding or deleting columns. Row structure changes and sorting clear selection. MineGridGetSelectionV1 returns the anchor and active cell. Use MineGridSetRowModeV1 to switch modes and MineGridBeginEditV1 / MineGridEndEditV1 to control editing.
- MineGridExportV1 returns UTF-16 units including the terminator. MineGridPasteV1 starts at the active cell or column zero in row mode. Rectangular TSV uses logical column order, without embedded tabs, newlines or quoted-field parsing. Limit transfers to 65,536 cells, 1,048,576 UTF-16 units and 32,767 units per cell. Protected and out-of-bounds writes are rejected before mutation.
- Call MineGridDetachV1 before reparenting or DLL unload. Window destruction detaches automatically. Custom and Overlay DataGrid are excluded.

## Use in your own x64 MFC application

Extract the ZIP. In Visual Studio Property Manager, add [IndustrialUI.props](IndustrialUI.props) to each x64 configuration. It adds the include path, links MineUI.lib and copies MineUI.dll beside your application. No SDK installer is required. For CMake, set IndustrialUI_DIR to the extracted root, call `find_package(IndustrialUI CONFIG REQUIRED)` and `industrial_ui_attach(MyApp)`. Open the [Visual Studio sample](examples/02_MFC_Theme/MfcTheme.vcxproj) and build Release x64 with the v143 MFC tools.

Use `#include <MineUI.h>` and run this on the owning UI thread after creating the control. Replace IDC_DIAMETER with your resource ID. The [MFC sample](examples/02_MFC_Theme/main.cpp) uses separate result colors.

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

Individual overrides also work under a regular CWnd. They survive dialog theme changes and removal. Call MineDetachControlThemeV1 on each override to restore inherited or original drawing before reparenting or unloading. The DLL copies the palette. MineSetControlFontV1 borrows an HFONT until reset with nullptr or detachment. Keep the font alive. Use MineGetWindowDpiV1 and MineScaleDipV1 to size your layout again on WM_DPICHANGED. Community covers native controls only. Custom and Overlay UI are excluded.

## Try Community Preview 8

![Community Preview 8 inspection gallery](images/community-preview8.png)

Extract the full ZIP into a new folder. Run `bin/CommunityGallery.exe` without Visual Studio and choose a theme with **1–9** or the arrow keys. Press **T** or click the tolerance setting. A simulated reading of 12.04 mm against a 12.00 mm target passes at ±0.05 mm and fails at ±0.02 mm.

Press **C** or click **Next palette** to change just the six button previews. Select a theme again to reset them. Press **F2** to try the MFC example, where the result label changes color after each inspection.

**F1** opens Win32 and **F2** opens MFC with the selected theme. Try `bin\MfcTheme.exe --theme=3` or `bin\preview.exe --theme=3` to launch either sample with the third palette. Each sample manages its own tolerance setting.

Progress bars and sliders now use double buffering. The SDK exposes 22 C functions and a separate MFC C++ library. This Windows x64 preview is unsigned.


![Nine included theme palettes and their button states](images/themes.svg)

## Try the inspection dialog

Extract the entire ZIP on Windows x64. Keep `MineUI.dll` beside the executables. Open **`bin/MfcTheme.exe`** and click **Run inspection**. The simulated reading of 12.04 mm passes the default tolerance. Select **Tight tolerance** and run it again to see it fail. Switch themes without losing the input or check state.

![Inspection cycle with native MFC radio buttons, slider and progress bar](images/community-cycle.png)

In **Inspection cycle**, select **Remaining** to display 35% instead of 65%. Move the slider or use the arrow keys while it has focus. The progress bar and percentage update together. Choose **Completed** to see the original direction. Changing the theme keeps the selected mode and position.

![MFC sample with tabs, station tree and measurement list](images/community-mfc.png)

Select **Station 02** in the TreeView to see its readings in the ListCtrl. Use the TabControl to switch between **Measurements** and **Limits**. Change themes with a row selected to check that your selection stays in place. The diameter input on the left is an independent simulation.

## Apply a theme to an existing MFC dialog

1. Add `include` to the C/C++ include directories and link `lib/MineUI.lib` in an x64 Unicode project.
2. Copy the matching `bin/MineUI.dll` next to the executable.
3. Include [MineUI.h](include/MineUI.h). After calling `CDialog::OnInitDialog()`, run this on the dialog's UI thread.

```cpp
if (!MineApplyDialogThemeV1(GetSafeHwnd(), 0)) {
    TRACE(_T("Theme unavailable\n"));
}
```

Call again with another index from 0 to 8 to change themes or discover newly added controls. The [MFC sample](examples/02_MFC_Theme/main.cpp) keeps its original resource IDs and handles commands in the dialog.

| Supported element | What changes |
|---|---|
| Dialog | Client background and static label colors |
| Button | Standard text push buttons, including the default button |
| Edit | Text and background colors |
| ComboBox | Standard non-owner-drawn `CBS_DROPDOWNLIST` field |
| CheckBox | Two-state check mark and label |
| GroupBox · CButton | Caption and frame around sibling controls |
| RadioButton · CButton | Standard radio indicator, label and keyboard focus |
| ProgressBar · CProgressCtrl | Determinate fill based on the native range, with paused and error colors on supported controls |
| Slider · CSliderCtrl | Track, thumb, tick marks and focus outline |
| TreeView · CTreeCtrl | Native tree background and text |
| ListCtrl · CListCtrl | Native background, text and text background |
| TabControl · CTabCtrl | Top, single-row text tabs with an accent under the selection |

Initialize common controls before creating the dialog. Include `ICC_PROGRESS_CLASS` and `ICC_BAR_CLASSES` in `InitCommonControlsEx`. Use common controls v6 for progress states. Marquee progress bars, push-style or right-indicator radio buttons and sliders with selection ranges or hidden thumbs retain native rendering. Use the [sample resources](examples/02_MFC_Theme/dialog.rc) with your existing message handlers. In report view, plain text column headers also follow the theme. Windows handles resizing, scrollbars, headers with icons or sort indicators and native selection colors. Owner-drawn lists and tabs with images, multiple rows, custom drawing or vertical layouts retain their native or application rendering. Detaching restores the original tree and list colors.

Use direct child controls. Windows still draws the title bar, native borders and some popup elements. Keep your own drawing code for owner-drawn buttons. Call `MineDetachDialogThemeV1(GetSafeHwnd())` to restore native drawing before reparenting controls or unloading the DLL. Closing the dialog cleans up automatically. Both functions return 1 on success and 0 on failure.

## Build the examples

Use an x64 Visual Studio Native Tools prompt with the Windows SDK. The MFC build also requires the matching MFC component. Tested with MSVC v143 in Release mode.

```bat
examples\build.cmd
examples\build.cmd --mfc
bin\MfcTheme.exe --test
```

The first command builds [HelloWorld](examples/01_HelloWorld/main.c) and the [Win32 preview](examples/preview.c). The second includes the MFC sample. Alternatively open [examples](examples/CMakeLists.txt) as a CMake project and set `MINE_MFC=ON`.

## AI-assisted development

The download includes `AGENTS.md`, a machine-readable API index in `ai/sdk-index.json` and a C++14 verification program in `ai/inspect.cpp`. Try asking your coding assistant to apply a theme to a single dialog, preserve its message handlers and run the MFC smoke test.

## Full product gallery

These development screenshots show additional features outside the Community download. They use simulated inspection data.

![Full Industrial UI component gallery](images/gallery.png)

### Shared control help · Development preview

Hover over **Stop** before starting an inspection to see why the button is disabled. Start the simulation and the same tooltip drops the warning. Press **F1** for details and **Esc** to close. The gallery also shares help topics between MFC fields and their canvas overlays.

![Disabled Stop button with the condition for enabling it](images/control-help.png)

This feature is under internal development and is outside Community Preview 8.

### Ribbon tooltips and F1 help · Development preview

Hover over **Start** to see the selected scan profile and its keyboard shortcut. Before starting a simulation, hover over **Stop** to learn why it is unavailable. Press **F1** for more detail and **Esc** to return.

![Start tooltip with a scan profile, command description and shortcut](images/ribbon-help.png)

Native, custom and overlay ribbon demos share the same help content. Hosts can provide images, custom drawings and their own F1 handler. This feature is outside the Community Preview 8 download.

### Preview styles in the ribbon gallery · Development preview

Press **F6** or use the arrow beside **Theme** in the native, custom or overlay ribbon. Hover over a thumbnail to preview a theme, a height map palette or a profile line style. Click or press **Enter** to apply. Press **Esc** to keep the previous setting.

![Mist theme preview over the inspection map and profile](images/ribbon-gallery.png)

The host can supply icons, bitmap thumbnails or custom drawing callbacks. This internal gallery feature is outside the Community Preview 8 download.

### File menu and Backstage view · Development preview

Choose **File** or press **Alt+F** in the native, custom or overlay ribbon gallery. Save a simulated inspection project, reopen a recent file, switch themes or manage ribbon profiles. Press **Esc** to return to the inspection.

![Backstage view with project actions, recent files, appearance and settings](images/ribbon-backstage.png)

Project files store inspection settings and the view position. Images and measurement history stay out of the file. Hosts can register their own action pages. This internal gallery feature is outside the Community Preview 8 download.

### Responsive ribbons · Development preview

Narrow the inspection window and watch the processing tools fold into a group button. Open it to reach the commands, or use **•••** on smaller screens. Widen the window to restore the layout.

![Custom ribbon with acquisition and camera controls beside collapsed groups](images/ribbon-responsive.png)

The host sets group priorities across native, custom and overlay ribbons. MFC handles native panel sizing. Custom and overlay ribbons use the available width and display scale to fit whole groups. This internal preview is outside the Community Preview 8 download.

### Ribbon KeyTips · Development preview

Tap **Alt** to see the keys for tabs and Quick Access in the native, custom and overlay galleries. In the default layout, press **Alt → I → A → S** in sequence to start a simulated inspection. Press **Alt → 2** to stop it.

Use the arrow keys and **Enter** to navigate, **Esc** to go back, or **F2** to change a key for the current profile. The internal galleries include this feature. Community Preview 8 does not include it.

![Ribbon KeyTips for six tabs and four Quick Access commands](images/ribbon-keytips.png)

### Find a ribbon command · Development preview

Press **Ctrl+Shift+P** in the native, custom or overlay ribbon gallery. Type a command, tab or group name. For example, try **grid display** to find Grid in the Display group. Use the arrow keys and **Enter** to run it, or **Esc** to cancel.

Search follows your current layout and shows shortcuts and unavailable actions. This feature is in the internal galleries and is outside the Community Preview 8 download.

![Search results for Inspection with command paths and keyboard shortcuts](images/ribbon-search.png)

### Ribbon editor and profiles · Development preview

Create a tab for setup and another for inspection. Drag groups onto tabs, move commands between groups, or hold **Ctrl** while dragging a command to copy it. Use **New profile** to keep separate layouts for different tasks.

In the internal galleries, press **F9** or choose **Settings → Customize** to reorder tabs, groups and commands, pin shortcuts to Quick Access, and choose the opening tab. **Apply once** changes the current window. **Save and apply** restores the layout the next time you open that gallery.

Native, custom and overlay ribbons keep separate per-user layouts. The overlay also remembers its position and opacity. Inspection settings and measurements stay out of these files. This editor is outside the Community Preview 8 download.

![Ribbon editor with tabs, groups, commands and Quick Access lists](images/ribbon-layout.png)

### Overlay ribbon · Development preview

Move the ribbon over the simulated height map without resizing the scan. Drag the dotted grip, use the pin to collapse the ribbon when the pointer leaves, or hold **Ctrl** and scroll over it to adjust background opacity. **F8** hides the ribbon so you can inspect the samples beneath it.

![Floating ribbon over a simulated surface scan with a linked profile and inspection result](images/overlay-ribbon.png)

### Custom ribbon · Development preview

Click a row in the simulated height map to see its profile and inspection result. **Peak** and **Valley** move the cursor to the highest and lowest samples. The custom ribbon combines Multi icons with compact control groups and moves extra commands into an overflow menu when space is limited.

All three ribbon galleries use simulated data. The ribbon galleries are internal previews and are outside the Community Preview 8 download.

![Custom ribbon with a simulated height map, line profile and inspection result](images/custom-ribbon.png)

### Native MFC ribbon · Development preview

The native MFC gallery uses the same six tabs, Multi icons and nine themes. Select a camera, adjust exposure and gain, then compare raw and smoothed profiles. On the initial frame, **Measurement → Strict** changes the tolerance from ±30 µm to ±10 µm and the result from PASS to FAIL. **Standard** restores the original limit. Zooming the profile preserves the full-row result.

![MFC ribbon with inspection commands and a simulated surface profile](images/native-ribbon.png)

| Docking workspace | Inspection grid |
|---|---|
| ![Docked measurement panels](images/docking.png) | ![Cell selection and inspection results](images/standard.png) |
| **Signal analysis** | **Statistical process control** |
| ![Two measurement cursors](images/chart-analysis.png) | ![Control charts and process capability](images/spc.png) |
| **Temperature contours** | **3D surface measurements** |
| ![Heatmap with contour lines](images/contour-overlay.png) | ![Surface plot](images/surface.png) |

## Roadmap

**Current download · Community Preview 8** (`0.1.68-preview.8`, Windows x64). Preview numbers identify downloadable builds. Phase numbers track development milestones. An internal milestone does not add features to the current download.

See the [Preview 9 module plan](#preview-9--in-preparation).

### Community releases

| Release | Package version | Added in this release |
|---|---|---|
| Preview 1 | `0.1.68-preview.1` | Nine themes, button state colors, API index and runnable examples |
| Preview 2 | `0.1.68-preview.2` | Attach and remove themes on existing MFC dialogs |
| Preview 3 | `0.1.68-preview.3` | TreeView, ListCtrl and TabControl |
| Preview 4 | `0.1.68-preview.4` | GroupBox, RadioButton, ProgressBar and Slider, bringing the total to 12 MFC controls |
| Preview 5 | `0.1.68-preview.5` | Interactive inspection gallery, theme handoff to both samples, double-buffered progress bars and sliders |
| Preview 6 | `0.1.68-preview.6` | Per-control palettes, fonts, DPI, Visual Studio and CMake integration |
| Preview 7 | `0.1.68-preview.7` | Native MFC ribbon, docking, control extensions and editable report lists |
| **Preview 8** | `0.1.68-preview.8` | CWinAppEx frame startup and shutdown fix |

Preview 5 checks cover 576 button state combinations, C11 and C++14 examples, and the five exported DLL functions against the API index.

### Development milestones

| Phase | Result |
|---|---|
| Phase 0.3 | Generate the API index from public C declarations |
| Phase 0.3.1 | Package the SDK, gallery and C, Win32 and MFC examples for Preview 1 |
| Phase 0.3.2 | Separate Community and internal full UI builds |
| Phase 0.3.3 | Add MFC dialog theme attachment and removal in Preview 2, bringing the C API to five functions |
| Phase 0.3.4 | Extend native tree, list and tab theming in Preview 3 |
| Phase 0.3.5 | Expand to 12 MFC controls in Preview 4 with the same five functions |

### Internal development · Not included in Preview 8

| Stage | Scope |
|---|---|
| Internal · Phase 0.3.6 | Shared commands for tabs, groups, split buttons, Quick Access and keyboard shortcuts. |
| Internal · Phase 0.3.7 | Native MFC ribbon with themed tabs, command groups, a theme split button and contextual cursor tools. |
| Internal · Phase 0.3.8 | Custom ribbon with theme overrides, keyboard navigation and an overflow menu. |
| Internal · Phase 0.3.9 | Native and custom ribbons share input validation and command state. The custom layout supports one to three rows per column. |
| Internal · Phase 0.3.10 | Native MFC and custom ribbon galleries for simulated surface inspection, with linked height maps, line profiles and tolerance checks. |
| Internal · Phase 0.3.11 | Movable overlay ribbon with adjustable opacity, automatic collapse and shared inspection commands. |
| Internal · Phase 0.3.12 | Ribbon customization, per-user layout files, automatic restore and factory defaults. |
| Internal · Phase 0.3.13 | Create, rename and delete tabs and groups, drag to reorder, and switch between named profiles. |
| Internal · Phase 0.3.14 | Search ribbon commands by name or location and run them from the keyboard. |
| Internal · Phase 0.3.15 | Navigate the ribbon with Alt, edit field values and customize access keys per profile. |
| Internal · Phase 0.3.16 | Responsive ribbon layout, priority-based group collapse and popup menus. |
| Internal · Phase 0.3.17 | Backstage view, recent files, inspection projects and host-defined action pages. |
| Internal · Phase 0.3.18 | Ribbon gallery with live previews, keyboard selection and custom thumbnails. |
| Internal · Phase 0.3.19 | Illustrated command tooltips, explanations for unavailable actions and contextual F1 help. |
| Internal · Phase 0.3.20 | Shared tooltips and F1 help for MFC controls and overlays, with contextual targets such as tree nodes and grid cells. |

### Areas under consideration for future releases

- Command-line tools, project creation and build checks
- AI coding guidance and MCP integration
- Module selection, dependencies and Visual Studio compatibility
- Step-by-step MFC docking and data grid migration guides

Future availability and licensing are confirmed per release. Share compatibility requests through [Issues](https://github.com/4DMINE-Labs/IndustrialSDK/issues) without including private project files or keys.

## Usage terms

Personal non-commercial use and internal technical evaluation before adoption are free. Commercial development, routine business use, equipment deployment and redistribution require separate written permission. This summary refers to the [SDK terms of use](LICENSE.txt). The [MIT license](examples/LICENSE) covers only the example sources and build files.

© 2026 4DMINE. All rights reserved.
