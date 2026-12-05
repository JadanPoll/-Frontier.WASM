# Frontier.WASM

## GPU simulation laboratory

[Open WebGL2 / WebGPU / WASM lab](https://raw.githack.com/JadanPoll/-Frontier.WASM/refs/heads/main/Graphics/Simulation.html) · [Research and evidence](Graphics/Research.md). The same evolving cellular automaton runs in four explicit backends with exact state tests and separated compute/readback/display timings. No automatic fallback.

## C → WebAssembly → browser

[Open the browser playground](https://raw.githack.com/JadanPoll/-Frontier.WASM/refs/heads/main/index.html) (external HTML preview; GitHub Pages is not enabled). Alternatively serve this repository with any static HTTP server, e.g. `python3 -m http.server 8000`, then open `http://localhost:8000/`. No backend compiler, npm install, build step or source upload is required. First compile fetches the pinned compiler assets from jsDelivr.

[Research landscape](Research.md) · [Single-file implementation](index.html)

### Demonstration

1. Compile & run the default C source. For n=4 and bias=3, the result must be **86**, hooks must report 9, 25, 50, 86, and the exported memory array must contain those values.
2. Change n=3 and bias=1; Run again without compiling. The result must be **14**. Each execution instantiates the same compiled module afresh.
3. Restore n=4 and bias=3. Replace `total += x * x;` with `total += x * 3;` and compile. Result **54** proves that edited C is actually compiled.
4. Introduce malformed C. Diagnostics must report a compiler failure; old code must not be presented as the new build.
5. Use Self-test to execute the four above checks with the actual compiler and runtime. To probe the execution boundary manually, replace run's body with `for (;;) {}`; compile and run; execution should be stopped after five seconds. Stop / reset terminates the worker immediately.

### Mechanism

```
C editor
  → worker: real YoWASP Clang/LLD (itself Wasm)
  → input.c in virtual filesystem → output.wasm bytes
  → WebAssembly.validate / compile / instantiate
  → C run(n) export called from JS
       → host.read(i) imported from JS
       → host.emit(i, value) imported from JS
       → C array read via exported memory and pointer/length
  → observable result, trace, ABI and downloadable module
```

The compiler API follows the [YoWASP browser toolchain](https://yowasp.org/) and the pinned 21.1.4-3 [commands.clang usage](https://dev.to/avinashkori/how-i-run-clang-and-the-real-go-compiler-entirely-in-the-browser-1akb). The original [FPGA CXXRTL counter](https://github.com/JadanPoll/Frontier.FPGAS_and_ASICs/blob/main/Tools/Yosys.CXXRTL/Standalone_Counter.html) supplies the bare-metal linker/exports pattern; the [FPGA production worker](https://github.com/JadanPoll/Frontier.FPGAS_and_ASICs/blob/main/PRODUCTION_GRADE/index.html) supplies the isolated worker and diagnostic pattern; [VizInteract](https://github.com/JadanPoll/Research.makerchip_vizinteract) motivates explicit event-driven interaction and avoiding hidden source rebuilds.

No permissive dummy import proxy: unknown imports fail visibly. The demo uses bare-metal C, not a hosted POSIX program. Only the two named functions are provided; C runtime, files, stdio and WASI are future extensions. The module's maximum memory is 16 MiB, and host hooks are bounded. Worker isolation is a responsiveness measure, not a general hostile-code security boundary. The compiler download is large and can be affected by mobile memory, network and CDN policy. Compilation and execution have separate timeouts.

### Evidence status

The exact example source and linker flags were compiled with local native Clang targeting wasm32 and instantiated in Node.js; actual imports/exports, return 86, trace and memory [9,25,50,86] were observed. The browser integration uses the cited upstream API, but this environment cannot reach the compiler CDN (DNS blocked), so the browser compiler's actual cold/warm end-to-end behavior remains to be tested. The browser self-test provides the direct certificate when run; there is no precompiled result or synthetic execution fallback.
