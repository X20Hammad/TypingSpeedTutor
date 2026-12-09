; main.asm
; Typing Speed Tutor Game - main program and flow
; Owner: Abdul Moiz (Team Lead & Integration)
; Platform: Visual Studio + MASM, Irvine32

INCLUDE Irvine32.inc
INCLUDE data.inc

.code

; main
; receives: nothing
; returns: nothing (exits the program)
main PROC
    call Randomize
    call LoadWordBank
    call LoadScores
    call AskName

MenuLoop:
    call DrawMenu
    call ReadChar            ; key comes back in AL
    cmp al, '1'
    je Level1
    cmp al, '2'
    je Level2
    cmp al, '3'
    je Level3
    cmp al, '4'
    je Board
    cmp al, '5'
    je Done

    mov edx, OFFSET msgBadKey
    call WriteString
    call ReadChar
    jmp MenuLoop

Level1:
    mov eax, 1
    call PlayGame
    jmp MenuLoop
Level2:
    mov eax, 2
    call PlayGame
    jmp MenuLoop
Level3:
    mov eax, 3
    call PlayGame
    jmp MenuLoop
Board:
    call ShowLeaderboard
    mov edx, OFFSET msgPressKey
    call WriteString
    call ReadChar
    jmp MenuLoop

Done:
    call Clrscr
    mov edx, OFFSET msgBye
    call WriteString
    call Crlf
    exit
main ENDP

; ResetRound
; receives: nothing
; returns: round counters set to 0
ResetRound PROC
    mov correctCount, 0
    mov wrongCount, 0
    mov totalTyped, 0
    mov elapsedMs, 0
    mov lastWPM, 0
    mov lastAccuracy, 0
    ret
ResetRound ENDP

; PlayGame
; receives: EAX = level (1, 2 or 3)
; returns: nothing. Plays one round, shows the result, updates the leaderboard
PlayGame PROC
    mov currentLevel, eax
    call ResetRound

    mov eax, currentLevel
    call PickSentence            ; Hammad: returns EDX = offset of sentence
    mov currentSentence, edx
    INVOKE Str_length, edx
    mov sentenceLen, eax

    mov edx, currentSentence
    call RunTypingRound          ; Sufyan: fills correctCount, wrongCount, totalTyped, elapsedMs

    mov eax, totalTyped
    mov ebx, elapsedMs
    call CalcWPM                 ; Hammad: EAX = WPM
    mov lastWPM, eax

    mov eax, correctCount
    mov ebx, totalTyped
    call CalcAccuracy            ; Hammad: EAX = accuracy %
    mov lastAccuracy, eax

    call ShowResult              ; Sufyan: prints lastWPM, lastAccuracy, elapsedMs

    mov eax, lastWPM
    mov ebx, lastAccuracy
    call InsertScore             ; Hammad: updates scores array
    call SaveScores              ; Zaryab: writes scores.dat

    mov edx, OFFSET msgPressKey
    call WriteString
    call ReadChar
    ret
PlayGame ENDP

; Each member owns one file below. Replace the stubs inside your own file only.
INCLUDE ui.inc         ; Sufyan Kamran
INCLUDE logic.inc      ; Hammad Ali
INCLUDE fileio.inc     ; Zaryab Hayat

END main
