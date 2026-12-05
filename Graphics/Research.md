# GPU simulation laboratory

[Open the single-file demo](https://raw.githack.com/JadanPoll/-Frontier.WASM/refs/heads/main/Graphics/Simulation.html) (external preview, availability not verified).

One cyclic cellular automaton, the same initial state and integer update law, four execution mechanisms:

| Backend | Mechanism |
|---|---|
| JavaScript | Typed arrays, CPU loops. |
| C/WASM | Real Clang-produced freestanding module embedded as bytes, explicit exported buffers and step function. |
| WebGL2 | Fullscreen triangle invokes a fragment shader for each cell; ping-pong RGBA8 textures and framebuffers. |
| WebGPU | WGSL compute shader, storage buffers, bind groups, 8×8 workgroups, two state buffers. |

The WASM kernel is precompiled, unlike the root C compiler playground. There is no runtime C compiler download here. [Kernel source](Simulation.c); the embedded bytes are from native Clang targeting wasm32. To regenerate an equivalent binary: `clang --target=wasm32 -O3 -nostdlib -Wl,--no-entry -Wl,--export-memory Simulation.c -o Simulation.wasm`; replace the HTML WASM constant with its base64 bytes. Grid dimensions must be powers of two up to 1024.

Use Reset with equal grid and seed for comparisons. Measure 32 steps separates batch execution plus completion from readback and CPU display. These are wall-clock measurements, not exclusive GPU timestamp measurements; first batches may include warmup and driver work. WebGL2 uses `finish`; WebGPU waits for queue completion. Both read back once per batch. Rendering through a common CPU canvas makes transfer cost visible; this is not the fastest GPU-resident renderer. No claim that any backend wins universally. WebGPU requires a secure context and an available adapter.

## Validation

Self-test independently initializes each backend, compares every cell with JS at generations 1, 4 and 11 for two inputs, and checks a wraparound fixture. It reports unavailable/failed paths explicitly. HTML JS syntax was checked before commit; GPU execution and Safari compatibility have not yet been established. No numerical benchmark is claimed.

## Research trajectory

1. Compare same-rule correctness and transfer costs with actual hardware.
2. Keep the display on the GPU: use a render shader sampling the state texture/buffer. Compare synchronized readback vs zero-readback presentation.
3. Replace local stencil with particle interactions, tiled matrix multiplication or fluid advection. Compare workgroup size, locality, bandwidth and numerical error.
4. Add raw vertex/fragment rendering, depth and instancing. Then compare with Three.js, not before understanding the API boundaries.
5. Explore JS/WASM ownership, SIMD, worker isolation and where host-to-device transfers dominate.

Precedents: [WebGPU Game of Life codelab](https://codelabs.developers.google.com/your-first-webgpu-app), [official WebGPU samples](https://webgpu.github.io/webgpu-samples/), [WebGPU Fundamentals](https://webgpufundamentals.org/webgpu/lessons/), [WebGL2 Fundamentals](https://webgl2fundamentals.org/), [Three.js examples](https://threejs.org/examples/).
