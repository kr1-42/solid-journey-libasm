global ft_read
extern __errno_location

section .text

ft_read:
    mov rax, 0          ; syscall number for sys_read
    syscall             ; call the kernel
    cmp rax, 0          ; check if error (negative return)
    js .error           ; jump if signed (error)
    ret                 ; return to caller

.error:
    push rax            ; save error code
    call __errno_location ; rax now points to errno
    pop rcx              ; restore error code to rcx
    neg rcx              ; convert to positive errno
    mov [rax], rcx      ; store errno at the pointer
    mov rax, -1         ; return -1
    ret
