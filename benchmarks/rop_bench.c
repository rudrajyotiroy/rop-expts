#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>

#define OUTER_ITER 1000000
#define GADGETS_PER_ITER 10

uint64_t saved_rsp;
extern void g0(), g1(), g2(), g3(), g4(), g5(), g6(), g7(), g8(), g9();
uint64_t rop_stack[GADGETS_PER_ITER + 1];

double get_time() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

int main() {
    rop_stack[0] = (uint64_t)g0;
    rop_stack[1] = (uint64_t)g1;
    rop_stack[2] = (uint64_t)g2;
    rop_stack[3] = (uint64_t)g3;
    rop_stack[4] = (uint64_t)g4;
    rop_stack[5] = (uint64_t)g5;
    rop_stack[6] = (uint64_t)g6;
    rop_stack[7] = (uint64_t)g7;
    rop_stack[8] = (uint64_t)g8;
    rop_stack[9] = (uint64_t)g9;

    printf("Benchmarking ROP overhead with diverse gadgets (%d gadgets per iteration, %d iterations)...\n", GADGETS_PER_ITER, OUTER_ITER);

    double start = get_time();
    for (int i = 0; i < OUTER_ITER; i++) {
        asm volatile(
            "lea 1f(%%rip), %%rax\n\t"
            "mov %%rax, %2\n\t"
            "mov %%rsp, %0\n\t"
            "mov %1, %%rsp\n\t"
            "ret\n\t"
            "1:\n\t"
            "mov %0, %%rsp\n\t"
            : "=m"(saved_rsp)
            : "r"(rop_stack), "m"(rop_stack[10])
            : "rax", "memory"
        );
    }
    double end = get_time();

    printf("ROP time: %f seconds\n", end - start);
    printf("Time per gadget: %f nanoseconds\n", (end - start) * 1e9 / (OUTER_ITER * GADGETS_PER_ITER));

    return 0;
}
