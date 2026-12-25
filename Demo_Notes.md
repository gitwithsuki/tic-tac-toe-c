# Demo preparation (all three should know all of it)

**How is the board stored?** `char board[3][3]`, holding 'X', 'O' or a space.

**How does position 1-9 become a cell?** row = (pos-1)/3, col = (pos-1)%3. So 6 is row 1, column 2.

**How is a win found?** `checkWin` tests 3 rows, 3 columns and 2 diagonals.

**How does the computer play?** It tries a winning cell, then blocks X, then takes centre, corner, side.

**How does it find a winning cell?** It places the mark, calls `checkWin`, then removes it.

**Why pointers in `findWinningCell`?** A function returns one value, so row and column are sent back through pointers.

**Why `fgets` + `sscanf` in `readNumber`?** Typing letters into a plain `scanf("%d")` leaves them in the input and can loop forever.

**Why pass the array to a function without copying?** An array argument passes the address of its first row, so changes affect the original board.

**Can the computer be beaten?** Yes. It does not plan for forks (two threats at once). Try X at 1, 9, then 7, then whichever of 4 or 8 stays free.
