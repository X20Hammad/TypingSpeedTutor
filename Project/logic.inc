; logic.inc
; Core Logic and Algorithms. Owner: Hammad Ali
; No screen or file code in this file, only calculations and decisions.
; Registers for each procedure are listed in docs/INTERFACES.md

.data
fallbackSentence BYTE "the quick brown fox jumps over the lazy dog",0
playerName       BYTE "PLAYER",0,0        ; 8 bytes, copied into a score record
startTime        DWORD 0
DAY_MS           = 86400000                ; milliseconds in one day

.code

; PickSentence
; receives: EAX = level (1, 2 or 3)
; returns: EDX = offset of a random sentence of that level
; if the level has no sentences loaded, returns a fixed fallback sentence
PickSentence PROC
    push ebx
    push ecx
    dec eax                          ; level 1..3 becomes row 0..2
    mov ebx, eax
    mov ecx, lvlCount[eax*4]         ; number of sentences in this level
    cmp ecx, 0
    je NoSentences

    mov eax, ecx
    call RandomRange                 ; EAX = random number from 0 to count-1
    imul ebx, MAX_PER_LEVEL          ; row * MAX_PER_LEVEL
    add ebx, eax                     ; plus column
    mov edx, lvlOffsets[ebx*4]
    jmp PickDone

NoSentences:
    mov edx, OFFSET fallbackSentence
PickDone:
    pop ecx
    pop ebx
    ret
PickSentence ENDP

; CheckChar
; receives: AL = expected character, BL = typed character
; returns: EAX = 1 if they match, 0 if not
; also adds 1 to totalTyped and to correctCount or wrongCount
CheckChar PROC
    inc totalTyped
    cmp al, bl
    jne WrongChar
    inc correctCount
    mov eax, 1
    ret
WrongChar:
    inc wrongCount
    mov eax, 0
    ret
CheckChar ENDP

; StartTimer
; receives: nothing
; returns: nothing (start time saved)
StartTimer PROC
    call GetMseconds
    mov startTime, eax
    ret
StartTimer ENDP

; StopTimer
; receives: nothing
; returns: elapsedMs = time since StartTimer, also in EAX
StopTimer PROC
    call GetMseconds
    cmp eax, startTime
    jae NoWrap
    add eax, DAY_MS                  ; clock passed midnight
NoWrap:
    sub eax, startTime
    mov elapsedMs, eax
    ret
StopTimer ENDP

; CalcWPM
; receives: EAX = characters typed, EBX = elapsed milliseconds
; returns: EAX = words per minute (5 characters = 1 word)
; WPM = chars * 12000 / ms. Returns 0 if ms is 0
CalcWPM PROC
    push edx
    cmp ebx, 0
    je ZeroWPM
    mov edx, 12000
    mul edx                          ; EDX:EAX = chars * 12000
    div ebx                          ; EAX = result
    jmp WPMDone
ZeroWPM:
    mov eax, 0
WPMDone:
    pop edx
    ret
CalcWPM ENDP

; CalcAccuracy
; receives: EAX = correct characters, EBX = total characters typed
; returns: EAX = accuracy percentage (0 to 100)
; Returns 0 if nothing was typed
CalcAccuracy PROC
    push edx
    cmp ebx, 0
    je ZeroAcc
    mov edx, 100
    mul edx                          ; EDX:EAX = correct * 100
    div ebx                          ; EAX = percentage
    jmp AccDone
ZeroAcc:
    mov eax, 0
AccDone:
    pop edx
    ret
CalcAccuracy ENDP

; SwapRecords
; receives: ESI = address of a score record
; returns: nothing. Swaps this record with the next one (16 bytes each)
SwapRecords PROC
    push eax
    push ebx
    push ecx
    mov ecx, 0
SwapLoop:
    mov eax, [esi + ecx*4]
    mov ebx, [esi + SCORE_REC_SIZE + ecx*4]
    mov [esi + ecx*4], ebx
    mov [esi + SCORE_REC_SIZE + ecx*4], eax
    inc ecx
    cmp ecx, 4                       ; 4 dwords = 16 bytes
    jl SwapLoop
    pop ecx
    pop ebx
    pop eax
    ret
SwapRecords ENDP

; InsertScore
; receives: EAX = WPM, EBX = accuracy %
; returns: nothing. If the WPM beats the 5th score, it replaces it
; and the scores array is bubble sorted from highest to lowest WPM
; record layout: bytes 0-7 name, bytes 8-11 WPM, bytes 12-15 accuracy
InsertScore PROC
    pushad
    mov edi, OFFSET scores
    add edi, (NUM_SCORES - 1) * SCORE_REC_SIZE   ; EDI = last record
    cmp eax, [edi + 8]
    jbe NotInTop                                  ; not better than 5th place

    mov [edi + 8], eax
    mov [edi + 12], ebx
    mov esi, OFFSET playerName
    mov ecx, 8
    cld
    rep movsb                                     ; copy name into the record

    mov ecx, NUM_SCORES - 1                       ; number of passes
OuterLoop:
    mov esi, OFFSET scores
    mov edx, NUM_SCORES - 1                       ; comparisons in each pass
InnerLoop:
    mov eax, [esi + 8]                            ; WPM of this record
    cmp eax, [esi + SCORE_REC_SIZE + 8]           ; WPM of next record
    jae NoSwap
    call SwapRecords
NoSwap:
    add esi, SCORE_REC_SIZE
    dec edx
    jnz InnerLoop
    loop OuterLoop

NotInTop:
    popad
    ret
InsertScore ENDP
