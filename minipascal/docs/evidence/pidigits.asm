; ============================================================
; Codigo Assembly x86-64 (NASM) gerado pelo Mini-Pascal Compiler
; Programa: PiDigits
; ============================================================

default rel

extern printf
extern exit
extern atoll

section .data
fmt_int: db "%lld", 0
fmt_newline: db 10, 0
fmt_str: db "%s", 0
str_2: db "", 0
str_1: db "3.", 0
str_0: db "Uso: pidigits <n_digitos>", 0

section .bss
mp_argc_raw: resq 1
mp_argv_raw: resq 1
mp_argc: resq 1
mp_argv: resq 1
n: resq 1
scale: resq 1
i: resq 1
digit: resq 1
divisor: resq 1
pi_scaled: resq 1
arctan5: resq 1
arctan239: resq 1

section .text
global main

print_int:
    mov rsi, rdi
    lea rdi, [fmt_int]
    xor eax, eax
    call printf
    ret

print_newline:
    lea rdi, [fmt_newline]
    xor eax, eax
    call printf
    ret

print_str:
    mov rsi, rdi
    lea rdi, [fmt_str]
    xor eax, eax
    call printf
    ret

func_arctan_term:
    push rbp
    mov rbp, rsp
    sub rsp, 80
    mov [rbp-8], rdi
    mov [rbp-16], rsi
    mov rax, [rbp-8]
    push rax
    mov rax, [rbp-8]
    pop rcx
    imul rcx, rax
    mov rax, rcx
    mov [rbp-48], rax
    mov rax, [rbp-16]
    push rax
    mov rax, [rbp-8]
    mov rbx, rax
    pop rax
    cqo
    idiv rbx
    mov [rbp-40], rax
    mov rax, [rbp-40]
    mov [rbp-80], rax
    mov rax, 0
    push rax
    mov rax, 1
    pop rcx
    sub rcx, rax
    mov rax, rcx
    mov [rbp-72], rax
    mov rax, 1
    mov [rbp-56], rax
.L0:
    mov rax, [rbp-40]
    push rax
    mov rax, 0
    pop rcx
    cmp rcx, rax
    setg al
    movzx rax, al
    cmp rax, 0
    je .L1
    mov rax, [rbp-40]
    push rax
    mov rax, [rbp-48]
    mov rbx, rax
    pop rax
    cqo
    idiv rbx
    mov [rbp-40], rax
    mov rax, 2
    push rax
    mov rax, [rbp-56]
    pop rcx
    imul rcx, rax
    mov rax, rcx
    push rax
    mov rax, 1
    pop rcx
    add rcx, rax
    mov rax, rcx
    mov [rbp-64], rax
    mov rax, [rbp-40]
    push rax
    mov rax, [rbp-64]
    mov rbx, rax
    pop rax
    cqo
    idiv rbx
    mov [rbp-32], rax
    mov rax, [rbp-80]
    push rax
    mov rax, [rbp-72]
    push rax
    mov rax, [rbp-32]
    pop rcx
    imul rcx, rax
    mov rax, rcx
    pop rcx
    add rcx, rax
    mov rax, rcx
    mov [rbp-80], rax
    mov rax, 0
    push rax
    mov rax, [rbp-72]
    pop rcx
    sub rcx, rax
    mov rax, rcx
    mov [rbp-72], rax
    mov rax, [rbp-56]
    push rax
    mov rax, 1
    pop rcx
    add rcx, rax
    mov rax, rcx
    mov [rbp-56], rax
    jmp .L0
.L1:
    mov rax, [rbp-80]
    mov [rbp-24], rax
    mov rax, [rbp-24]
    mov rsp, rbp
    pop rbp
    ret

main:
    push rbp
    mov rbp, rsp
    sub rsp, 16
    mov [mp_argc_raw], rdi
    mov [mp_argv_raw], rsi
    mov rax, [mp_argc_raw]
    dec rax
    mov [mp_argc], rax
    mov rax, [mp_argv_raw]
    add rax, 8
    mov [mp_argv], rax
    mov rax, [mp_argc]
    push rax
    mov rax, 1
    pop rcx
    cmp rcx, rax
    setl al
    movzx rax, al
    cmp rax, 0
    je .L2
    lea rdi, [str_0]
    call print_str
    call print_newline
    jmp .L3
.L2:
    mov rax, 0
    mov rcx, rax
    mov rax, [mp_argv]
    mov rax, [rax + rcx*8]
    mov rdi, rax
    call atoll
    mov [n], rax
    mov rax, [n]
    push rax
    mov rax, 12
    pop rcx
    cmp rcx, rax
    setg al
    movzx rax, al
    cmp rax, 0
    je .L4
    mov rax, 12
    mov [n], rax
    jmp .L5
.L4:
.L5:
    mov rax, 1
    mov [scale], rax
    mov rax, 0
    mov [i], rax
.L6:
    mov rax, [i]
    push rax
    mov rax, [n]
    push rax
    mov rax, 4
    pop rcx
    add rcx, rax
    mov rax, rcx
    pop rcx
    cmp rcx, rax
    setl al
    movzx rax, al
    cmp rax, 0
    je .L7
    mov rax, [scale]
    push rax
    mov rax, 10
    pop rcx
    imul rcx, rax
    mov rax, rcx
    mov [scale], rax
    mov rax, [i]
    push rax
    mov rax, 1
    pop rcx
    add rcx, rax
    mov rax, rcx
    mov [i], rax
    jmp .L6
.L7:
    mov rax, [scale]
    push rax
    mov rax, 5
    push rax
    pop rdi
    pop rsi
    call func_arctan_term
    mov [arctan5], rax
    mov rax, [scale]
    push rax
    mov rax, 239
    push rax
    pop rdi
    pop rsi
    call func_arctan_term
    mov [arctan239], rax
    mov rax, 16
    push rax
    mov rax, [arctan5]
    pop rcx
    imul rcx, rax
    mov rax, rcx
    push rax
    mov rax, 4
    push rax
    mov rax, [arctan239]
    pop rcx
    imul rcx, rax
    mov rax, rcx
    pop rcx
    sub rcx, rax
    mov rax, rcx
    mov [pi_scaled], rax
    lea rdi, [str_1]
    call print_str
    mov rax, [scale]
    push rax
    mov rax, 10
    mov rbx, rax
    pop rax
    cqo
    idiv rbx
    mov [divisor], rax
    mov rax, [pi_scaled]
    push rax
    mov rax, [scale]
    mov rbx, rax
    pop rax
    cqo
    idiv rbx
    mov rax, rdx
    mov [pi_scaled], rax
    mov rax, [pi_scaled]
    push rax
    mov rax, 0
    pop rcx
    cmp rcx, rax
    setl al
    movzx rax, al
    cmp rax, 0
    je .L8
    mov rax, [pi_scaled]
    push rax
    mov rax, [scale]
    pop rcx
    add rcx, rax
    mov rax, rcx
    mov [pi_scaled], rax
    jmp .L9
.L8:
.L9:
    mov rax, 0
    mov [i], rax
.L10:
    mov rax, [i]
    push rax
    mov rax, [n]
    pop rcx
    cmp rcx, rax
    setl al
    movzx rax, al
    cmp rax, 0
    je .L11
    mov rax, [pi_scaled]
    push rax
    mov rax, [divisor]
    mov rbx, rax
    pop rax
    cqo
    idiv rbx
    mov [digit], rax
    mov rax, [digit]
    mov rdi, rax
    call print_int
    mov rax, [pi_scaled]
    push rax
    mov rax, [divisor]
    mov rbx, rax
    pop rax
    cqo
    idiv rbx
    mov rax, rdx
    mov [pi_scaled], rax
    mov rax, [divisor]
    push rax
    mov rax, 10
    mov rbx, rax
    pop rax
    cqo
    idiv rbx
    mov [divisor], rax
    mov rax, [i]
    push rax
    mov rax, 1
    pop rcx
    add rcx, rax
    mov rax, rcx
    mov [i], rax
    jmp .L10
.L11:
    lea rdi, [str_2]
    call print_str
    call print_newline
.L3:
    xor edi, edi
    call exit


section .note.GNU-stack noalloc noexec nowrite progbits
