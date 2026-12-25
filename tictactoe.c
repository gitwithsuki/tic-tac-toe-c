/*
 * Tic-Tac-Toe Game using Two-Dimensional Arrays and Functions
 * 26GE005 Problem Solving Using C - Mini Project
 * Team: Sukirthan M, Sriram Santhosh V, Sukanth G
 */
#include <stdio.h>
#include <stdlib.h>

#define SIZE  3
#define EMPTY ' '

/* ---------- function prototypes ---------- */
void initBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int  readNumber(const char *prompt);
int  checkWin(char board[SIZE][SIZE], char mark);
int  isBoardFull(char board[SIZE][SIZE]);
void humanMove(char board[SIZE][SIZE], char mark);
int  findWinningCell(char board[SIZE][SIZE], char mark, int *row, int *col);
void computerMove(char board[SIZE][SIZE]);
char playGame(int vsComputer);

/* Make every cell empty before a new game */
void initBoard(char board[SIZE][SIZE])
{
    int i, j;
    for (i = 0; i < SIZE; i++)
        for (j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
}

/* Show the board; an empty cell shows its position number (1-9) */
void printBoard(char board[SIZE][SIZE])
{
    int i, j;
    printf("\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY)
                printf(" %d ", i * SIZE + j + 1);
            else
                printf(" %c ", board[i][j]);
            if (j < SIZE - 1)
                printf("|");
        }
        printf("\n");
        if (i < SIZE - 1)
            printf("---+---+---\n");
    }
    printf("\n");
}

/* Read a whole number; returns -1 if the input is not a number */
int readNumber(const char *prompt)
{
    char line[100];
    char extra;
    int value;

    printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL) {
        printf("\nInput closed. Exiting.\n");
        exit(0);
    }
    if (sscanf(line, "%d %c", &value, &extra) != 1)
        return -1;
    return value;
}

/* Return 1 if the mark has three in a row, column or diagonal */
int checkWin(char board[SIZE][SIZE], char mark)
{
    int i;
    for (i = 0; i < SIZE; i++) {
        if (board[i][0] == mark && board[i][1] == mark && board[i][2] == mark)
            return 1;
        if (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark)
            return 1;
    }
    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark)
        return 1;
    if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark)
        return 1;
    return 0;
}

/* Return 1 if no empty cell is left */
int isBoardFull(char board[SIZE][SIZE])
{
    int i, j;
    for (i = 0; i < SIZE; i++)
        for (j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return 0;
    return 1;
}

/* Ask the player until a free position from 1 to 9 is entered */
void humanMove(char board[SIZE][SIZE], char mark)
{
    int pos, row, col;

    while (1) {
        printf("Player %c, ", mark);
        pos = readNumber("enter position (1-9): ");
        if (pos < 1 || pos > SIZE * SIZE) {
            printf("Invalid input. Enter a number from 1 to 9.\n");
            continue;
        }
        row = (pos - 1) / SIZE;
        col = (pos - 1) % SIZE;
        if (board[row][col] != EMPTY) {
            printf("That position is already taken.\n");
            continue;
        }
        board[row][col] = mark;
        return;
    }
}

/* Find an empty cell that would complete three marks in a line */
int findWinningCell(char board[SIZE][SIZE], char mark, int *row, int *col)
{
    int i, j, wins;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] != EMPTY)
                continue;
            board[i][j] = mark;          /* try the move   */
            wins = checkWin(board, mark);
            board[i][j] = EMPTY;         /* undo the move  */
            if (wins) {
                *row = i;
                *col = j;
                return 1;
            }
        }
    }
    return 0;
}

/* Computer plays O: win, else block, else centre, corner, any cell */
void computerMove(char board[SIZE][SIZE])
{
    int order[9][2] = { {1,1}, {0,0}, {0,2}, {2,0}, {2,2},
                        {0,1}, {1,0}, {1,2}, {2,1} };
    int i, row = 0, col = 0;

    if (!findWinningCell(board, 'O', &row, &col) &&
        !findWinningCell(board, 'X', &row, &col)) {
        for (i = 0; i < 9; i++) {
            row = order[i][0];
            col = order[i][1];
            if (board[row][col] == EMPTY)
                break;
        }
    }
    board[row][col] = 'O';
    printf("Computer chooses position %d\n", row * SIZE + col + 1);
}

/* Play one game; returns 'X', 'O' or 'D' (draw) */
char playGame(int vsComputer)
{
    char board[SIZE][SIZE];
    char mark = 'X';

    initBoard(board);
    printBoard(board);

    while (1) {
        if (vsComputer && mark == 'O')
            computerMove(board);
        else
            humanMove(board, mark);
        printBoard(board);

        if (checkWin(board, mark)) {
            printf("*** %c wins the game! ***\n", mark);
            return mark;
        }
        if (isBoardFull(board)) {
            printf("*** The game is a draw. ***\n");
            return 'D';
        }
        mark = (mark == 'X') ? 'O' : 'X';
    }
}

int main(void)
{
    int choice;
    int xWins = 0, oWins = 0, draws = 0;
    char result;

    do {
        printf("\n===== TIC-TAC-TOE =====\n");
        printf("1. Two players\n");
        printf("2. Play against computer\n");
        printf("3. Show scores\n");
        printf("4. Exit\n");
        choice = readNumber("Enter your choice: ");

        switch (choice) {
            case 1:
            case 2:
                result = playGame(choice == 2);
                if (result == 'X')
                    xWins++;
                else if (result == 'O')
                    oWins++;
                else
                    draws++;
                break;
            case 3:
                printf("\nX wins: %d   O wins: %d   Draws: %d\n",
                       xWins, oWins, draws);
                break;
            case 4:
                printf("Thank you for playing.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 4);

    return 0;
}
