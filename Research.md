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
