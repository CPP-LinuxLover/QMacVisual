#pragma once

// Portable replacements for the small set of Windows base types used by the
// MindVision SDK headers. On Windows the real <winsock2.h> remains in use.
#ifdef _WIN32
#include <winsock2.h>
#else
#include <cstdint>
#include <cstddef>

typedef uint8_t  BYTE;
typedef int      BOOL;
typedef int      INT;
typedef unsigned int UINT;
typedef unsigned short WORD;
typedef unsigned long DWORD;
typedef int32_t  LONG;
typedef uint16_t USHORT;
typedef int16_t  SHORT;
typedef float    FLOAT;
typedef double   DOUBLE;
typedef void*    PVOID;
typedef void*    LPVOID;
typedef void*    HANDLE;

#ifndef WINAPI
#define WINAPI
#endif
#ifndef __stdcall
#define __stdcall
#endif
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#endif
