// FpsUnlock switches read by renderer, engine and port code, apart from FpsUnlock.h so they need none of its headers.
#ifndef FPSUNLOCKREPACK_H
#define FPSUNLOCKREPACK_H

namespace FpsUnlock
{
// Display:bShowStats, the performance overlay: also turns on the diagnostic log lines. Declared for the port
// libraries too, which build without VIBLIVION.
bool QShowStats();
}  // namespace FpsUnlock

#ifdef VIBLIVION

namespace FpsUnlock
{
// Kill switches (VIBLIVION_OPT=Name=0,... or harness "Opt <name> <0|1>", FpsUnlock.cpp), all on by default.
// RenderThread: Swap runs on a render thread; main goes on once the scene is culled.
extern bool bOptRenderThread;
// LandFuse: a land chunk's run of sun-lit texture layer passes (LANDAD_A, one draw per layer) is drawn as one pass
// with a generated shader that blends the layers in order.
extern bool bOptLandFuse;
// LandFuseA: the fused pass also gives the target's alpha the value the layer passes left (a second, alpha-only draw;
// skipped on targets without alpha).
extern bool bOptLandFuseAlpha;
// LandFuseP: the same for the point-light layer passes (LAND2xDIFF_A), a chunk's layers under the same three lights
// in one additive draw.
extern bool bOptLandFusePoint;
// PassCache: skip stage setup a pass has already done.
extern bool bOptPassCache;
// SndPf: random ambient sounds play a pick loaded ahead on a worker, off the main thread.
extern bool bOptSndPf;
// FaceMut: morphing FaceGen head parts are MUTABLE, not VOLATILE: repacked only when the face moves (read when a head
// loads, so A/B across runs).
extern bool bOptFaceMut;
}  // namespace FpsUnlock

#endif
#endif
