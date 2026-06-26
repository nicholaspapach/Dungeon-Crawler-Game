#include "../include/CharacterMovement.h"
#include "../include/DiceRoller.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>
#define playerTurn 0
#define computerTurn 1
#define endMove 0
#define firstMoveDirectionIndex 2
#define firstMoveCountIndex 3

const int invalidTurn = 0;
const int keepTurn = 1;
const int giveUpTurn = 2;

typedef struct {
    int x;
    int y;
} AttackPattern;

AttackPattern Barbarian[] = {
    {0, 1}, //up
    {-1, 0},/*left*/ {1, 0}, //right,
    {0, -1} //down
};

AttackPattern Dwarf[] = {
    {-1, 1}, {0, 1}, {1, 1}, /*up*/
    {-1, 0}, {1, 0}, /*middle*/
    {-1, -1}, {0, -1}, {1, -1} /*down*/
};

int lineOfSight(int startRow, int startCol, int targetRow, int targetCol, char **board);

void readUserMovement(char *move, int *status);

void CharacterMovement(Board *gameBoard, char **board, int rows, int cols, int level, int difficulty, int turn,
                       int entity, int room) {
    char move[50];
    int damage;
    int i, j, availableMoves = 0;
    int attack = 0;
    int isCommandValid = 0;
    int selectedCharacter = 0;
    char characterName = NULL;
    srand(time(NULL));

    //this is the turn of the player
    if (turn == playerTurn) {
        char direction = NULL;
        do {
            int status;
            int currentMoves = 0;
            printf("Brave adventurer the chance to move towards or to attack the enemy has come!\n");
            //The way you move is like this "[character]>[direction][number in direction]"
            //the way you attack is like this "[character]>A*[cell you want to target]"
            //The maximum number of moves of the characters is
            //barbarian:8
            //dwarf:6
            //elf:12
            //wizard:10

            //todo: there is a bug with the buffer and the \n on every other user input
            readUserMovement(move, &status);
            if (status == invalidTurn)
                continue;
            if (status == giveUpTurn)
                return;
            for (i = 0; i < gameBoard->CharacterCount; i++) {
                if (move[0] == gameBoard->characters[i].name) {
                    selectedCharacter = i;
                    switch (toupper(move[0])) {
                        case 'B':
                            availableMoves = 8;
                            characterName = 'B';
                            break;
                        case 'D':
                            availableMoves = 6;
                            characterName = 'D';
                            break;
                        case 'E':
                            availableMoves = 12;
                            characterName = 'E';
                            break;
                        case 'W':
                            availableMoves = 10;
                            characterName = 'W';
                            break;
                    }
                }
            }
            i = firstMoveDirectionIndex;

            //todo:
            if (move[1] != '>') {
                isCommandValid = 1;
            }

            // player attacks
            if (strstr(move, "A*")) {
                if (isalpha(move[i + 2]) && isdigit(move[i + 3])) {
                    int row = toupper(move[i]) - 'A';
                    int col = move[i + 1] - '0';
                    int dx = row - gameBoard->characters[selectedCharacter].row;
                    int dy = col - gameBoard->characters[selectedCharacter].col;
                    if (move[0] == 'B') {
                        for (j = 0; j < 4; j++) {
                            if (Barbarian[j].x == dx && Barbarian[j].y == dy) {
                                attack = 1;
                            }
                        }
                    } else if (move[0] == 'D') {
                        for (j = 0; j < 8; j++) {
                            if (Dwarf[j].x == dx && Dwarf[j].y == dy) {
                                attack = 1;
                            }
                        }
                    } else if (move[0] == 'E' || move[0] == 'W') {
                        for (j = 0; j < 4; j++) {
                            if (Barbarian[j].x == dx && Barbarian[j].y == dy)
                                printf("The Elf character cannot attack in front of him\n");
                            else if ((dx == 0 || dy == 0) && lineOfSight(
                                         gameBoard->characters[selectedCharacter].row,
                                         gameBoard->characters[selectedCharacter].col, row, col, board)) {
                                attack = 1;
                            }
                        }
                    }
                }
            }
            // player moves
            else {
                int hitAnotherEntity = 0;

                bool hasNextMove = move[i] && availableMoves > 0;
                bool isMoveValid = isalpha(move[i]) && isdigit(move[i + 1]) && (
                                       move[i] == 'U' || move[i] == 'D' || move[i] == 'L' || move[i] == 'R');
                while (hasNextMove && isMoveValid) {
                    printf("The adventurer's troop will now start their actions\n");
                    direction = toupper(move[i]);

                    int oldRow = gameBoard->characters[selectedCharacter].row;
                    int oldCol = gameBoard->characters[selectedCharacter].col;
                    switch (direction) {
                        case 'U':
                            currentMoves = move[i + 1] - '0';
                            if (gameBoard->characters[selectedCharacter].row - currentMoves < 0) {
                                printf("Your character cannot move there\n");
                                isCommandValid = 1;
                                break;
                            }
                            if (board[gameBoard->characters[selectedCharacter].row - currentMoves][gameBoard->characters
                                    [selectedCharacter].col] != '.') {
                                hitAnotherEntity = 1;
                                break;
                            }
                            availableMoves -= currentMoves;
                            gameBoard->characters[selectedCharacter].row -= currentMoves;
                            board[oldRow][oldCol] = '.';
                            board[gameBoard->characters[selectedCharacter].row][gameBoard->characters[selectedCharacter]
                                .col] = characterName;

                            break;
                        case 'D':
                            currentMoves = move[i + 1] - '0';
                            if (gameBoard->characters[selectedCharacter].row + currentMoves >= gameBoard->rooms[level].
                                Height) {
                                printf("Your character cannot move there\n");
                                isCommandValid = 1;
                                break;
                            }

                            if (board[gameBoard->characters[selectedCharacter].row + currentMoves][gameBoard->characters
                                    [selectedCharacter].col] != '.') {
                                hitAnotherEntity = 1;
                                break;
                            }

                            availableMoves -= currentMoves;
                            gameBoard->characters[selectedCharacter].row += currentMoves;
                            board[oldRow][oldCol] = '.';
                            board[gameBoard->characters[selectedCharacter].row][gameBoard->characters[selectedCharacter]
                                .col] = characterName;
                            break;
                        case 'L':
                            currentMoves = move[i + 1] - '0';
                            if (gameBoard->characters[selectedCharacter].col - currentMoves < 0) {
                                printf("Your character cannot move there\n");
                                isCommandValid = 1;
                                break;
                            }

                            if (board[gameBoard->characters[selectedCharacter].row][
                                    gameBoard->characters[selectedCharacter].col - currentMoves] != '.') {
                                hitAnotherEntity = 1;
                                break;
                            }

                            availableMoves -= currentMoves;
                            gameBoard->characters[selectedCharacter].col -= currentMoves;
                            board[oldRow][oldCol] = '.';
                            board[gameBoard->characters[selectedCharacter].row][gameBoard->characters[selectedCharacter]
                                .col] = characterName;
                            break;
                        case 'R':
                            currentMoves = move[i + 1] - '0';

                            if (gameBoard->characters[selectedCharacter].col + currentMoves >= gameBoard->rooms[level].
                                Width) {
                                printf("Your character cannot move there\n");
                                isCommandValid = 1;
                                break;
                            }

                            if (board[gameBoard->characters[selectedCharacter].row][
                                    gameBoard->characters[selectedCharacter].col + currentMoves] != '.') {
                                hitAnotherEntity = 1;
                                break;
                            }

                            availableMoves -= currentMoves;
                            gameBoard->characters[selectedCharacter].col += currentMoves;
                            board[oldRow][oldCol] = '.';
                            board[gameBoard->characters[selectedCharacter].row][gameBoard->characters[selectedCharacter]
                                .col] = characterName;
                            break;
                    }
                    if (hitAnotherEntity) {
                        printf("%s cannot go on top of other entities on the board!!\n", characterName);
                    }

                    //todo:
                    if (currentMoves > availableMoves) {
                        printf("Too many moves, try again\n");
                        isCommandValid = 1;
                    }

                    i += 2;
                    hasNextMove = move[i] && availableMoves > 0;
                    isMoveValid = isalpha(move[i]) && isdigit(move[i + 1]) && (
                                      move[i] == 'U' || move[i] == 'D' || move[i] == 'L' || move[i] == 'R');
                }

                if (availableMoves == 0) {
                    printf("The commands for this turn have ended\n");
                    isCommandValid = 1;
                }
            }
        } while (isCommandValid); //todo: should be 0
        if (attack == 1) {
            //Calling function of dice rolling for damage calculation
            const int damage = diceRoller(turn, &gameBoard, selectedCharacter);
            for (i = 0; i < gameBoard->RoomCount + 1; i++) {
                for (j = 0; j < gameBoard->MonsterCount; j++) {
                    if (gameBoard->rooms[i].monsters[j].hp - damage >= 0) {
                        gameBoard->rooms[i].monsters[j].hp -= damage;
                        board[gameBoard->rooms[i].monsters[j].row][gameBoard->rooms[i].monsters[j].col] =
                                '0' + gameBoard->rooms[i].monsters[j].hp;
                    } else if (gameBoard->rooms[i].monsters[j].hp - damage < 0) {
                        gameBoard->rooms[i].monsters[j].hp = 0;
                        board[gameBoard->rooms[i].monsters[j].row][gameBoard->rooms[i].monsters[j].col] = '0';
                    }
                    //the following checks if the hitpoints of the monster reach 0
                    //in which case the board will need to be changed currentMoves at that point
                    if (gameBoard->rooms[i].monsters[j].hp == 0)
                        board[gameBoard->rooms[i].monsters[j].row][gameBoard->rooms[i].monsters[j].col] = '.';
                }
            }
        }
    }

    //this is the turn of the enemy
    int posX = 0, posY = 0;
    availableMoves = 10;
    int currentMoves = 0;
    if (turn == computerTurn && gameBoard->rooms[room].monsters[entity].status == 1) {
        printf("The dark lord is preparing to make you face your downfall!\n");
        for (i = 0; i < rows; i++) {
            for (j = 0; j < cols; j++) {
                if (board[i][j] == 'B' || board[i][j] == 'D' || board[i][j] == 'E' || board[i][j] == 'W') {
                    posX = i;
                    posY = j;
                    characterName = board[i][j];
                    break;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (posX - gameBoard->rooms[room].monsters[entity].row == Barbarian[i].x && posY - gameBoard->rooms[
                    room].monsters[entity].col == Barbarian[i].y) {
                attack = 1;
            }
        }
        int mRow = gameBoard->rooms[room].monsters[entity].row, mCol = gameBoard->rooms[room].monsters[entity].col;

        if (availableMoves == 0)
            return;

        currentMoves = 1 + rand() % 10;


        for (int i = 0; i < availableMoves; i++) {

            bool shouldMoveHorizontally = (posY != mCol);
            bool shouldMoveVertically = (posX != mRow);

            if (shouldMoveHorizontally) {
                bool moveRight = (posY > mCol);
                int newCol = mCol + (moveRight ? 1 : -1);

                //check if the monster can attack
                for (int charCount = 0; charCount < gameBoard->CharacterCount; charCount++) {
                    if (newCol == gameBoard->characters[charCount].col && mRow == gameBoard->characters[charCount].row) {
                        attack = 1;
                        break;
                    }
                }
                if (attack) break;

                board[mRow][mCol] = '.';
                //check for obstacle
                if (newCol < 0 || newCol >= gameBoard->rooms[level].Width || board[mRow][newCol] != '.') {
                    bool moveUp = mRow > 0;
                    mRow = mRow + (moveUp ? -1 : 1);
                } else {
                    mCol = newCol;
                }
                board[mRow][mCol] = '0'+gameBoard->rooms[level].monsters[entity].hp;
            } else if (shouldMoveVertically) {
                bool moveUp = (posX < mRow);
                int newRow = (moveUp ? -1 : 1) + mRow;

                //check if the monster can attack
                for (int charCount = 0; charCount < gameBoard->CharacterCount; charCount++) {
                    if (newRow == gameBoard->characters[charCount].row && mCol == gameBoard->characters[charCount].col) {
                        attack = 1;
                        break;
                    }
                }
                if (attack)
                    break;

                board[mRow][mCol] = '.';
                //check for obstacle
                if (newRow < 0 || newRow >= gameBoard->rooms[level].Height || board[newRow][mCol] != '.') {
                    bool moveLeft = mCol > 0;
                    mCol = mCol + (moveLeft ? -1 : 1);
                } else {
                    mRow = newRow;
                }
                board[mRow][mCol] = '0'+gameBoard->rooms[level].monsters[entity].hp;
            }
        }

         if (attack == 1) {
              //Calling function of dice rolling
             damage=diceRoller(turn, &gameBoard, entity);
             if (board[posX][posY] == 'B') {
                 characterName='B';
             }else if (board[posX][posY] == 'D') {
                 characterName='D';
             }else if (board[posX][posY] == 'E') {
                 characterName='E';
             }else if (board[posX][posY] == 'W') {
                 characterName='W';
             }
             gameBoard->characters[characterName].hp -= damage;
         }

    }
}

int lineOfSight(int startRow, int startCol, int targetRow, int targetCol, char **board) {
    int rowDirection = 0;
    int colDirection = 0;
    if (targetRow > startRow) {
        rowDirection = 1;
    } else if (targetRow < startRow) {
        rowDirection = -1;
    }
    if (targetCol > startCol) {
        colDirection = 1;
    } else if (targetCol < startCol) {
        colDirection = -1;
    }
    int currentRow = startRow + rowDirection;
    int currentCol = startCol + colDirection;
    while (currentRow != targetRow || currentCol != targetCol) {
        if (board[currentRow][currentCol] != '.') {
            return 0;
        }
        currentRow += rowDirection;
        currentCol += colDirection;
    }

    return 1;
}

void readUserMovement(char *move, int *status) {
    // clear the buffer
    // int c;
    // while ((c = getchar()) != '\n' && c != EOF);
    fgets(move, 50,stdin);
    if (move == NULL) {
        *status = invalidTurn;
        return;
    }
    move[strcspn(move, "\n")] = '\0';

    if (move[0] == 'x' || move[0] == 'X') {
        printf("You have decided to give up on your turn\n");
        *status = giveUpTurn;
        return;
    }
    if (move[0] == 'q' || move[0] == 'Q') {
        printf("The program will now be closed\n");
        printf("Are you sure?(Y/N)\n");
        char answer;
        scanf("%c", &answer);
        int ch;
        while ((ch = getchar()) != '\n');

        if (answer == 'Y' || answer == 'y') {
            exit(1);
        }
        readUserMovement(move, &status);
        return;
    }
    *status = keepTurn;
    return;
}
