; ui.inc
; Input / Output and User Interface. Owner: Sufyan Kamran
; These are STUBS so the project builds. Replace each body with the real code.
; Keep the procedure names and registers the same (see docs/INTERFACES.md).

.data
stubMenu1   BYTE "===== TYPING SPEED TUTOR =====",0
stubMenu2   BYTE "1. Level 1 - short words",0
stubMenu3   BYTE "2. Level 2 - sentences",0
stubMenu4   BYTE "3. Level 3 - numbers and symbols",0
stubMenu5   BYTE "4. Leaderboard",0
stubMenu6   BYTE "5. Exit",0
stubWPM     BYTE "WPM: ",0
stubAcc     BYTE "Accuracy %: ",0
stubBoard   BYTE "Leaderboard (stub)",0

.code

; DrawMenu
; receives: nothing
; returns: nothing (menu shown on screen)
DrawMenu PROC
    call Clrscr
    mov edx, OFFSET stubMenu1
    call WriteString
    call Crlf
    mov edx, OFFSET stubMenu2
    call WriteString
    call Crlf
    mov edx, OFFSET stubMenu3
    call WriteString
    call Crlf
    mov edx, OFFSET stubMenu4
    call WriteString
    call Crlf
    mov edx, OFFSET stubMenu5
    call WriteString
    call Crlf
    mov edx, OFFSET stubMenu6
    call WriteString
    call Crlf
    ret
DrawMenu ENDP

; RunTypingRound
; receives: EDX = offset of the sentence to type
; returns: correctCount, wrongCount, totalTyped, elapsedMs filled in
; STUB: pretends the user typed everything correctly in 10 seconds
RunTypingRound PROC
    push edx
    call Clrscr
    pop edx
    call WriteString          ; shows the sentence (EDX)
    call Crlf
    mov eax, sentenceLen
    mov correctCount, eax
    mov totalTyped, eax
    mov wrongCount, 0
    mov elapsedMs, 10000
    ret
RunTypingRound ENDP

; ShowResult
; receives: nothing (reads lastWPM, lastAccuracy)
; returns: nothing
ShowResult PROC
    call Crlf
    mov edx, OFFSET stubWPM
    call WriteString
    mov eax, lastWPM
    call WriteDec
    call Crlf
    mov edx, OFFSET stubAcc
    call WriteString
    mov eax, lastAccuracy
    call WriteDec
    call Crlf
    ret
ShowResult ENDP

; ShowLeaderboard
; receives: nothing (reads scores array)
; returns: nothing
ShowLeaderboard PROC
    call Clrscr
    mov edx, OFFSET stubBoard
    call WriteString
    call Crlf
    ret
ShowLeaderboard ENDP
