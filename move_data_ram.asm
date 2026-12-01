; Program      : Move data item 55H into RAM 40H-44H (8051)
; Description  : (A) direct addressing mode and (B) register indirect
;                addressing mode. In (B) the data item is 65H.
; Source       : Lab record, page 16

; --- (A) Direct addressing mode ---
    MOV A, #55H      ; A = 55H (data to store directly)
    MOV 40H, A       ; load RAM 40H with A
    MOV 41H, A       ; load RAM 41H with A
    MOV 42H, A       ; load RAM 42H with A
    MOV 43H, A       ; load RAM 43H with A
    MOV 44H, A       ; load RAM 44H with A

; Input : [40H] <- 55H, [41H] <- 55H, [42H] <- 55H,
;         [43H] <- 55H, [44H] <- 55H
; Output: RAM 40H-44H = 55 55 55 55 55
;         R1 = 44H, Acc = 55H

; --- (B) Register indirect addressing mode ---
    MOV A, #65H      ; A = 65H (data for indirect stores)
    MOV R1, #40H     ; R1 = start address 40H
    MOV @R1, A       ; [R1] = A, i.e. RAM 40H = 65H
                     ; NOTE: a crossed-out MOV line appears in the
                     ; record here; it is omitted.
    INC R1           ; advance pointer to 41H
    MOV @R1, A       ; [R1] = A, i.e. RAM 41H = 65H
    INC R1           ; advance pointer to 42H
    MOV @R1, A       ; [R1] = A, i.e. RAM 42H = 65H
    INC R1           ; advance pointer to 43H
    MOV @R1, A       ; [R1] = A, i.e. RAM 43H = 65H
    INC R1           ; advance pointer to 44H
    MOV @R1, A       ; [R1] = A, i.e. RAM 44H = 65H

; Input : R1 <- 40H, A <- 65H
; Output: RAM 40H-44H = 65 65 65 65 65
;         R1 = 44H, Acc = 65H
