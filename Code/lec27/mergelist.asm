; mergeList(L1, L2) in LC-3: head = mergeList(x4000, x5000)
; Load data_l1.asm and data_l2.asm first.
; Frame (from R5): (no locals) | CFP R5+1 | RA R5+2 | RV R5+3
;                  L1 R5+4 | L2 R5+5
.ORIG x3000
MAIN    LD   R6, USER_STACK   ; R6: stack pointer
        ADD  R5, R6, #-1      ; R5: frame pointer
        ADD  R6, R6, #-1      ; main's local: head
; ---- caller set-up: push L2, then L1 ----
        LD   R0, L2_HEAD
        ADD  R6, R6, #-1
        STR  R0, R6, #0       ; push L2
        LD   R0, L1_HEAD
        ADD  R6, R6, #-1
        STR  R0, R6, #0       ; push L1
        JSR  MERGE_LIST
; ---- caller tear-down ----
        LDR  R0, R6, #0       ; R0 <- return value
        STR  R0, R5, #0       ; head = mergeList(L1, L2)
        ADD  R6, R6, #3       ; pop RV and 2 args
        HALT
L1_HEAD    .FILL x4000
L2_HEAD    .FILL x5000
USER_STACK .FILL xFDFF
; ==== Node *mergeList(Node *L1, Node *L2) ====
; R1: L1   R3: L1->data, then L1->next
; R2: L2   R4: L2->data, then L2->next
; ---- Part 1: callee set-up ----
MERGE_LIST
        ADD  R6, R6, #-1      ; return-value slot
        ADD  R6, R6, #-1
        STR  R7, R6, #0       ; push return addr
        ADD  R6, R6, #-1
        STR  R5, R6, #0       ; push caller's R5
        ADD  R5, R6, #-1      ; R5: no locals
; ---- Part 2: if (L1 == NULL) return L2; ----
        LDR  R1, R5, #4       ; R1 <- L1
        BRz  RETURN_L2
; ---- if (L2 == NULL) return L1; ----
        LDR  R2, R5, #5       ; R2 <- L2
        BRz  RETURN_L1
; ---- if (L1->data < L2->data) ----
        LDR  R3, R1, #0       ; R3 <- L1->data
        LDR  R4, R2, #0       ; R4 <- L2->data
        NOT  R3, R3
        ADD  R3, R3, #1       ; R3 <- -L1->data
        ADD  R3, R3, R4       ; L2->data-L1->data
        BRnz ELSE             ; not less: else
; ---- L1->next = mergeList(L1->next, L2)
        ADD  R6, R6, #-1
        STR  R2, R6, #0       ; push L2
        LDR  R3, R1, #1       ; R3 <- L1->next
        ADD  R6, R6, #-1
        STR  R3, R6, #0       ; push L1->next
        JSR  MERGE_LIST
        LDR  R3, R6, #0       ; R3 <- RV
        ADD  R6, R6, #3       ; pop RV and 2 args
        LDR  R1, R5, #4       ; reload L1
        STR  R3, R1, #1       ; L1->next <- RV
        BR   RETURN_L1
; ---- else: L2->next = mergeList(L1, L2->next)
ELSE    LDR  R4, R2, #1       ; R4 <- L2->next
        ADD  R6, R6, #-1
        STR  R4, R6, #0       ; push L2->next
        ADD  R6, R6, #-1
        STR  R1, R6, #0       ; push L1
        JSR  MERGE_LIST
        LDR  R4, R6, #0       ; R4 <- RV
        ADD  R6, R6, #3       ; pop RV and 2 args
        LDR  R2, R5, #5       ; reload L2
        STR  R4, R2, #1       ; L2->next <- RV
        BR   RETURN_L2
; ---- return L1; ----
RETURN_L1
        LDR  R0, R5, #4       ; R0 <- L1
        STR  R0, R5, #3       ; RV <- L1
        BR   DONE
; ---- return L2; ----
RETURN_L2
        LDR  R0, R5, #5       ; R0 <- L2
        STR  R0, R5, #3       ; RV <- L2
; ---- Part 3: callee tear-down ----
DONE    ADD  R6, R5, #1       ; pop locals (none)
        LDR  R5, R6, #0       ; restore R5
        ADD  R6, R6, #1
        LDR  R7, R6, #0       ; restore R7
        ADD  R6, R6, #1       ; R6 -> RV
        RET
.END
