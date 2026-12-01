; Keyboard interrupt, demo variant: KB_ISR ends with HALT, so the
; run stops at the first key. Compare kb_int.asm, which ends with RTI.
.ORIG x3000
; ---- setup: vector table entry, then IE ----
        LEA  R0, KB_ISR
        STI  R0, KBINTV     ; M[x0180] <- KB_ISR
        LD   R0, EN_IE
        STI  R0, KBSR_ADDR  ; KBSR[14] <- 1
; ---- main program: print '2' forever ----
AGAIN   LD   R0, NUM2
        OUT
        BRnzp AGAIN
; ---- KB_ISR: echo the key that was typed ----
KB_ISR  ST   R0, SAVER0     ; save R0 and R1
        ST   R1, SAVER1
        LDI  R0, KBDR_ADDR  ; read key, ready <- 0
DWAIT   LDI  R1, DSR_ADDR   ; wait for the display
        BRzp DWAIT
        STI  R0, DDR_ADDR   ; echo the key
        LD   R1, SAVER1     ; restore R1 and R0
        LD   R0, SAVER0
        HALT                ; stop: main never resumes
; ---- data ----
EN_IE     .FILL x4000  ; bit 14 = IE
NUM2      .FILL x0032  ; ASCII '2'
KBINTV    .FILL x0180  ; kbd entry in int vec table
KBSR_ADDR .FILL xFE00
KBDR_ADDR .FILL xFE02
DSR_ADDR  .FILL xFE04
DDR_ADDR  .FILL xFE06
SAVER0    .BLKW #1
SAVER1    .BLKW #1
.END
