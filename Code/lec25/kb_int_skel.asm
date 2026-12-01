; Keyboard interrupt: main prints 2s, KB_ISR echoes each key typed
; Run in the course web simulator; lc3sim does not deliver interrupts
.ORIG x3000
; vector table entry: M[x0180] <- addr of KB_ISR



; interrupt enable: KBSR[14] <- 1



; ---- main program: print '2' forever ----
AGAIN   LD   R0, NUM2
        OUT
        BRnzp AGAIN
; ---- KB_ISR: echo the key that was typed ----
KB_ISR  ; save the registers the ISR uses



; read the key, wait for the display, echo the key




; restore the registers



; return to the interrupted program (which instruction?)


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
