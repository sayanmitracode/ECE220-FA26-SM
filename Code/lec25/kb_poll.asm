; Lecture 1: read one key from the keyboard by polling KBSR
.ORIG x3000
POLL    LDI  R1, KBSR_ADDR   ; R1 <- KBSR
        BRzp POLL            ; KBSR[15] = 0: poll again
        LDI  R0, KBDR_ADDR   ; R0 <- ASCII of the key
        HALT
KBSR_ADDR .FILL xFE00
KBDR_ADDR .FILL xFE02
.END
