; fileio.inc
; File Handling. Owner: Zaryab Hayat
; These are STUBS so the project builds. Replace each body with the real code.
; Keep the procedure names and registers the same (see docs/INTERFACES.md).

.code

; LoadWordBank
; receives: nothing
; returns: sentenceBuf filled, lvlOffsets and lvlCount filled
; STUB: does nothing
LoadWordBank PROC
    ret
LoadWordBank ENDP

; LoadScores
; receives: nothing
; returns: scores array filled from scores.dat (zeros if file is missing)
; STUB: does nothing
LoadScores PROC
    ret
LoadScores ENDP

; SaveScores
; receives: nothing (reads scores array)
; returns: scores.dat written
; STUB: does nothing
SaveScores PROC
    ret
SaveScores ENDP
