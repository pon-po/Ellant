#pragma once
// minimal stand-in for libil2cpp's il2cpp-config.h.
//
// the real one pulls os/c-api platform headers, emscripten shims and a wall of profiling
// switches. none of that changes a struct layout, and all of it fights a plain MSVC DLL build,
// so this vendored copy carries only the platform macros the structural headers actually use.
//
// headers in this folder are verbatim copies of
//   MlgmXyysd/libil2cpp -> libil2cpp/Unity_6000.0/6000.0.5f1
// this file and il2cpp-pinvoke-support.h are local replacements.

#include <stdint.h>
#include <stddef.h>
#include <string.h>

#if defined(_MSC_VER)
#define IL2CPP_COMPILER_MSVC 1
#else
#define IL2CPP_COMPILER_MSVC 0
#endif

// cctor_thread is declared with it, so it decides where that field lands. alignas matches what
// il2cpp's own __declspec(align(8)) does on the offsets that matter.
#define ALIGN_TYPE(alignment) alignas(alignment)

#if IL2CPP_COMPILER_MSVC
#define IL2CPP_ZERO_LEN_ARRAY 0
#else
#define IL2CPP_ZERO_LEN_ARRAY
#endif

#define IL2CPP_SIZEOF_VOID_P 8

// export/attribute decoration and COM calling convention: no layout impact, but the WinRT
// interface block in il2cpp-windowsruntime-types.h does not parse without them
#define LIBIL2CPP_CODEGEN_API
#define NOVTABLE
#define STDCALL __stdcall
#define IL2CPP_EXTERN_C extern "C"

typedef int32_t il2cpp_hresult_t;

// upstream forward-declares this in a vm/ header we do not vendor
typedef struct Il2CppInteropData Il2CppInteropData;