#pragma once
#define PLATFORM_WINDOWS
#ifdef PLATFORM_WINDOWS
#include <windows.h>
EXTERN_C IMAGE_DOS_HEADER __ImageBase;
#endif