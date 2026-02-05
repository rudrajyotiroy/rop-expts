import angr
import angrop
import sys
import os

def find_gadgets(binary_path):
    print(f"Analyzing {binary_path}...")
    p = angr.Project(binary_path, auto_load_libs=False)
    rop = p.analyses.ROP()
    # Fast mode for large binaries
    rop.find_gadgets_single_threaded(fast_mode=True)

    print("\n--- Required Gadgets for Benchmarks ---")

    # 1. pop rdi ; ret
    try:
        chain = rop.set_regs(rdi=0x1337)
        print(f"POP RDI: Found (Chain length {len(chain.payload_str())/8} slots)")
        # Ideally print the address of the specific gadget here if possible
    except:
        print("POP RDI: NOT FOUND")

    # 2. pop rcx ; ret
    try:
        chain = rop.set_regs(rcx=0x1337)
        print(f"POP RCX: Found")
    except:
        print("POP RCX: NOT FOUND")

    # We manually look for the specific ones if angrop's semantic search is too limited
    print("\nManual search for specific complex gadgets:")
    for g in rop.rop_gadgets:
        s = str(g).lower()
        # mov rax, qword ptr [rdi] ; xor edi, edi ; ret
        if "mov rax, qword ptr [rdi]" in s and "xor edi, edi" in s:
            print(f"LOAD_RAX_RDI: {hex(g.addr)} ({g})")
        # mov qword ptr [rdi], rax ; xor eax, eax ; xor edi, edi ; ret
        if "mov qword ptr [rdi], rax" in s and "xor eax, eax" in s:
            print(f"STORE_RAX_RDI: {hex(g.addr)} ({g})")
        # add dword ptr [rcx], eax ; ret
        if "add dword ptr [rcx], eax" in s:
            print(f"ADD_RCX_EAX: {hex(g.addr)} ({g})")

if __name__ == "__main__":
    path = "/usr/lib/x86_64-linux-gnu/libcrypto.so.3"
    if len(sys.argv) > 1:
        path = sys.argv[1]
    find_gadgets(path)
