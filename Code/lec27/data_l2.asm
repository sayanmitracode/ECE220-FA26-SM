; data_l2.asm: sorted list L2 = 2 -> 4, head = x5000 (load before mergelist)
; Node layout: word 0 = data, word 1 = next (x0000 is NULL)
.ORIG x5000
        .FILL #2              ; x5000  data
        .FILL x5002           ; x5001  next
        .FILL #4              ; x5002  data
        .FILL x0000           ; x5003  next
.END
