global ft_strcmp

section .text

ft_strcmp:
    .loop:
        mov al, byte [rdi] ; Load the current byte from s1 into al
        mov bl, byte [rsi] ; Load the current byte from s2 into bl
        cmp al, bl         ; Compare the bytes
        jne .not_equal     ; If they are not equal, jump to not_equal
        test al, al        ; Check if we reached the end of the string (null terminator)
        jz .equal          ; If it's null, the strings are equal
        inc rdi             ; Move to the next byte in s1
        inc rsi             ; Move to the next byte in s2
        jmp .loop           ; Repeat the loop
    .not_equal:
        movzx rax, al      ; Move the value of al into rax with zero extension
        movzx rbx, bl      ; Move the value of bl into rbx with zero extension
        sub rax, rbx       ; Subtract bl from al to get the difference
        ret                 ; Return the difference in rax
    .equal:
        xor rax, rax       ; Set rax to 0 for equal strings
        ret                 ; Return 0 for equal strings
