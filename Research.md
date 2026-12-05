# WebAssembly as a portable execution substrate — research landscape

Initial survey, 2026-12-04. Scope: Wasm execution, compilation, sandboxing and component composition, including browser and standalone runtimes.

## 1. Research, working implementations and knowledge ecosystems

| Source | What to investigate |
|---|---|
| [WebAssembly core specification](https://webassembly.github.io/spec/core/) | Validation and operational semantics. |
| [Wasmtime](https://github.com/bytecodealliance/wasmtime) | Runtime, Cranelift compilation, WASI and components. |
| [WABT](https://github.com/WebAssembly/wabt) | Text/binary conversion and interpreter tools. |
| [Binaryen](https://github.com/WebAssembly/binaryen) | Wasm IR and optimization. |
| [Wasm Micro Runtime](https://github.com/bytecodealliance/wasm-micro-runtime) | Embedded runtimes. |
| [Component Model](https://github.com/WebAssembly/component-model) | Typed cross-language composition and canonical ABI. |
| [Bringing the Web up to Speed with WebAssembly](https://doi.org/10.1145/3062341.3062363) | Foundational design paper. |

These are research entry points, not claims that every implementation has been inspected or reproduced. Pin versions and read primary sources before relying on specific results.

## 2. Investigation possibility landscape

| Territory | Generative question |
|---|---|
| Sandbox | Why can a Wasm module access its linear memory but not arbitrary host memory, and what changes when the host exposes imports? |
| Compilation | How does a stack-machine Wasm instruction become register-based native code? |
| Composition | How can independently compiled Rust and JavaScript-facing components exchange strings without agreeing on internal heap layout? |
| Portability | Why might a module run in Wasmtime but fail in a browser despite both implementing Wasm? |
| Performance | When does crossing the host-module boundary cost more than the computation inside it? |
| Systems | Can a small Wasm runtime execute a useful application on a constrained embedded target? |

## 3. First discriminating experiment

### Browser C compiler and hook playground

[Runnable source](index.html) · [Demonstration instructions and evidence](README.md). First establish that edited C compiles in a browser worker using real Clang/LLD, produces valid Wasm, and invokes explicit JS hooks while exposing linear memory. Compare changed source with changed runtime inputs to distinguish compilation from execution. The playground includes a real compiler self-test. Browser/CDN execution is not yet verified in this environment.

### Subsequent experiment

Compile one parser to Wasm and native code, inspect emitted WAT, run identical inputs in two runtimes and test invalid memory access and host import failures. Compare startup, boundary calls and throughput separately.

## 4. How to extend this research

Start from existing functioning implementations and concrete phenomena. Follow [Operational2](https://github.com/JadanPoll/FKEN.REA_CaseStudies/blob/main/Operational2.md), [Operational2B](https://github.com/JadanPoll/FKEN.REA_CaseStudies/blob/main/Operational2B.md) and [Operation2Bminor](https://github.com/JadanPoll/FKEN.REA_CaseStudies/blob/main/Operation2Bminor.md). Record evidence, assumptions, failed alternatives and reproducible artifacts. Questions should be recognizable as belonging to this project, non-obvious and curiosity-generating; do not turn the survey into a generic topic inventory. No experiments have been executed as part of this initial survey.

## 5. Graphics and GPU computation

[Runnable simulation laboratory](Graphics/Simulation.html) · [mechanism, research and evidence](Graphics/Research.md). Compare JavaScript, C/WASM, WebGL2 fragment-based computation and WebGPU compute on identical inputs. Keep the existing browser C compiler as its own experiment.

### Discover the competence landscape through interview questions

Interview banks, practitioner interview reports, course projects and engineering job requirements reveal which capabilities matter in practice. Use them as retrieval directions, not a rote curriculum or proof of employer expectations. Cross-check against source code, specifications, runnable examples and actual failure cases. Transform question → underlying capability → nontrivial applied project with observable success/failure. Reject trivia and generic questions that fail Operational2's domain recognizability, intellectual tension and curiosity payload tests.

| Entry point | Project-generating territory |
|---|---|
| [Graphics interview questions](https://github.com/CanReader/graphics-interview-questions) | Pipeline stages, coordinate systems, shading, memory, profiling, render architecture. |
| [Practitioner graphics interview report](https://erkaman.github.io/posts/junior_graphics_programmer_interview.html) | Graphics mathematics, performance, implementing a software rasterizer. |
| [WebGL2/GLSL primer](https://github.com/GregStanton/webgl2-glsl-primer) | Question-driven shader and pipeline experiments. |
| [Official WebGPU samples](https://webgpu.github.io/webgpu-samples/) · [Game of Life codelab](https://codelabs.developers.google.com/your-first-webgpu-app) | Actual compute and rendering, ping-pong state, workgroup dispatch. |
| [WebGPU Fundamentals](https://webgpufundamentals.org/webgpu/lessons/) · [Three.js examples](https://threejs.org/examples/) | Raw API versus abstraction, pipelines, lighting, geometry, GPU resources. |

| Capability | Applied question |
|---|---|
| Memory ownership and synchronization | Can a million-cell simulation evolve and render without reading its state back to the CPU? |
| Fragment vs compute execution | How can WebGL implement a stencil computation without compute shaders, and what makes WebGPU's buffer model different? |
| Rendering pipeline | Can a software rasterizer written in C/WASM match a small WebGL renderer on clipping, depth and interpolation? |
| Draw-call overhead | Can a scene containing 100,000 moving objects be rendered without one draw call per object? |
| Numerical and memory performance | Does a WASM SIMD or GPU kernel win after including upload, completion and readback, rather than timing only arithmetic? |
| Three.js abstraction | Which resource lifetimes, passes and draw calls are hidden by a Three.js scene, and when does accessing the lower-level API matter? |
