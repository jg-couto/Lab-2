; ============================================================
; Codigo Assembly x86-64 (NASM) gerado pelo Mini-Pascal Compiler
; Programa: RecursionTest
; ============================================================

default rel

extern printf
extern exit
extern atoll

section .data
fmt_int: db "%lld", 0
fmt_newline: db 10, 0
fmt_str: db "%s", 0

section .bss
mp_argc_raw: resq 1
mp_argv_raw: resq 1
mp_argc: resq 1
mp_argv: resq 1
n: resq 1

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

func_fat:
    push rbp
    mov rbp, rsp
    sub rsp, 16
    mov [rbp-8], rdi
    mov rax, [rbp-8]
    push rax
    mov rax, 1
    pop rcx
    cmp rcx, rax
    setle al
    movzx rax, al
    cmp rax, 0
    je .L0
    mov rax, 1
    mov [rbp-16], rax
    jmp .L1
.L0:
    mov rax, [rbp-8]
    push rax
    mov rax, [rbp-8]
    push rax
    mov rax, 1
    pop rcx
    sub rcx, rax
    mov rax, rcx
    push rax
    pop rdi
    call func_fat
    pop rcx
    imul rcx, rax
    mov rax, rcx
    mov [rbp-16], rax
.L1:
    mov rax, [rbp-16]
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
    mov rax, 5
    mov [n], rax
    jmp .L3
.L2:
    mov rax, 0
    mov rcx, rax
    mov rax, [mp_argv]
    mov rax, [rax + rcx*8]
    mov rdi, rax
    call atoll
    mov [n], rax
.L3:
    mov rax, [n]
    push rax
    pop rdi
    call func_fat
    mov rdi, rax
    call print_int
    call print_newline
    xor edi, edi
    call exit


section .note.GNU-stack noalloc noexec nowrite progbits
