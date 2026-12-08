; mergeList(L1, L2) in LC-3, skeleton: head = mergeList(x4000, x5000)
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
; RV slot, push R7, push caller's R5



; set R5: no locals


; ---- Part 2: if (L1 == NULL) return L2; ----


; ---- if (L2 == NULL) return L1; ----


; ---- if (L1->data < L2->data) ----
; R3 <- L1->data, R4 <- L2->data


; R3 <- L2->data - L1->data; <= 0: ELSE



; ---- L1->next = mergeList(L1->next, L2)
; caller set-up: push L2, then L1->next



        JSR  MERGE_LIST
; caller tear-down: RV into L1->next



        BR   RETURN_L1
; ---- else: L2->next = mergeList(L1, L2->next)
ELSE
; caller set-up: push L2->next, then L1



        JSR  MERGE_LIST
; caller tear-down: RV into L2->next



        BR   RETURN_L2
; ---- return L1; ----
RETURN_L1
; R0 <- L1; RV slot <- R0


        BR   DONE
; ---- return L2; ----
RETURN_L2
; R0 <- L2; RV slot <- R0


; ---- Part 3: callee tear-down ----
DONE
; pop locals; restore R5 and R7; RET



.END
