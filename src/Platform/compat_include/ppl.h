#pragma once
// Compatibility implementation of the small subset of Microsoft PPL used by X-Ray.
#ifndef _WIN32
#include "xr_ppl_compat.h"
#else
#error "this shim is for non-Windows only"
#endif
