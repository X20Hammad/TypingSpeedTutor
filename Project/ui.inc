; ui.inc
; Input / Output and User Interface. Owner: Sufyan Kamran
; Everything the user sees and types. Calculations are in logic.inc.
; Registers for each procedure are listed in docs/INTERFACES.md

SENT_ROW = 5                 ; screen row where the sentence is shown
SENT_COL = 5                 ; screen column where the sentence starts

; PrintAt: move the cursor to row r, column c, set colour clr and print string s
PrintAt MACRO r, c, s, clr
    mov dh, r
    mov dl, c
    call Gotoxy
    mov eax, clr + (black * 16)
    call SetTextColor
    mov edx, OFFSET s
    call WriteString
ENDM

.data
; menu
menuLine     BYTE "==========================================",0
menuTitle    BYTE "         TYPING SPEED TUTOR GAME",0
menuOpt1     BYTE "1.  Level 1 - Short words",0
menuOpt2     BYTE "2.  Level 2 - Sentences",0
menuOpt3     BYTE "3.  Level 3 - Numbers and symbols",0
menuOpt4     BYTE "4.  Leaderboard",0
menuOpt5     BYTE "5.  Exit",0
menuPrompt   BYTE "Press a key (1-5): ",0

; typing round
roundTitle   BYTE "TYPING ROUND   Level: ",0
roundHelp    BYTE "Type the sentence below. Esc = quit this round.",0

; result
resTitle     BYTE "------------- RESULT -------------",0
resWPM       BYTE "Speed (WPM):      ",0
resAcc       BYTE "Accuracy:         ",0
resTime      BYTE "Time:             ",0
resChars     BYTE "Correct / Wrong:  ",0
resSec       BYTE " sec",0
rate1        BYTE "Keep practicing!",0
rate2        BYTE "Good job!",0
rate3        BYTE "Excellent typing!",0

; leaderboard
boardTitle   BYTE "TOP 5 SCORES",0
boardHead    BYTE "RANK  NAME        WPM       ACCURACY",0
boardEmpty   BYTE "---",0

; variables used only in this file
tgtOffset    DWORD 0
uiPos        DWORD 0
timerOn      DWORD 0
expectedCh   BYTE 0
rateMsg      DWORD 0
boardIdx     DWORD 0
recAddr      DWORD 0

.code

; DrawMenu
; receives: nothing
; returns: nothing (menu shown on screen)
DrawMenu PROC
    call Clrscr
    PrintAt 2, 15, menuLine, yellow
    PrintAt 3, 15, menuTitle, yellow
    PrintAt 4, 15, menuLine, yellow
    PrintAt 6, 20, menuOpt1, white
    PrintAt 7, 20, menuOpt2, white
    PrintAt 8, 20, menuOpt3, white
    PrintAt 9, 20, menuOpt4, white
    PrintAt 10, 20, menuOpt5, white
    PrintAt 12, 20, menuPrompt, lightCyan
    mov eax, white + (black * 16)
    call SetTextColor
    ret
DrawMenu ENDP

; ShowSentence
; receives: EDX = offset of the sentence
; returns: nothing (sentence shown in grey at SENT_ROW, SENT_COL)
ShowSentence PROC
    push edx
    mov dh, SENT_ROW
    mov dl, SENT_COL
    call Gotoxy
    mov eax, lightGray + (black * 16)
    call SetTextColor
    pop edx
    call WriteString
    ret
ShowSentence ENDP

; MoveCursor
; receives: nothing (uses uiPos)
; returns: nothing. Puts the cursor on the next character to type
MoveCursor PROC
    mov dh, SENT_ROW
    mov dl, SENT_COL
    add dl, BYTE PTR uiPos
    call Gotoxy
    ret
MoveCursor ENDP

; RunTypingRound
; receives: EDX = offset of the sentence to type
; returns: correctCount, wrongCount, totalTyped, elapsedMs filled in
; Correct letters turn green, mistakes turn red (white on red so a wrong
; space can be seen). The cursor always moves forward. Esc quits the round.
RunTypingRound PROC
    mov tgtOffset, edx
    mov uiPos, 0
    mov timerOn, 0

    call Clrscr
    PrintAt 1, 5, roundTitle, yellow
    mov eax, currentLevel
    call WriteDec
    PrintAt 2, 5, roundHelp, lightCyan
    mov edx, tgtOffset
    call ShowSentence
    call MoveCursor

RoundLoop:
    mov eax, uiPos
    cmp eax, sentenceLen
    jae RoundEnd

    call ReadChar                    ; typed key comes back in AL
    cmp al, 27                       ; Esc
    je RoundEnd
    cmp al, 32                       ; ignore keys below space
    jb RoundLoop
    cmp al, 126                      ; ignore keys above ~
    ja RoundLoop
    mov bl, al                       ; BL = typed character

    cmp timerOn, 0
    jne TimerRunning
    push ebx
    call StartTimer                  ; timer starts at the first key
    pop ebx
    mov timerOn, 1

TimerRunning:
    mov esi, tgtOffset
    add esi, uiPos
    mov al, [esi]                    ; AL = expected character
    mov expectedCh, al
    call CheckChar                   ; EAX = 1 if correct
    cmp eax, 1
    je TypedRight
    mov eax, white + (red * 16)
    jmp DrawChar
TypedRight:
    mov eax, lightGreen + (black * 16)

DrawChar:
    call SetTextColor
    call MoveCursor
    mov al, expectedCh
    call WriteChar
    inc uiPos
    call MoveCursor
    jmp RoundLoop

RoundEnd:
    cmp timerOn, 0
    je NoTimer
    call StopTimer
NoTimer:
    mov eax, white + (black * 16)
    call SetTextColor
    mov dh, 8
    mov dl, 0
    call Gotoxy
    ret
RunTypingRound ENDP

; ShowResult
; receives: nothing (uses lastWPM, lastAccuracy, elapsedMs, correctCount, wrongCount)
; returns: nothing (result shown below the sentence)
ShowResult PROC
    pushad
    PrintAt 9, 5, resTitle, yellow

    PrintAt 11, 5, resWPM, white
    mov eax, lightCyan + (black * 16)
    call SetTextColor
    mov eax, lastWPM
    call WriteDec

    PrintAt 12, 5, resAcc, white
    mov eax, lightCyan + (black * 16)
    call SetTextColor
    mov eax, lastAccuracy
    call WriteDec
    mov al, '%'
    call WriteChar

    PrintAt 13, 5, resTime, white
    mov eax, lightCyan + (black * 16)
    call SetTextColor
    mov eax, elapsedMs
    mov edx, 0
    mov ebx, 1000
    div ebx                          ; EAX = seconds, EDX = leftover ms
    push edx
    call WriteDec
    mov al, '.'
    call WriteChar
    pop eax
    mov edx, 0
    mov ebx, 100
    div ebx                          ; EAX = tenths of a second
    call WriteDec
    mov edx, OFFSET resSec
    call WriteString

    PrintAt 14, 5, resChars, white
    mov eax, lightCyan + (black * 16)
    call SetTextColor
    mov eax, correctCount
    call WriteDec
    mov al, '/'
    call WriteChar
    mov eax, wrongCount
    call WriteDec

    mov edx, OFFSET rate1
    cmp lastWPM, 20
    jb ShowRating
    mov edx, OFFSET rate2
    cmp lastWPM, 40
    jb ShowRating
    mov edx, OFFSET rate3
ShowRating:
    mov rateMsg, edx
    mov dh, 16
    mov dl, 5
    call Gotoxy
    mov eax, lightGreen + (black * 16)
    call SetTextColor
    mov edx, rateMsg
    call WriteString

    mov eax, white + (black * 16)
    call SetTextColor
    mov dh, 18
    mov dl, 5
    call Gotoxy
    popad
    ret
ShowResult ENDP

; GoBoard
; receives: DL = column
; returns: nothing. Moves the cursor to the row of the leaderboard entry boardIdx
GoBoard PROC
    mov dh, BYTE PTR boardIdx
    add dh, 6
    call Gotoxy
    ret
GoBoard ENDP

; ShowLeaderboard
; receives: nothing (reads the scores array)
; returns: nothing (top 5 table shown on screen)
ShowLeaderboard PROC
    pushad
    call Clrscr
    PrintAt 2, 15, boardTitle, yellow
    PrintAt 4, 15, boardHead, lightCyan

    mov boardIdx, 0
BoardLoop:
    mov eax, boardIdx
    shl eax, 4                       ; row number * 16 bytes per record
    add eax, OFFSET scores
    mov recAddr, eax

    mov eax, white + (black * 16)
    call SetTextColor
    mov dl, 15
    call GoBoard
    mov eax, boardIdx
    inc eax
    call WriteDec                    ; rank

    mov dl, 21
    call GoBoard
    mov eax, recAddr
    cmp DWORD PTR [eax + 8], 0       ; empty record has WPM 0
    je EmptyRow

    mov edx, recAddr                 ; name is the first 8 bytes of the record
    call WriteString
    mov dl, 33
    call GoBoard
    mov eax, recAddr
    mov eax, [eax + 8]
    call WriteDec                    ; WPM
    mov dl, 43
    call GoBoard
    mov eax, recAddr
    mov eax, [eax + 12]
    call WriteDec                    ; accuracy
    mov al, '%'
    call WriteChar
    jmp NextRow

EmptyRow:
    mov edx, OFFSET boardEmpty
    call WriteString

NextRow:
    inc boardIdx
    cmp boardIdx, NUM_SCORES
    jb BoardLoop

    mov eax, white + (black * 16)
    call SetTextColor
    mov dh, 13
    mov dl, 15
    call Gotoxy
    popad
    ret
ShowLeaderboard ENDP

.data
askPrompt   BYTE "Enter your name (max 7 letters): ",0
defaultName BYTE "PLAYER",0,0

.code
; AskName
; receives: nothing
; returns: playerName filled with the typed name (PLAYER if left empty)
AskName PROC
    pushad
    call Clrscr
    mov dh, 8
    mov dl, 15
    call Gotoxy
    mov eax, yellow + (black * 16)
    call SetTextColor
    mov edx, OFFSET askPrompt
    call WriteString
    mov eax, white + (black * 16)
    call SetTextColor

    mov edi, OFFSET playerName       ; clear the 8 byte name first
    mov ecx, 8
    mov al, 0
    cld
    rep stosb

    mov edx, OFFSET playerName
    mov ecx, 7                       ; 7 letters + the 0 at the end
    call ReadString                  ; EAX = number of characters typed
    cmp eax, 0
    jne NameDone
    mov esi, OFFSET defaultName      ; nothing typed, use PLAYER
    mov edi, OFFSET playerName
    mov ecx, 8
    rep movsb
NameDone:
    popad
    ret
AskName ENDP