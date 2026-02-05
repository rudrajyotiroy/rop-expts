# ROP Performance Evaluation Report

## Objective
The goal of this experiment was to quantify the performance degradation when implementing real-world high-performance computational kernels using Return-Oriented Programming (ROP) gadgets extracted from a large, high-performance library.

## Setup
- **Program A (Gadget Source)**: `libcrypto.so.3` (OpenSSL), containing ~137,000 unique gadgets.
- **Program B (Computational Kernels)**:
    - **Kernel 1: Vector Sum (Integer 32-bit)**: A fundamental reduction operation used in data analytics and HPC.
    - **Kernel 2: Memory Copy (Data Movement)**: The most common data processing task in any high-performance system.
- **Execution Environment**: x86_64 system.
- **Baseline**: Native C implementation compiled with `gcc -O3 -march=native`.

## Methodology
1. **Gadget Discovery**: Used `ROPgadget` to identify arithmetic and memory access gadgets in `libcrypto.so.3`.
2. **Native Benchmarking**: Measured the time per element/move for optimized native implementations.
3. **ROP Stitching**: Constructed ROP chains for the core loops of both kernels.
4. **Harness Development**: Created a C harness that performs a stack pivot to the ROP chain and measures execution time over multiple iterations.

## Results

### Experiment 1: Vector Sum (1024 elements)
| Implementation | Time per Element | Slowdown |
|----------------|------------------|----------|
| Native (O3)    | 0.071 ns         | 1x       |
| ROP            | 13.527 ns        | **~190x**|

### Experiment 2: Memory Copy (8192 bytes)
| Implementation | Time per 8-byte move | Slowdown |
|----------------|----------------------|----------|
| Native (O3)    | 0.119 ns             | 1x       |
| ROP            | 11.079 ns            | **~93x** |

## Analysis
- **Overhead Sources**: The primary source of degradation is the `ret` instruction overhead and the constant stack popping. Every functional instruction in ROP (e.g., `add`, `xor`, `mov`) requires at least one `ret`, which significantly disrupts modern CPU pipelines compared to tight, contiguous native loops.
- **Vectorization Gap**: Native implementations for both kernels were highly optimized by the compiler using SIMD instructions (e.g., `vpaddd` for Vector Sum). ROP implementations are restricted to scalar gadgets found in the library, losing the 4x-16x speedup provided by vectorization.
- **Cache Locality**: ROP chains are significantly larger than equivalent native machine code (e.g., 6 slots = 48 bytes per simple iteration), leading to higher instruction cache pressure.

## Conclusion
Implementing high-performance functionality using ROP gadgets from Program A results in a **100x to 200x performance penalty**. This confirms that while ROP is Turing-complete and capable of performing any computation, its use for high-performance malicious tasks (like cryptomining or large-scale data processing) is severely hampered by hardware architectural overheads.
