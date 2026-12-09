; fileio.inc
; File Handling. Owner: Zaryab Hayat
; Loads the sentence bank and loads/saves the leaderboard.
; Registers for each procedure are listed in docs/INTERFACES.md

.data
fileHandle    DWORD 0
bytesRead     DWORD 0
msgNoWords    BYTE "Could not open sentences.txt. Using the built-in sentence.",0Dh,0Ah,0
msgWordsErr   BYTE "Error while reading sentences.txt. Using the built-in sentence.",0Dh,0Ah,0
msgSaveErr    BYTE "Could not save scores.dat.",0Dh,0Ah,0

.code

; LoadWordBank
; receives: nothing
; returns: sentenceBuf filled, lvlOffsets and lvlCount filled
; Each line of sentences.txt looks like  1|cat dog sun  (level digit, |, text).
; Every line end is changed to a 0 byte so each sentence is a string.
; If the file is missing, a message is shown and lvlCount stays 0
; (PickSentence then uses its built-in sentence).
LoadWordBank PROC
    pushad
    mov edx, OFFSET sentenceFile
    call OpenInputFile
    cmp eax, INVALID_HANDLE_VALUE
    je OpenFailed
    mov fileHandle, eax

    mov edx, OFFSET sentenceBuf
    mov ecx, MAX_BUF - 1             ; leave 1 byte for the final 0
    call ReadFromFile                ; EAX = bytes read, CF set on error
    jc ReadFailed
    mov bytesRead, eax
    mov BYTE PTR sentenceBuf[eax], 0 ; end of text
    mov eax, fileHandle
    call CloseFile

    mov esi, OFFSET sentenceBuf
ParseLoop:
    mov al, [esi]
    cmp al, 0
    je ParseDone
    cmp al, 13                       ; skip CR and LF between lines
    je SkipByte
    cmp al, 10
    je SkipByte

    cmp al, '1'                      ; line must start with 1, 2 or 3
    jb FindEnd
    cmp al, '3'
    ja FindEnd
    cmp BYTE PTR [esi + 1], '|'      ; and then a |
    jne FindEnd

    movzx ebx, al
    sub ebx, '1'                     ; EBX = level row 0..2
    mov ecx, lvlCount[ebx*4]
    cmp ecx, MAX_PER_LEVEL           ; level already full
    jae FindEnd

    mov eax, ebx
    imul eax, MAX_PER_LEVEL
    add eax, ecx                     ; EAX = row * MAX_PER_LEVEL + column
    lea edx, [esi + 2]               ; sentence text starts after the |
    mov lvlOffsets[eax*4], edx
    inc lvlCount[ebx*4]

FindEnd:
    mov al, [esi]
    cmp al, 0
    je ParseDone
    cmp al, 13
    je EndOfLine
    cmp al, 10
    je EndOfLine
    inc esi
    jmp FindEnd

EndOfLine:
    mov BYTE PTR [esi], 0            ; end the sentence string here
    inc esi
    jmp ParseLoop

SkipByte:
    inc esi
    jmp ParseLoop

ParseDone:
    popad
    ret

OpenFailed:
    mov edx, OFFSET msgNoWords
    call WriteString
    call WaitMsg
    popad
    ret

ReadFailed:
    mov eax, fileHandle
    call CloseFile
    mov edx, OFFSET msgWordsErr
    call WriteString
    call WaitMsg
    popad
    ret
LoadWordBank ENDP

; ClearScores
; receives: nothing
; returns: all score records set to 0
ClearScores PROC
    push eax
    push ecx
    push edi
    mov edi, OFFSET scores
    mov ecx, NUM_SCORES * SCORE_REC_SIZE
    mov al, 0
    cld
    rep stosb
    pop edi
    pop ecx
    pop eax
    ret
ClearScores ENDP

; LoadScores
; receives: nothing
; returns: scores array filled from scores.dat
; If the file does not exist yet (first run) or cannot be read, all scores are 0.
LoadScores PROC
    pushad
    call ClearScores
    mov edx, OFFSET scoreFile
    call OpenInputFile
    cmp eax, INVALID_HANDLE_VALUE
    je ScoresDone                    ; no file yet, keep zeros
    mov fileHandle, eax

    mov edx, OFFSET scores
    mov ecx, NUM_SCORES * SCORE_REC_SIZE
    call ReadFromFile
    jnc ReadOK
    call ClearScores                 ; read error, start empty
ReadOK:
    mov eax, fileHandle
    call CloseFile
ScoresDone:
    popad
    ret
LoadScores ENDP

; SaveScores
; receives: nothing (reads the scores array)
; returns: scores.dat written (5 records of 16 bytes)
SaveScores PROC
    pushad
    mov edx, OFFSET scoreFile
    call CreateOutputFile
    cmp eax, INVALID_HANDLE_VALUE
    je SaveFailed
    mov fileHandle, eax

    mov edx, OFFSET scores
    mov ecx, NUM_SCORES * SCORE_REC_SIZE
    call WriteToFile
    mov eax, fileHandle
    call CloseFile
    popad
    ret

SaveFailed:
    mov edx, OFFSET msgSaveErr
    call WriteString
    call WaitMsg
    popad
    ret
SaveScores ENDP
