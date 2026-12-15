#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "visualization.h"

static int readMenuChoice(void) {
    int choice;
    int c;

    printf("Your choice (1-3): ");
    while (scanf("%d", &choice) != 1 || choice < 1 || choice > 3) {
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        printf("Wrong input, try again: ");
    }
    while ((c = getchar()) != '\n' && c != EOF) {
    }
    return choice;
}

int main(void) {
    int choice; // saugomas meniu

    srand((unsigned int)time(NULL)); // skirtas, kad kiekviena karta butu nauja trasa

    do {
        displayMenu();
        choice = readMenuChoice();

        if (choice == 1) {
            startGame();
        } else if (choice == 2) {
            showHowToPlay();
            waitForEnter();
        }
    } while (choice != 3);

    return 0;
}