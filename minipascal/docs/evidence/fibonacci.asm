; ============================================================
; Codigo Assembly x86-64 (NASM) gerado pelo Mini-Pascal Compiler
; Programa: Fibonacci
; ============================================================

default rel

extern printf
extern exit
extern atoll

section .data
fmt_int: db "%lld", 0
fmt_newline: db 10, 0
fmt_str: db "%s", 0
str_0: db "Uso: fibonacci <n>", 0

section .bss
mp_argc_raw: resq 1
mp_argv_raw: resq 1
mp_argc: resq 1
mp_argv: resq 1
n: resq 1
a: resq 1
b: resq 1
i: resq 1
tmp: resq 1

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
    mov rax, 0
    mov [a], rax
    mov rax, 1
    mov [b], rax
    mov rax, [n]
    push rax
    mov rax, 0
    pop rcx
    cmp rcx, rax
    sete al
    movzx rax, al
    cmp rax, 0
    je .L2
    mov rax, [a]
    mov rdi, rax
    call print_int
    call print_newline
    jmp .L3
.L2:
    mov rax, 1
    mov [i], rax
.L4:
    mov rax, [i]
    push rax
    mov rax, [n]
    pop rcx
    cmp rcx, rax
    setl al
    movzx rax, al
    cmp rax, 0
    je .L5
    mov rax, [a]
    push rax
    mov rax, [b]
    pop rcx
    add rcx, rax
    mov rax, rcx
    mov [tmp], rax
    mov rax, [b]
    mov [a], rax
    mov rax, [tmp]
    mov [b], rax
    mov rax, [i]
    push rax
    mov rax, 1
    pop rcx
    add rcx, rax
    mov rax, rcx
    mov [i], rax
    jmp .L4
.L5:
    mov rax, [b]
    mov rdi, rax
    call print_int
    call print_newline
.L3:
.L1:
    xor edi, edi
    call exit


section .note.GNU-stack noalloc noexec nowrite progbits
