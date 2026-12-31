#pragma once
// Bridge between xrCore math types and the engine's CRenderDevice.
// On Windows these were inline calls to the global Device object, which creates a
// core->engine dependency. On Linux (and optionally on Windows) the calls go through
// these hooks implemented in xrEngine.

#include "_types.h"

template <class T>
struct _vector3;
template <class T>
struct _matrix;

typedef _vector3<float> Fvector;
typedef _matrix<float> Fmatrix;

void xrDevice_hud_to_world(Fvector& v);
void xrDevice_world_to_hud(Fvector& v);
void xrDevice_hud_to_world_dir(Fvector& v);
void xrDevice_world_to_hud_dir(Fvector& v);
void xrDevice_hud_to_world(Fmatrix& m);
void xrDevice_cam_to_world(Fmatrix& m);
void xrDevice_world_to_hud(Fmatrix& m);
void xrDevice_hud_to_world(Fmatrix& m, Fmatrix& proj);
u32 xrDevice_time_delta();
