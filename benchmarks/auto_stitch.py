import angr
import angrop

# Load our custom library
p = angr.Project("benchmarks/libgadget.so", auto_load_libs=False)
rop = p.analyses.ROP()
rop.find_gadgets_single_threaded()

print(f"Found {len(rop.rop_gadgets)} gadgets")

# Try to set rax=0x1337 and rbx=0x42 using gadgets
chain = rop.set_regs(rax=0x1337, rbx=0x42)
print("Stitched Chain for set_regs(rax=0x1337, rbx=0x42):")
print(chain.payload_str())

# Demonstrate a more complex stitch if possible
# (This library is small, so we might only have set_regs)
