global ft_strlen

section .text

ft_strlen:
    xor rax, rax        ; Clear rax to use as a counter
    .loop:
        cmp byte [rdi + rax], 0 ; Compare the current byte with null
        je .done           ; If it's null, we're done
        inc rax            ; Increment the counter
        jmp .loop          ; Repeat the loop
    .done:
    ret                 ; Return the length in rax
