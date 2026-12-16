#pragma once
// local replacement. the upstream file pulls utils/StringView.h, which drags in the whole
// utils tree for a type the structural headers never mention. nothing here needs it: the
// reverse-pinvoke fields in the code-registration structs are plain Il2CppMethodPointer.

#include "il2cpp-api-types.h"