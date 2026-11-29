/* Tic Tac Toe - 2 player console game
   FOCP-I mini project
   Compile: gcc -Wall tic_tac_toe.c -o tic_tac_toe
*/

#include <stdio.h>

/* scores are global so every function can use them */
int xScore = 0;
int oScore = 0;
int drawScore = 0;

/* function prototypes */
void resetBoard(char board[3][3]);
void showBoard(char board[3][3]);
void getMove(char board[3][3], char player);
char checkWinner(char board[3][3]);
void playGame(void);
void showScore(void);

/* 2d array board filling with 1 to 9 */
void resetBoard(char board[3][3])
{
    int i, j;
    char ch = '1';

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            board[i][j] = ch;
            ch++;
        }
    }
}

/* print the board on the screen */
void showBoard(char board[3][3])
{
    int i;

    printf("\n");
    for (i = 0; i < 3; i++)
    {
        printf(" %c | %c | %c\n", board[i][0], board[i][1], board[i][2]);
        if (i < 2)
        {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

/* ask the player for a box number until a correct one is entered */
void getMove(char board[3][3], char player)
{
    int choice, row, col;
    int done = 0;

    while (done == 0)
    {
        printf("Player %c, enter a box number (1-9): ", player);

        if (scanf("%d", &choice) != 1)
        {
            printf("Please enter a number only.\n");
            while (getchar() != '\n');   /* remove the wrong input */
        }
        else if (choice < 1 || choice > 9)
        {
            printf("Number must be between 1 and 9.\n");
        }
        else
        {
            /* find row and column from the box number */
            row = (choice - 1) / 3;
            col = (choice - 1) % 3;

            if (board[row][col] == 'X' || board[row][col] == 'O')
            {
                printf("That box is already filled. Try another one.\n");
            }
            else
            {
                board[row][col] = player;
                done = 1;
            }
        }
    }
}

/* returns 'X' or 'O' if someone won, otherwise returns a space */
char checkWinner(char board[3][3])
{
    int i;

    /* check all rows and all columns */
    for (i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
        {
            return board[i][0];
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
        {
            return board[0][i];
        }
    }

    /* check the two diagonals */
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
    {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
    {
        return board[0][2];
    }

    return ' ';
}

/* plays one full game */
void playGame(void)
{
    char board[3][3];
    char player = 'X';
    char winner = ' ';
    int moves = 0;

    resetBoard(board);

    /* game runs until someone wins or 9 moves are done */
    while (winner == ' ' && moves < 9)
    {
        showBoard(board);
        getMove(board, player);
        moves++;

        winner = checkWinner(board);

        /* change the turn only if nobody has won */
        if (winner == ' ')
        {
            if (player == 'X')
            {
                player = 'O';
            }
            else
            {
                player = 'X';
            }
        }
    }

    showBoard(board);

    /* check win first, then draw */
    if (winner == 'X')
    {
        printf("Player X wins!\n");
        xScore++;
    }
    else if (winner == 'O')
    {
        printf("Player O wins!\n");
        oScore++;
    }
    else
    {
        printf("It is a draw!\n");
        drawScore++;
    }
}

void showScore(void)
{
    printf("\nScore\n");
    printf("Player X wins : %d\n", xScore);
    printf("Player O wins : %d\n", oScore);
    printf("Draws         : %d\n", drawScore);
}

int main()
{
    int choice = 0;
    char again;

    while (choice != 3)
    {
        printf("\nTIC TAC TOE MENU\n");
        printf("1. Play Game\n");
        printf("2. View Score\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Please enter a number only.\n");
            while (getchar() != '\n');
            choice = 0;
        }
        else if (choice == 1)
        {
            again = 'y';
            while (again == 'y' || again == 'Y')
            {
                playGame();
                printf("Play again? (y/n): ");
                scanf(" %c", &again);
            }
        }
        else if (choice == 2)
        {
            showScore();
        }
        else if (choice == 3)
        {
            printf("Thank you for playing. Bye!\n");
        }
        else
        {
            printf("Wrong choice. Enter 1, 2 or 3.\n");
        }
    }

    return 0;
}