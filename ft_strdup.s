global ft_strdup
extern malloc
extern ft_strcpy

section .text

ft_strdup:
    ; Save the original string pointer
    mov rsi, rdi        ; Move input string pointer to rsi (preserve it)
    xor rcx, rcx        ; Clear rcx to use as a counter

    .length_loop:
        cmp byte [rsi + rcx], 0 ; Check for null terminator
        je .length_done          ; If found, we are done
        inc rcx                   ; Increment the counter
        jmp .length_loop          ; Repeat the loop

    .length_done:
    inc rcx                   ; Include space for null terminator

    ; Allocate memory for the new string
    mov rdi, rcx              ; Set rdi to the length (for malloc)
    call malloc                ; Call malloc to allocate memory
    test rax, rax             ; Check if malloc succeeded
    jz .malloc_failed         ; If it failed, jump to error handling

    ; Copy the string to the newly allocated memory
    ; rsi still has the original string pointer
    ; rax has the newly allocated memory
    mov rdi, rax              ; Set rdi to destination (newly allocated memory)
    call ft_strcpy            ; ft_strcpy(dest=rdi, src=rsi)

    ret                       ; Return the pointer to the duplicated string
.malloc_failed:
    mov rax, 0                ; Return NULL on malloc failure
    ret
