.section .text
.global g0, g1, g2, g3, g4, g5, g6, g7, g8, g9
g0: ret
g1: ret
g2: ret
g3: ret
g4: ret
g5: ret
g6: ret
g7: ret
g8: ret
g9: ret

.global p_rax, p_rbx, add_rax_rbx, ret_g
p_rax: pop %rax; ret
p_rbx: pop %rbx; ret
add_rax_rbx: add %rbx, %rax; ret
ret_g: ret
