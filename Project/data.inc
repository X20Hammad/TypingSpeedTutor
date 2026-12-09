; data.inc
; Shared data for the whole project. Owner: Abdul Moiz (Team Lead)
; Do not define the same variable in another file. Add it here instead.

; ---------- constants ----------
MAX_BUF        = 4096        ; size of sentence file buffer
MAX_PER_LEVEL  = 20          ; max sentences stored per level
NUM_LEVELS     = 3
NUM_SCORES     = 5
SCORE_REC_SIZE = 16          ; 8 bytes name, 4 bytes WPM, 4 bytes accuracy

.data

; ---------- word bank (filled by LoadWordBank in fileio.inc) ----------
sentenceFile   BYTE "sentences.txt",0
sentenceBuf    BYTE MAX_BUF DUP(0)
; 2-D array, row = level (0..2), column = sentence number
; address of entry = lvlOffsets + (level * MAX_PER_LEVEL + i) * 4
lvlOffsets     DWORD NUM_LEVELS * MAX_PER_LEVEL DUP(0)
lvlCount       DWORD NUM_LEVELS DUP(0)

; ---------- current round ----------
currentLevel    DWORD 1       ; 1, 2 or 3
currentSentence DWORD 0       ; offset of the chosen sentence
sentenceLen     DWORD 0
correctCount    DWORD 0
wrongCount      DWORD 0
totalTyped      DWORD 0
elapsedMs       DWORD 0
lastWPM         DWORD 0
lastAccuracy    DWORD 0

; ---------- leaderboard (loaded/saved by fileio.inc) ----------
scoreFile      BYTE "scores.dat",0
scores         BYTE NUM_SCORES * SCORE_REC_SIZE DUP(0)

; ---------- text used by main.asm ----------
msgBadKey      BYTE "Invalid choice. Press any key...",0
msgBye         BYTE "Goodbye!",0
msgPressKey    BYTE "Press any key to continue...",0
