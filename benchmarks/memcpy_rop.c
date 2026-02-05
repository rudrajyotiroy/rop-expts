#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <dlfcn.h>
#include <link.h>
#include <time.h>
#include <sys/mman.h>

#define SIZE 1024
#define ITERATIONS 100

/*
 * Gadget Offsets for libcrypto.so.3 (OpenSSL 3.0.13 30 Jan 2024)
 * These offsets are for the version found in the experimental environment.
 */
#define OFF_POP_RDI      0x197383
#define OFF_LOAD_RAX_RDI 0x0e3b94
#define OFF_STORE_RAX_RDI 0x1f59e3

uint64_t libcrypto_base = 0;

static int callback(struct dl_phdr_info *info, size_t size, void *data) {
    if (strstr(info->dlpi_name, "libcrypto.so.3")) {
        libcrypto_base = info->dlpi_addr;
        return 1;
    }
    return 0;
}

double get_time() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

int main() {
    dlopen("libcrypto.so.3", RTLD_NOW);
    dl_iterate_phdr(callback, NULL);
    if (libcrypto_base == 0) return 1;

    uint64_t *src = mmap(NULL, SIZE * 8, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    uint64_t *dst = mmap(NULL, SIZE * 8, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    for (int i = 0; i < SIZE; i++) src[i] = i;

    size_t slots_per_iter = 6;
    size_t rop_stack_size = (SIZE * slots_per_iter + 10) * 8;
    uint64_t *rop_stack = mmap(NULL, rop_stack_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    uint64_t pop_rdi = libcrypto_base + OFF_POP_RDI;
    uint64_t load_rax = libcrypto_base + OFF_LOAD_RAX_RDI;
    uint64_t store_rax = libcrypto_base + OFF_STORE_RAX_RDI;

    int k = 0;
    for (int i = 0; i < SIZE; i++) {
        rop_stack[k++] = pop_rdi;
        rop_stack[k++] = (uint64_t)&src[i];
        rop_stack[k++] = load_rax;
        rop_stack[k++] = pop_rdi;
        rop_stack[k++] = (uint64_t)&dst[i];
        rop_stack[k++] = store_rax;
    }

    void *ret_point;
    asm volatile("lea 1f(%%rip), %0" : "=r"(ret_point));
    rop_stack[k++] = (uint64_t)ret_point;

    uint64_t saved_rsp;
    double start = get_time();
    for (int j = 0; j < ITERATIONS; j++) {
        asm volatile(
            "mov %%rsp, %0\n\t"
            "mov %1, %%rsp\n\t"
            "ret\n\t"
            "1:\n\t"
            "mov %0, %%rsp\n\t"
            : "=m"(saved_rsp)
            : "r"(rop_stack)
            : "rax", "rcx", "rdx", "rdi", "rsi", "memory"
        );
    }
    double end = get_time();

    printf("ROP Memcpy Performance:\n");
    printf("  Total time: %f seconds for %d iterations\n", end - start, ITERATIONS);
    printf("  Time per kernel call: %f microseconds\n", (end - start) * 1e6 / ITERATIONS);
    printf("  Time per 8-byte move: %f nanoseconds\n", (end - start) * 1e9 / (ITERATIONS * SIZE));
    printf("  Final result: dst[SIZE-1] = %lu\n", dst[SIZE-1]);

    return 0;
}
