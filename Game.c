#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define SIZE 10

// Function prototypes
void displayMap(char map[SIZE][SIZE], int reveal);
void initializeStaticMaps(char map1[SIZE][SIZE], char map2[SIZE][SIZE]);
void processShot(char map[SIZE][SIZE], int *additionalTurn, int *remainingShips);
void waitForContinue();

// Display the map (reveal = 0 hides ships, reveal = 1 shows all)
void displayMap(char map[SIZE][SIZE], int reveal) {
    printf("   A B C D E F G H I J\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%2d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            if (reveal || map[i][j] == 'X' || map[i][j] == 'O') {
                printf("%c ", map[i][j]); // Show hits, misses, and revealed cells
            } else {
                printf(". "); // Hide ships and power-ups
            }
        }
        printf("\n");
    }
}

// Create two static maps with ships ('S') and power-ups ('P')
void initializeStaticMaps(char map1[SIZE][SIZE], char map2[SIZE][SIZE]) {
    // Fill both maps with empty cells
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            map1[i][j] = '.';
            map2[i][j] = '.';
        }
    }

    // Map 1: Place ships ('S') and power-ups ('P')
    map1[1][1] = map1[1][2] = map1[1][3] = map1[1][4] = 'S'; 
    map1[3][0] = map1[3][1] = map1[3][2] = 'S';             
    map1[6][6] = map1[6][7] = map1[6][8] = 'S';             
    map1[8][1] = map1[8][2] = 'S';                          
    map1[5][3] = map1[5][4] = 'S';                          
    map1[2][7] = map1[2][8] = 'S';                          
    map1[0][8] = 'S';                                       
    map1[5][1] = 'S';                                       
    map1[7][4] = 'S';                                       
    map1[9][9] = 'S';                                       
    map1[3][5] = map1[4][7] = map1[9][5] = 'P';             

    // Map 2: Place ships ('S') and power-ups ('P')
    map2[0][2] = map2[0][3] = map2[0][4] = map2[0][5] = 'S'; 
    map2[2][7] = map2[2][8] = map2[2][9] = 'S';              
    map2[5][3] = map2[5][4] = map2[5][5] = 'S';              
    map2[8][8] = map2[8][9] = 'S';                           
    map2[7][1] = map2[7][2] = 'S';                           
    map2[4][7] = map2[4][8] = 'S';                           
    map2[2][4] = 'S';                                        
    map2[3][0] = 'S';                                        
    map2[6][9] = 'S';                                        
    map2[9][3] = 'S';                                        
    map2[0][9] = map2[7][5] = map2[9][0] = 'P';              
}

// Process a player's shot
void processShot(char map[SIZE][SIZE], int *additionalTurn, int *remainingShips) {
    char col;
    int row;

    while (1) {
        printf("Enter your shot (e.g., A1): ");
        scanf(" %c%d", &col, &row);

        int colIndex = toupper(col) - 'A';
        int rowIndex = row - 1;

        // Validate input coordinates
        if (colIndex < 0 || colIndex >= SIZE || rowIndex < 0 || rowIndex >= SIZE) {
            printf("Invalid coordinates. Try again.\n");
            continue;
        }

        // Process the cell
        if (map[rowIndex][colIndex] == 'S') {
            printf("Hit! You sunk part of a ship. Keep going!\n");
            map[rowIndex][colIndex] = 'X'; // Mark hit
            (*remainingShips)--;
            *additionalTurn = 1;
            break;
        } else if (map[rowIndex][colIndex] == 'P') {
            printf("Power-up! You got an additional turn.\n");
            map[rowIndex][colIndex] = 'X'; // Mark as hit
            *additionalTurn = 1;
            break;
        } else if (map[rowIndex][colIndex] == '.') {
            printf("Miss!\n");
            map[rowIndex][colIndex] = 'O'; // Mark as miss
            *additionalTurn = 0;
            break;
        } else {
            printf("You already shot here. Try a different spot.\n");
        }
    }
}

// Wait for the player to press 'y' to continue
void waitForContinue() {
    char choice;
    do {
        printf("Press 'y' to continue: ");
        scanf(" %c", &choice);
    } while (tolower(choice) != 'y');
}

int main() {
    srand(time(NULL));

    char map1[SIZE][SIZE], map2[SIZE][SIZE], currentMap[SIZE][SIZE];
    initializeStaticMaps(map1, map2);

    int choice;
    printf("Welcome to our BattleShip Game.");
    do {
        printf("\nSelect Map you want to play (1 or 2): ");
        scanf("%d", &choice);
    } while (choice != 1 && choice != 2);

    memcpy(currentMap, (choice == 1) ? map1 : map2, SIZE * SIZE);

    int remainingShips = 20; // Total number of ship cells
    int additionalTurn = 0;

    while (remainingShips > 0) {
        displayMap(currentMap, 0);
        processShot(currentMap, &additionalTurn, &remainingShips);

        if (remainingShips == 0) {
            printf("Congratulations! You destroyed all the ships and won the game!\n");
            break;
        }

        if (!additionalTurn) {
            waitForContinue();
        }
    }

    return 0;
}