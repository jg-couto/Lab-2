; ============================================================
; Codigo Assembly x86-64 (NASM) gerado pelo Mini-Pascal Compiler
; Programa: Factor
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
str_1: db " ", 0
str_0: db "Uso: factor <numero>", 0

section .bss
mp_argc_raw: resq 1
mp_argv_raw: resq 1
mp_argc: resq 1
mp_argv: resq 1
n: resq 1
d: resq 1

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
    je .L0
    lea rdi, [str_0]
    call print_str
    call print_newline
    jmp .L1
.L0:
    mov rax, 0
    mov rcx, rax
    mov rax, [mp_argv]
    mov rax, [rax + rcx*8]
    mov rdi, rax
    call atoll
    mov [n], rax
    mov rax, 2
    mov [d], rax
.L2:
    mov rax, [n]
    push rax
    mov rax, 1
    pop rcx
    cmp rcx, rax
    setg al
    movzx rax, al
    cmp rax, 0
    je .L3
.L4:
    mov rax, [n]
    push rax
    mov rax, [d]
    mov rbx, rax
    pop rax
    cqo
    idiv rbx
    mov rax, rdx
    push rax
    mov rax, 0
    pop rcx
    cmp rcx, rax
    sete al
    movzx rax, al
    cmp rax, 0
    je .L5
    mov rax, [d]
    mov rdi, rax
    call print_int
    lea rdi, [str_1]
    call print_str
    mov rax, [n]
    push rax
    mov rax, [d]
    mov rbx, rax
    pop rax
    cqo
    idiv rbx
    mov [n], rax
    jmp .L4
.L5:
    mov rax, [d]
    push rax
    mov rax, 1
    pop rcx
    add rcx, rax
    mov rax, rcx
    mov [d], rax
    jmp .L2
.L3:
    lea rdi, [str_2]
    call print_str
    call print_newline
.L1:
    xor edi, edi
    call exit


section .note.GNU-stack noalloc noexec nowrite progbits
