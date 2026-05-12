global ft_strdup
extern malloc
extern ft_strcpy

section .text

ft_strdup:
    push rsi                ; Save rsi and align stack (misaligned 8 → 0 mod 16)
    mov rsi, rdi            ; Move input string pointer to rsi (preserve it)
    xor rcx, rcx            ; Clear rcx to use as a counter

    .length_loop:
        cmp byte [rsi + rcx], 0 ; Check for null terminator
        je .length_done          ; If found, we are done
        inc rcx                   ; Increment the counter
        jmp .length_loop          ; Repeat the loop

    .length_done:
    inc rcx                   ; Include space for null terminator

    ; Allocate memory for the new string
    mov rdi, rcx              ; Set rdi to the length (for malloc)
    call malloc                ; Call malloc to allocate memory (stack is aligned)
    test rax, rax             ; Check if malloc succeeded
    jz .malloc_failed         ; If it failed, jump to error handling

    ; Copy the string to the newly allocated memory
    mov rdi, rax              ; Set rdi to destination (newly allocated memory)
    pop rsi                   ; Restore rsi (original string pointer)
    sub rsp, 8                ; Align stack again before next call (0 → 8, need to go to 0)
    call ft_strcpy            ; ft_strcpy(dest=rdi, src=rsi)
    add rsp, 8                ; Clean up alignment

    ret                       ; Return the pointer to the duplicated string
.malloc_failed:
    pop rsi                   ; Clean up stack
    xor rax, rax              ; Return NULL on malloc failure
    ret
