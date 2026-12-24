# RHI and the native Vulkan renderer

`RHI.h` is the render device interface the engine (Gamebryo's NiDX9Renderer, BSShader, game code) talks to instead
of Direct3D 9. It keeps D3D9's vocabulary (method names, render-state enums, formats, descs) because the engine sets
thousands of states by value through Gamebryo's state cache, but the objects are our own classes, so a backend does not
need the D3D9 runtime or COM.

Vulkan (`Vulkan/`) is the only backend. The D3D9 types come from `D3D9Defs.h` and the D3DX math the engine uses from
`D3DXMath.h` (same names, row-vector conventions): the build needs neither the D3D9 headers nor the DirectX SDK, and
the exe imports no D3D9 or D3DX DLL.

## Vulkan backend

Vulkan 1.2 with dynamic rendering, synchronization2 and extended dynamic state 1 and 2 through their extensions on
every device (`Vulkan/VkBaseline.h`: a 1.2 application may not use 1.3 core), `VK_KHR_push_descriptor`, and
`VK_EXT_graphics_pipeline_library` when present. volk loads the loader at run time; VMA allocates memory.

- `VkInstance.cpp`: instance, adapter/mode queries, format support, the SM3 caps report (ported from DXVK).
- `VkPlatform*.cpp`: the only window-system code (surface, client size, display modes). Replace with SDL3 for Linux.
- `VkDevice.cpp`: device, three command-buffer slots (main + upload command buffer, fence, host-visible ring),
  swapchain (the back buffer is an internal image blitted at Present), render targets, clears, state setters.
  Graphics submissions signal a timeline semaphore (the serial), so any thread can see what the GPU has finished.
- Uploads: textures and busy buffers are written through staging blocks (`iRHIStagingMB`, growing to
  `iRHIStagingMaxMB` while cells stream in). The first upload of a sampled image (every texture a loader creates) is
  recorded in a batch for the upload queue: a transfer-only family when there is one (copy engine, ownership
  release/acquire barriers), else a second graphics-family queue, else the graphics queue (a device with one queue
  family and one queue; `[Display] iRHIUploadQueue=1` forces this path, `=2` turns the batches off). Batches signal their own
  timeline and go out when a block's worth is recorded or with the frame, whose submission waits for them; other
  copies stay in the slot's upload command buffer. A loader that finds every block in flight waits on the
  timelines (never on the worker); the render thread never waits and takes a buffer of its own instead.
- `VkResources.cpp`: textures/surfaces with lockable CPU copies, DDS loader, buffers, copies, readbacks, vertex
  declarations, shader objects. Dynamic buffers rename on DISCARD; other buffers act like D3D9's managed pool: locks
  return a cached CPU copy (Gamebryo reads locked memory, which is uncached when mapped) and Unlock writes the range
  directly, or through the staging ring when the GPU may still read it. The copy is kept for buffers locked again.
- `VkDraw.cpp`: draw-time state: pipeline key, dynamic state (only changed values), uniform blocks (dynamic UBOs in
  set 1), samplers (push descriptors in set 0), vertex/index binding.
- `VkPipelines.cpp`: pipelines. With GPL the vertex/pixel shader parts are compiled when the engine creates the shader
  and a draw only links; a worker thread builds the link-time-optimised pipeline and swaps it in. The pipeline cache
  is saved to `VkShaderCache/pipelines.bin`; a cache whose header names another vendor, device or pipeline-cache UUID
  is discarded.
- `VkPrewarm.cpp`: pipeline manifest and start-up prewarm. Every pipeline a draw creates is recorded (shaders by GLSL
  hash, fixed function by generator key, plus the state key) in `VkShaderCache/pipelines.manifest`. At device
  creation a thread loads it and the shipped manifest (`<exe dir>/VkShaders/pipelines.manifest`) and, as soon as each
  entry's shaders exist, builds the link-time-optimised pipeline on worker threads (GPL: the vertex-input and
  fragment-output libraries are built too) while the engine initialises and the main menu runs. Results are merged at
  Present; a draw never waits for the prewarm. At most 3/4 of `iRHIMaxPipelines` are prewarmed. The game exits
  without tearing the device down, so the manifest and pipeline cache are saved every 15 s when new pipelines appeared.
  `suite.py --seed-pipelines` records the manifest from scratch over city, travel and interior and keeps it as
  `build/x64/pipelines.manifest`; `build_x64.py` ships it in `VkShaders`. `VK_RHI_NO_PREWARM=1` turns it off.
- `DxsoTranslator.cpp`: D3D9 shader bytecode (vs/ps 1.1-3.0) to GLSL; `ShaderCompiler.cpp`: GLSL to SPIR-V with
  shaderc (`shaderc_shared.dll`, loaded at run time) and a SPIR-V disk cache.
- Engine shaders never compile on the render thread: `CreateVertexShader`/`CreatePixelShader` queue translation,
  compilation and the GPL library on shader workers (cores - 1, at most 8, below normal priority) and return at once.
  The first draw that needs a shader waits for it, or builds it itself if no worker has started it; a shader that
  fails to build draws nothing. Fixed-function shaders are small and still compile at draw time.
- Build-time SPIR-V: with `OBLIVION_DIR` set, `build_x64.py --link` runs `toolchain/tools/shader_precompile` over
  `Data\Shaders\shaderpackage*.sdp` (same translator and options as the game) into `build\x64\VkShaders`, which is
  installed next to the exe (the harness copies it). The game reads it before `VkShaderCache`, so a first launch
  compiles none of the package shaders.
- `VkFixedFunction.cpp`: generated GLSL for the fixed-function pipeline (transforms, lighting, texgen, texture stages).
- `VkShaderInterface.h`: the binding and varying contract every generated shader follows; D3D9 fog, alpha test and
  user clip planes are emulated in the shaders from a render-state uniform block. The Y flip and the D3D9 half-pixel
  offset are applied through the viewport.

## Debugging and profiling

| Switch | Effect |
|---|---|
| `VK_RHI_VALIDATION=core\|sync\|gpuav\|bp` (`1` = core; + `VK_LAYER_PATH`) | Khronos validation, one mode per run (see Conformance); the first three messages of each id go to `VkValidation.log` |
| `VK_RHI_NO_PAGEABLE=1` | do not enable `VK_EXT_pageable_device_local_memory` |
| `[Display] bVkProfile=1` or `VK_RHI_PROFILE=1` | `VkProfile.csv`: per frame GPU ms per pass (water, offscreen, scene, post, other: timestamps around the engine's pass events in `Main::DrawWorld`) and CPU counters (draws, pipeline binds/creations, shader compiles, descriptor updates, upload bytes, submit/present ms, queue submits, staging waits, upload-ring bytes and overflows, uniform upload ms, the render thread's wait for the worker); render-thread compiles are logged to `RHI.log` |
| `VK_RHI_TRACE_FRAME=<n>` (+ `VK_RHI_TRACE_DUMP_EVERY=<k>`) | one-frame call trace `VkTrace.log` and render-target dumps `VkTrace_*.png` |
| `RHI_PROFILE=1` | sampling profiler of the render thread, `RHIProfile.txt` (resolve with `toolchain\tools\rhi_profile.py`) |
| `VK_RHI_NO_GPL=1` | create whole pipelines instead of linking libraries |
| `VK_RHI_SHADER_CACHE=<dir>` | SPIR-V and pipeline cache folder (default `VkShaderCache`) |

Pass events are `rhi::Device::BeginEvent/EndEvent` (debug-utils labels), so
RenderDoc/Nsight captures show the passes; render targets are named.

## Conformance

The backend sticks to valid usage and to what the implementation reports; nothing relies on driver leniency.

- Requirements are written down as a Vulkan profile, `Vulkan/viblivion_profiles.json` (`VP_VIBLIVION_minimum`):
  Vulkan 1.2 with `timelineSemaphore`, the dynamic rendering, synchronization2 and extended dynamic state 1 and 2
  extensions and features, `VK_KHR_swapchain`, `VK_KHR_push_descriptor`,
  `shaderClipDistance`, `textureCompressionBC` (until DXT is transcoded) and a few limits (20 push descriptors, 17 vertex
  bindings, 4 dynamic uniform buffers, 4 colour attachments). Compared with `VP_KHR_roadmap_2022` it needs far less
  (no descriptor indexing, 4096 textures, no storage or sample-rate features) but adds push descriptors, which the
  roadmap profile lacks. Device creation checks all of it and fails with a message naming what is missing.
- Optional and used only when present: graphics pipeline libraries, `samplerAnisotropy` (clamped to
  `maxSamplerAnisotropy`), `fillModeNonSolid`, `independentBlend` (otherwise one write mask for all targets),
  `maintenance4`, `VK_EXT_4444_formats` (otherwise A4R4G4B4 expands to BGRA8), `VK_EXT_memory_priority`, `VK_EXT_pageable_device_local_memory`, linear filtering and blit support
  per format (present, `StretchRect` and mip generation fall back to nearest or skip with a log line), the first
  depth/stencil format the device supports, swapchain composite alpha and present mode from the surface caps.
- Portability (MoltenVK): `VK_KHR_portability_enumeration` and `VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR` when
  the loader has it; `VK_KHR_portability_subset` is enabled when the device lists it, with exactly the features it
  reports. Without triangle fans, fans are drawn as lists (indexed fans need the buffer's CPU copy); without point
  polygons or LOD bias those states are dropped; vertex binding strides respect `minVertexInputBindingStrideAlignment`
  and no attribute reads past its stride (the missing-attribute binding is per instance). Without view swizzles,
  L8/A8L8/X8 textures sample raw channels (a known gap; MoltenVK has swizzles on current Apple GPUs).
- Swapchain: recreated when the window size changes, after `VK_ERROR_OUT_OF_DATE_KHR` or `VK_SUBOPTIMAL_KHR`;
  skipped while minimised. Tested by resizing, minimising and restoring the window during a run (clean under core
  validation).
- Fullscreen (`bFull Screen=1`) has no exclusive mode and no display mode change: the window becomes borderless and
  covers its monitor, and Present scales the back buffer (`iSize W`x`iSize H`) to it, keeping the aspect with black
  bars. Alt-tab just switches windows.
- Tilers: a clear of the whole target before any draw becomes `LOAD_OP_CLEAR`, never-written attachments load with
  `DONT_CARE`, barriers name the exact stages and accesses (no `ALL_COMMANDS` except unknown layouts). Depth is still
  stored at the end of every pass: D3D9 streams give no look-ahead to know a pass is the last user of the depth
  buffer.

Validation: first with the Khronos layer from SDK 1.3.243 (no `VK_EXT_layer_settings`, so the mode goes through a
generated `vk_layer_settings.txt`) over the main menu, a city save, the ICPalace01 interior and a 25 s traversal at
1000 units/s; then with the layer built from the `vulkan-sdk-1.4.363.1` tag of Vulkan-ValidationLayers (layer only,
`VK_LAYER_PATH`, configured through `VK_EXT_layer_settings`) over save load, inventory and race menu (harness
`OpenInventory`, `ShowRaceMenu`), ICPalace01 and the OblivionMQKvatch plane with its gate. The 1.4.363 layer warns
that the `enables`/`disables` settings are deprecated (they still apply).

| Mode | Result |
|---|---|
| core | 0 errors. One performance warning: vertex outputs/attributes the next stage does not read (`OutputNotConsumed`); the D3D9 declarations and DXSO outputs are translated as declared |
| sync (syncval) | 0 hazards (one write-after-write between two staging copies to the same buffer was found and fixed) |
| gpuav | 0 errors with the 1.4.363 layer. The 1.3.243 layer reported a uniform read past the end of a dynamic-offset buffer ("descriptor size" 11 and 32 bytes) and an unwritten sampler slot in the menu scenes; neither appears with the current GPU-AV, and an 11-byte size cannot come from an aligned dynamic offset, so they were false positives of the old build |
| bp + NVIDIA + Arm | no correctness warnings. Remaining performance notes are D3D9 semantics or engine behaviour: sampler LOD clamp/bias, anisotropy and mixed wrap modes are the engine's sampler states (`D3DTEXF_NONE` mip filtering is maxLod 0.25); pipeline rebinds, many small indexed draws and sparse index ranges follow Gamebryo's draw order and shared buffers (Mali-G31 is Bifrost with IDVS, the sparse-index note is for pre-G71); non-FIFO present only with `iPresentInterval=0`. The 1.4.363 layer also counts submissions: up to ~3800 in one frame while a cell loads (loader-thread uploads each flush the upload command buffer when the staging ring fills); steady frames submit once |

A weak device is simulated with the Profiles layer and `VP_VIBLIVION_weak_test` (no GPL, emulated portability subset
without fans, point polygons, LOD bias, swizzle or beyond-stride access, no anisotropy, wide lines, non-solid fill,
independent blend or maintenance4): the game runs the city and interior scenes, and core and sync validation are clean
with the validation layer placed above the Profiles layer (`VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation;VK_LAYER_KHRONOS_profiles`).

## Performance

`suite.py` (1920x1080 windowed, noon, uncapped) against the last D3D9 (DXVK) run. `vk_final` is before the pipeline
prewarm, `vk_final2` after it. Other sessions shared the GPU during both Vulkan runs, so the fps figures are noisy.

| Scenario | D3D9 avg / 1% low / frames > 33 ms / private MB | Vulkan `vk_final` | Vulkan `vk_final2` |
|---|---|---|---|
| city | 284 / 112 / 5 / 1056 | 302 / 85 / 5 / 1094 | 394 / 165 / 1 / 1071 |
| travel | 291 / 169 / 2 / 931 | 253 / 67 / 7 / 1019 | 280 / 85 / 2 / 1000 |
| interior | 443 / 139 / 1 / 1132 | 554 / 182 / 3 / 1064 | 584 / 184 / 7 / 1111 |

macOS on MoltenVK (Apple M4 Pro, 1280x720 windowed: the 1920x1080 suite size exceeds the desktop), avg / 1% low /
frames > 33 ms: city 218 / 124 / 12, travel 237 / 149 / 5, interior 229 / 112 / 5. Settled p99 is 5 to 10 ms in
every cell; the long frames are first arrivals (Arena 483 ms, Waterfront 283 ms). With `bVkProfile=1` in travel the
GPU takes 2.9 ms of a 3.7 to 4.2 ms frame (scene 1.8, water 0.7, post 0.3): close to GPU-bound, and the render worker's
present time is the wait for it. `MVK_CONFIG_SYNCHRONOUS_QUEUE_SUBMITS=0` only moves that wait to the fence.

Travel hitches, profiled with `--profile` and `bVkProfile=1` before the prewarm: in frames over 25 ms the RHI created
almost no pipelines (0 to 31 links, under 0.6 ms in total) and spent 1 to 3 ms in draw submission; the time went to
the engine (cell streaming in `IOManager::LoadQueuedPriority`, AI, `NiNode::OnVisible` culling). The travel 1% low
stays below D3D9's.

Pipeline prewarm: the shipped manifest (seeded from city, travel and interior) holds 298 pipelines, 120 KB on disk and
about as much in memory. A cold first launch builds all 298 in 730 ms on worker threads (fixed-function shaders
included) before the save finishes loading; with a warm pipeline cache 304 take 264 ms. The prewarm stops at 3/4 of
`iRHIMaxPipelines` (768 on the handheld preset).

Start-up: with the build-time SPIR-V a cold first launch (no `VkShaderCache`) compiles 4 fixed-function shaders on the
render thread before the first present (168 ms, 0.7 ms warm) instead of 657 package shaders (23 s). The longest
frame before the main menu is the engine's own data load (frame 3: 8.1 s cold, 7.1 s warm), which is not
shader work.

## Memory limits

`[Display]` keys, read once at device creation (`RHIConfig.cpp`, `rhi::GetConfiguredLimits`):

| Key | Default | Handheld (1 GB) | Bounds |
|---|---|---|---|
| `iRHIUploadRingMB` | 4 | 2 | per-frame host-visible ring for constants and UP vertices, x3 frames in flight (a frame that needs more allocates transient overflow freed when the frame retires) |
| `iRHIUploadRingMaxMB` | 16 | 4 | a ring that overflowed is replaced by a larger one (1.25 x what the frame used) up to this |
| `iRHIStagingMB` | 16 | 8 | staging kept for texture and buffer uploads, in blocks of a quarter of this; a block is reused when its copies are done |
| `iRHIStagingMaxMB` | 48 | 16 | staging may grow to this while cells stream in; blocks above `iRHIStagingMB` are freed after 600 frames unused. Uploads larger than a block get a buffer of their own |
| `iRHIHeapBlockMB` | 16 | 16 | GPU memory block size VMA sub-allocates from (VMA's default 256 MB left ~300 MB committed but unused after cell changes) |
| `iRHIHeapKeepMB` | 256 | 32 | empty blocks kept per memory type for reuse; VMA's own policy (keep one) frees and reallocates hundreds of MB at a cell change, and the driver releases freed memory late, so both stay committed for a second or two |
| `iRHIShaderCacheMB` | 64 | 16 | on-disk SPIR-V cache; new entries are not written past the cap |
| `iRHIPipelineCacheMB` | 64 | 8 | persisted pipeline cache; not saved past the cap |
| `iRHIMaxPipelines` | 8192 | 1024 | in-memory pipelines; the map is flushed (pipelines rebuilt on demand) when it reaches the cap |

On the NVIDIA Windows driver device memory counts toward the process's private bytes (D3D9's video memory does
not, but its managed-pool system copies do). Interior tour, steady state, before and after the caps above:

| Category | Before | After |
|---|---|---|
| VMA device memory, blocks / allocations | 748 / 425 MB (256 MB blocks) | 410 / 344 MB (16 MB blocks) |
| Block churn at a cell change (freed and reallocated while the driver still holds the old memory) | +270 MB for ~2 s | none (empty blocks reused) |
| Upload rings + staging ring | 3 x 32 + 32 MB | 3 x 4 + 12 MB |
| Vertex/index buffers / their CPU copies | 50 / 0.5 MB | same |
| Texture CPU copies (locked textures) | 10 MB | same |
| Command-stream chunks | 3 MB | same |

`RHI.log` gets a memory line every 5000 frames: process private bytes, VMA allocation/block bytes per heap, the
rings, buffer bytes, CPU copies of buffers and textures, command-stream chunks and the pipeline count.

## Texture formats

`Vulkan/VkFormats.cpp: GetFormatInfo` is the single place that maps a D3D9 format to the backend format, swizzle,
block size and CPU conversion; `ParseDDS` is the single place file data enters. A target without BCn (Mali, most
GLES devices) needs DXT textures transcoded: either offline (Data\Textures repacked to ETC2/ASTC, with a new
`D3DFORMAT` FOURCC handled in `GetFormatInfo`/`ParseDDS`) or at load time inside `CreateTextureFromDDS`. The Vulkan
backend logs at start-up when `textureCompressionBC` is missing.

## What a GLES 3 backend has to provide

Nothing above the RHI knows about Vulkan: push descriptors, dynamic uniform buffers, graphics pipeline libraries and
dynamic rendering are private to `Vulkan/`. A GLES 3.x backend (for example the Mali-G31 class handhelds) implements
`rhi::Instance`/`rhi::Device` and the resource classes the same way, and can reuse most of the backend-neutral parts:

- Shaders: `DxsoTranslator` and `VkFixedFunction` emit GLSL 450 for Vulkan. For GLES they need a `#version 300 es`
  (or 310 es) variant: no `set =`/`binding =` qualifiers (bind uniform blocks and samplers by name or with
  `layout(binding)` on 310 es), `gl_ClipDistance` is unavailable on most GLES 3 drivers (user clip planes become a
  `discard` on an interpolated distance in the pixel shader), precision qualifiers, and no `textureGrad` on cube
  shadow samplers. The varying/constant contract in `VkShaderInterface.h` stays the same.
- State: D3D9 render states map to GL state almost one to one (blend, depth, stencil, cull with
  `glFrontFace(GL_CW)`, scissor, colour mask); the backend must cache GL state itself, because driver calls cost far
  more on an A53 than on desktop. Keep the dirty tracking the Vulkan backend uses (only changed state is emitted).
- Constants: one uniform buffer per stage updated with `glBufferSubData` of the used range (or a persistent ring with
  `glMapBufferRange` + unsynchronised writes), plus the render-state block.
- Vertex input: a VAO per (declaration, shader inputs) pair, `glVertexAttribPointer` with the declaration's offsets.
  D3DCOLOR needs a BGRA swizzle in the shader (GLES has no `GL_BGRA` vertex format).
- Y flip and half-pixel offset: GL's window origin is bottom-left, so render to FBOs as D3D does and flip once at the
  final blit, adding the half-pixel offset to the projection in the vertex shader epilogue.
- Textures: `GetFormatInfo` gets a GLES table (L8/A8L8 as R8/RG8 + swizzle, BGRA via swizzle or CPU conversion);
  BCn must be transcoded (see above).
- Queries: `GL_ANY_SAMPLES_PASSED` for occlusion; locks map to `glTexSubImage2D` from the CPU copy.
- Budget: the profiler's `ns_per_draw` and `ns_per_state` columns are the numbers to watch; at ~1,000 draws per frame
  an A53 needs well under 10 us per draw including the driver.

## deko3d backend

`Deko3d/` implements the RHI on deko3d, the Switch's only renderer (`VIBLIVION_DEKO3D`). Switch builds compile it in
place of the Vulkan backend, taking from `Vulkan/` only the backend-neutral shader generators (`DxsoTranslator.cpp`,
`VkFixedFunction.cpp`); everything lives in `rhi::dk` except `rhi::CreateDeko3dInstance`.

- Files: `DkDevice.cpp` (creation, submission, swapchain and Present, targets, clears, queries, state setters),
  `DkDraw.cpp` (draw state, constants, vertex input, samplers, shader worker), `DkResources.cpp` (textures, buffers,
  uploads, copies, DDS, screenshots), `DkMemory.cpp` (heaps, pools, fence timeline), `DkFormats.cpp`, `DkMipGen.cpp`,
  `DkInstance.cpp` (caps, modes, format checks). Shaders come from `DkShaders.h` (`ShaderLibrary`).
- Recording: device calls record straight into one command buffer under the device mutex; Present submits it.
  One thread is the render thread (the last that drew); its state calls skip the mutex. Loader threads upload
  through a batch of their own, submitted ahead of the next frame list. Each list has a serial and a fence; memory,
  descriptor slots and query slots are reused once their serial's fence has passed. Uses recorded in an upload batch
  carry the open frame list's serial: the batch's own is newer but runs earlier.
- deko3d sets all 8 clip distances and the vertex point size on for good: every vertex shader writes all 8 clip
  distances and `gl_PointSize` (`DkGlsl.cpp`), else the hardware clips on garbage.
- deko3d sizes an image's block height from 1.5x its height but lays out mip offsets with level 0's block shrunk:
  images up to 8 block rows high (BC up to 32 px) overlapped their next level. Every 2D image passes a block
  height that already fits (`DkImageFlags_CustomTileSize`).
- No pipeline objects: a draw re-emits only the state that differs from what the list already has. Constants go
  into persistent per-stage uniform blocks with `dkCmdBufPushConstants`: the dirty registers the shader reads, and
  the changed parts of the fixed-function block. Alpha test is the
  hardware's, with the reference offset by half a step to match D3D9's 8-bit compare.
- Textures: one image descriptor per texture and deduplicated sampler descriptors (never freed, 2048 at most) in one
  CPU-written array. Copies use the copy engine, StretchRect and mip generation the 2D engine.
- Memory: images and static buffers in blocks of `iRHIHeapBlockMB`, empty blocks kept up to `iRHIHeapKeepMB`;
  static buffers locked more than once keep a CPU-cached copy, as the CPU reads uncached memory slowly;
  dynamic buffers, transient data and descriptors in memory that bypasses the GPU L2, because the CPU writes it while
  the GPU reads nearby bytes. Transient memory and staging follow `iRHIUploadRing*` and `iRHIStaging*`.
  A copy into an L2-cached buffer is followed by an L2 flush in the same list: a dirty line written back later could
  overwrite the CPU's next in-place write.
- Present: the back buffer is blitted with aspect kept (black bars) onto a 1920x1080 (docked) or 1280x720
  (handheld) swapchain, recreated when the dock state changes. A gamma ramp other than identity is drawn through
  instead (FSR's vertex shader and a ramp pixel shader, `GammaPixelGlsl`).
- Multisampling: 2x and 4x, for the back buffer and its depth only (the game multisamples nothing else). Each has a
  single-sample twin, as in the Vulkan backend: a StretchRect out of the back buffer is a filtered 2D-engine blit
  (the resolve), and once the scene has left it the twins take its place until Present. A multisampled depth
  copies one sample of each pixel.
- Emulators: Ryujinx takes at most 2 KB per inline constant update, so pushes are split into 2 KB pieces. Eden
  ignores `DkVtxAttribState.isBgra`: D3DCOLOR vertex colours show red and blue swapped there, not on hardware.
- FSR: with `iFSRQuality=1`, `FsrUpscale` runs the Vulkan backend's EASU and RCAS passes (`VkFsrGlsl.h`, in the
  pack); by default (0) RCAS alone sharpens a bilinear upscale in one pass (`DkFsrGlsl.h`, in the pack): 0.9 ms
  against 5 ms in handheld mode. A bilinear 2D-engine blit when the pack lacks the shaders. RHI.log names the mode in
  use when it changes: `FSR ready, fast` or `FSR ready, quality` (FSR 1), with ` (no fast shader)` when fast falls
  back to quality.
- Settings (environment): `VIBLIVION_DK_ZCULL=0` turns zcull off (on by default; a depth copy, a pixel shader that
  writes depth or a depth clear below 0.5 makes the next depth bind invalidate it), `VIBLIVION_DK_COMPRESS=0` turns
  off render target compression, `VIBLIVION_DK_SHADERBLIT=0` keeps every StretchRect blit on the 2D engine (by
  default scaled ones draw with FSR's vertex shader and a sampling pixel shader; `=1` makes 1:1 format blits draw too).
- Logging: `RHI.log` and stderr (`viblivion.log`) go through the port's log writer thread, which writes the SD card in
  chunks. The counters block (every 1000 presents) and the memory line (every 5000) come only with `bShowStats` or
  `VIBLIVION_DK_GPUTIME`; normal play logs nothing on a timer.
- Diagnostics (environment), each found a real bug:
  - `VIBLIVION_DK_TRACE=<s>:<frames>`: a text trace of those frames (every draw's state, shaders, textures, clears,
    target binds, queries) to `sdmc:/switch/oblivion/DkTrace-<n>.txt`.
  - `VIBLIVION_DK_DUMPRT=<s>`: BMPs of a blur chain's targets (from `<s>` s on, the first frame with a draw into a
    target of at most 512x512 that samples a larger render target; each step waits for the GPU) to
    `sdmc:/switch/oblivion/DkDump-*.bmp`, listed in `DkDump.txt`.
  - `VIBLIVION_DK_GPUTIME=1`: GPU time per frame and per render target pass in RHI.log and the overlay.
    `VIBLIVION_DK_GPUTIME=2[:<s>[:<frames>]]` also times every draw of those frames (default 0 and 30) by shader pair
    (relative figures; all pairs in `sdmc:/switch/oblivion/DkGpuDraws.txt`) and lists draws over 300 us.
  - `VIBLIVION_DK_KILL=<mask>` skips draws by class (1 relative constant addressing, 2 alpha blended, 4 blend
    weights, 8 fixed function, 16 over 64 VS constants). `VIBLIVION_DK_NOQUERY=1` answers occlusion queries visible.
  - `VIBLIVION_DK_NOCACHE=<mask>` turns off redundancy caches (1 state and bindings, 2 constants and state blocks,
    4 static buffer mirrors, 8 in-place static buffer writes).
  - `VIBLIVION_DK_SYNC=1` waits for the GPU after every submit, `VIBLIVION_DK_BARRIER_ALL=1` puts a full barrier with
    every invalidate before each draw and copy, `VIBLIVION_DK_DEPTHCLAMP=1` clamps depth in every draw,
    `VIBLIVION_DK_MAXLOD=<n>` caps every game sampler's LOD.
  - `VIBLIVION_DK_SCHED=2` rewrites loaded shader code to run fully serial (6-cycle stalls, every barrier waited).
  - `sdmc:/switch/oblivion/dkdiag.txt` (`NAME=value` lines) sets any of these that argv did not, for emulators.
- Not done: multisampled render targets other than the back buffer, sRGB and vertex texture queries, A2R10G10B10 and
  A4R4G4B4 render targets.

## No DirectX SDK

- D3D9 plain data (enums, descs, D3DMATRIX, D3DCAPS9, HRESULTs): `D3D9Defs.h`, the subset the engine uses.
- D3DX math (`D3DXMATRIX`, `D3DXVECTOR3/4`, `D3DXPLANE`, multiply, inverse, transpose, transforms, plane functions):
  `D3DXMath.h`.
- No run-time shader compiler: Gamebryo's HLSL/asm creators and BSShader's HLSL fallback (a shader missing from the
  package) fail cleanly; `D3DXMACRO`, `ID3DXInclude` and the constant-table/buffer interfaces are declared only so the
  engine's structures keep their layout.
- Tools-only D3DX (`GlobalFunc.cpp` local-map/LOD export) is dropped.
