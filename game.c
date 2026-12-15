#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "visualization.h"

#define MAX_TRACK_LENGTH 55
#define MIN_TRACK_LENGTH 10

static const int DICE_MOVES[6] = {1, 3, 5, -1, -3, -5};

static void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}
void waitForEnter(void) {
    int c;
    printf("\nPress ENTER to continue...");
    fflush(stdout);
    while ((c = getchar()) != '\n' && c != EOF) {
    }
    clearConsole();
}
// prasoma skaiciaus nuo min iki max
static int readIntInRange(int min, int max) {
    int value;
    printf("Your choice (%d-%d): ", min, max);
    while (scanf("%d", &value) != 1 || value < min || value > max) {
        clearInputBuffer();
        printf("Wrong input, try again: ");
    }
    clearInputBuffer(); // isvalo likusi ENTER
    return value;
}

// kauliukas
static int rollDice(void) {
    return DICE_MOVES[rand() % 6];
}

// atsitiktinai parenkamas trasos ilgis 10-55
static int randomTrackLength(void) {
    return MIN_TRACK_LENGTH + rand() % (MAX_TRACK_LENGTH - MIN_TRACK_LENGTH + 1);
}

// sukuria trasos tuscius langelius ir special(ypatingus)
static void generateTrack(int track[], int length) {
    int i;

    // 1. visi langeliai tusti
    for (i = 0; i < length; i++) {
        track[i] = 0;
    }

    // 2. kas penktas(20% sansas, kad bus spec.) langelis yra specialus neskaitant finiso ir starto langelio
    for (i = 1; i < length - 1; i++) {
        if (rand() % 5 == 0) {
            track[i] = DICE_MOVES[rand() % 6];
        }
    }
}

// grazina nauja masinos vieta: pajuda per kauliuka ir per ypatinga langeli(jeigu ant jo sustojo)
static int moveCar(int track[], int length, int position, int dice) {
    int finish = length - 1;

    position += dice;
    if (position < 0) {
        position = 0;
    }
    if (position >= finish) {
        return finish;
    }

    position += track[position]; // ypatingo langelio ejimas
    if (position < 0) {
        position = 0;
    }
    if (position > finish) {
        position = finish;
    }

    return position;
}

// kompiuteris parenka masina (0 arba 1)
// sunkumas: 1 = lengva (atsitiktinai), 2 = vidutine (puse karte gerai), 3 = sunki (visada gerai)
static int chooseComputerCar(int track[], int length, int cars[], int dice, int difficulty) {
    int randomChoice = 0; // 1 = renkasi atsitiktinai, 0 = renkasi protingai
    int firstAfter, secondAfter;

    // 1. Patikriname ar kompiuteris renkasi atsitiktinai ar protingai pagal sunkuma
    if (difficulty == 1) {
        randomChoice = 1; // lengva: visada atsitiktinai
    } else if (difficulty == 2 && rand() % 2 == 0) {
        randomChoice = 1; // vidutine: puse kartu atsitiktinai
    }
    // sunki (3): randomChoice lieka 0, visada renkasi protingai

    // 2. Atsitiktinis pasirinkimas
    if (randomChoice) {
        return rand() % 2; // atsitiktinai 0 arba 1
    }

    // 3. Protingas pasirinkimas: kuri mašina po ėjimo bus toliau?
    firstAfter = moveCar(track, length, cars[0], dice);
    secondAfter = moveCar(track, length, cars[1], dice);

    return (secondAfter > firstAfter) ? 1 : 0; // antra masina bus toliau, kitaip pirma (arba vienodai)
}

void showHowToPlay(void) {
    clearConsole();
    displayHowToPlay();
}

// valdo visa zaidima iki finiso
void startGame(void) {
    int track[MAX_TRACK_LENGTH];
    int playerCars[2] = {0, 0};   // zaidėjo masinos A ir B
    int computerCars[2] = {0, 0}; // kompiuterio masinos C ir D
    int length = randomTrackLength();
    int finish = length - 1;
    int difficulty, dice, carIndex;

    generateTrack(track, length);

    clearConsole();
    chooseDifficulty();
    difficulty = readIntInRange(1, 3);

    while (1) { // ciklas baigiasi tik per return, kai kas nors pasiekia finisa
        // --- zaidejo ejimas ---
        dice = rollDice();

        clearConsole();
        displayTrack(track, length, playerCars, computerCars);
        printf("You rolled: %d\n", dice);
        chooseCar();
        carIndex = readIntInRange(1, 2) - 1;

        playerCars[carIndex] = moveCar(track, length, playerCars[carIndex], dice);

        clearConsole();
        displayTrack(track, length, playerCars, computerCars);

        if (playerCars[carIndex] == finish) {
            clearConsole();
            displayWinner(1);
            waitForEnter();
            return;
        }

        // ---- kompiuterio ejimas ----
        dice = rollDice();
        carIndex = chooseComputerCar(track, length, computerCars, dice, difficulty);
        computerCars[carIndex] = moveCar(track, length, computerCars[carIndex], dice);

        clearConsole();
        displayTrack(track, length, playerCars, computerCars);

        if (computerCars[carIndex] == finish) {
            clearConsole();
            displayGameOver();
            waitForEnter();
            return;
        }
    }
}