#pragma once
#include <stdint.h>
#include <wchar.h>
#ifdef __cplusplus
extern "C" {
#endif
enum { IF_SAVE=1, IF_LIGHT=2, IF_MANAGE=4, IF_NO_WATCH=8, IF_NO_DROP=16, IF_NO_EXPLORER=32 };
enum { IF_OK=0, IF_CANCEL=1, IF_INVALID=2, IF_BUFFER=3, IF_ERROR=4 };
typedef struct IF_Options {
    uint32_t size, flags;
    void *owner;
    const wchar_t *title, *initialFolder, *rootFolder, *fileName, *filterName, *patterns;
} IF_Options;
#ifdef INDUSTRIAL_FILES_BUILD
#define IF_API __declspec(dllexport)
#else
#define IF_API __declspec(dllimport)
#endif
/* UI thread only. Capacity and required are UTF-16 code units including NUL.
   On IF_BUFFER no partial path is returned. Use 32768 for long Windows paths. */
IF_API uint32_t IF_Version(void);
IF_API int IF_Show(const IF_Options *options, wchar_t *path, uint32_t capacity, uint32_t *required);
#ifdef __cplusplus
}
#endif
