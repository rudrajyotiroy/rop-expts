#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>

#define ITER 10000
#define GADGETS_PER_ITER 1000

extern void p_rax(), p_rbx(), add_rax_rbx(), ret_g();

uint64_t saved_rsp;
uint64_t rop_stack[GADGETS_PER_ITER + 1];

double get_time() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

int main() {
    int i = 0;
    // Construct a more complex ROP chain simulating real work
    // (pop rax, val, pop rbx, val, add rax rbx) x 200 = 1000 gadgets
    while (i < GADGETS_PER_ITER - 5) {
        rop_stack[i++] = (uint64_t)p_rax;
        rop_stack[i++] = 0x1234;         // value for rax
        rop_stack[i++] = (uint64_t)p_rbx;
        rop_stack[i++] = 0x5678;         // value for rbx
        rop_stack[i++] = (uint64_t)add_rax_rbx;
    }
    while (i < GADGETS_PER_ITER) {
        rop_stack[i++] = (uint64_t)ret_g;
    }

    printf("Benchmarking Complex ROP Chain (%d gadgets, %d iterations)...\n", GADGETS_PER_ITER, ITER);

    double start = get_time();
    for (int j = 0; j < ITER; j++) {
        asm volatile(
            "lea 1f(%%rip), %%rax\n\t"
            "mov %%rax, %2\n\t"
            "mov %%rsp, %0\n\t"
            "mov %1, %%rsp\n\t"
            "ret\n\t"
            "1:\n\t"
            "mov %0, %%rsp\n\t"
            : "=m"(saved_rsp)
            : "r"(rop_stack), "m"(rop_stack[GADGETS_PER_ITER])
            : "rax", "memory"
        );
    }
    double end = get_time();

    printf("ROP time: %f seconds\n", end - start);
    printf("Time per gadget (with data): %f nanoseconds\n", (end - start) * 1e9 / (ITER * GADGETS_PER_ITER));

    return 0;
}
