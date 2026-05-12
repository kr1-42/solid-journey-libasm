global ft_strcpy

section .text

ft_strcpy:
    mov rax, rdi        ; Save the destination pointer in rax
    .loop:
        mov dl, byte [rsi] ; Load the current byte from source into bl
        mov byte [rdi], dl  ; Store the byte into destination
        inc rsi             ; Move to the next byte in source
        inc rdi             ; Move to the next byte in destination
        test dl, dl         ; Check if the byte is null
        jnz .loop           ; If it's not null, continue copying
    ret                 ; Return the original destination pointer in rax
