;; hmasm Lexer Test File
;; This file contains valid constructs spanning all syntax features and all
;; instruction classes. It is meant to be fed directly into your lexer.

;; File Inclusion
%include "math_utils.asm"
%include "system_constants.asm"

;; Aliasing
%register my_reg := x0 @RISC_V
%register acc    := rax @x86_64
%datatype f32    := float @x86_64

;; Type-Aware Constants
%const @B MAX_RETRIES   = 0xFF
%const @W PORT_NUMBER   = 8080
%const @D TARGET_ARCH   = 0x01
%const @Q BIG_MASK      = 0x1122334455667788
%const @T TEN_VAL       = 10
%const @Y Y_VAL         = 20
%const @Z Z_VAL         = 30

;; Macros
%macro PUSH_REGS reg1, reg2
    push %reg1
    push %reg2
%endmacro

%macro SAFE_DIV res, num, den
    beq %den, 0, .div_zero
    div %res, %num, %den
    jmp .done
.div_zero:
    mov %res, 0
.done:
%endmacro

;; Sections, Attributes, Data Definitions, and Alignment
%section RODATA [R__]
    %align 4
    %data @B msg_greeting = "Hello hmasm Lexer!", 1
    %data @W fibonacci = [1, 1, 2, 3, 5, 8, 13]
    
%section DATA [RW_]
    %align 8
    %data @D magic_number = 0xDEADBEEF
    %data @Q config_flags = 0b10101010  ;; Assuming binary literal support

%section BSS [RW_]
    %reserve @B input_buffer[1024]
    %reserve @W token_stream[256]

;; Labels, Visibility, and Entry Points
%extern printf
%extern exit
%global main

%entry _start

;; Executable Code Section
%section TEXT [R_X]

_start:
    ;; Comments (Inline and Single-Line)
    ;; Test parsing inline comments between tokens
    mov ; dest ; a0, ; source ; 0x10
    mov a1, magic_number

    ;; Test Push/Pop instructions
    PUSH_REGS a0, a1
    push 0x100
    pop t0
    pop t1
    pop t2

    ;; Test Arithmetic operations
    inc t0
    dec t1
    add t2, t0, t1
    sub t2, t2, 1
    mul t3, t2, 2
    div ;result; t4, ;arg1 (numerator); t3, ;arg2 (denominator); 2

    ;; Test Bitwise operations
    and t4, t4, 0x0F
    or  t4, t4, 0xF0
    xor t4, t4, t3
    not t4, t4

    ;; Test Shifting operations
    shl t5, t4, 2
    shr t5, t5, 1

    ;; Test Branching and comparison conditionals
    beq  t5, 10, .local_eq
    bneq t5, 20, .local_neq
    bg   t5, 30, .local_g
    bgeq t5, 40, .local_geq
    bs   t5, 50, .local_s
    bseq t5, 60, .local_seq

.local_eq:
    call main
    jmp .exit_program

.local_neq:
.local_g:
.local_geq:
.local_s:
.local_seq:
    ;; Test Miscellaneous instructions
    nop
    cli
    sti

    ;; Optimization Blocks
    %optimization @default
        add a0, a1, a2
    %optimization @x86_64
        lea a0, [a1 + a2]
    %optimization @RISC_V
        add a0, a1, a2
    %optimization @unknown
        %error "Operation not supported on this architecture!"
    %optimization .

.exit_program:
    call exit
    
    ;; Interrupt testing
    int 0x80
    hlt
    ret
