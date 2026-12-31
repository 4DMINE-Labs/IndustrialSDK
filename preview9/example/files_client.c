#include <windows.h>
#include <stdio.h>
#include <IndustrialFiles.h>

int wmain(int argc, wchar_t **argv) {
    static wchar_t path[32768];
    IF_Options o = {sizeof(o)};
    o.flags = argc > 1 && !wcscmp(argv[1], L"--save") ? IF_SAVE : 0;
    o.title = o.flags ? L"Save inspection image" : L"Select inspection image";
    o.filterName = L"Images";
    o.patterns = L"*.png;*.bmp;*.jpg";
    if (o.flags) o.fileName = L"inspection.png";
    int status = IF_Show(&o, path, 32768, NULL);
    if (status == IF_OK) wprintf(L"%ls\n", path);
    return status == IF_CANCEL ? 0 : status;
}
