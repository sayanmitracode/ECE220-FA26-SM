; data_l1.asm: sorted list L1 = 1 -> 3, head = x4000 (load before mergelist)
; Node layout: word 0 = data, word 1 = next (x0000 is NULL)
.ORIG x4000
        .FILL #1              ; x4000  data
        .FILL x4002           ; x4001  next
        .FILL #3              ; x4002  data
        .FILL x0000           ; x4003  next
.END
