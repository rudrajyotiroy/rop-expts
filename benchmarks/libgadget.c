#include <stdio.h>

void gadget_source_1() {
    asm volatile("pop %rax; ret");
}

void gadget_source_2() {
    asm volatile("pop %rbx; ret");
}

void gadget_source_3() {
    asm volatile("add %rbx, %rax; ret");
}

void gadget_source_4() {
    asm volatile("ret");
}
