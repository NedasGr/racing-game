#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "visualization.h"

#define MIN_TRACK 10   /* maziausias trasos ilgis */
#define MAX_TRACK 55   /* didziausias trasos ilgis */
#define CARS 2         /* kiek masinu turi kiekviena puse */

/* ---------- Pagalbines funkcijos ---------- */

/* Paprasius skaiciu nuo min iki max ima is zaidejo (kartoja, kol ivestas geras) */
int getNumber(int min, int max) {
    int number, result;

    while (1) {
        printf("Your choice (%d-%d): ", min, max);
        result = scanf("%d", &number);

        if (result == EOF) {
            exit(0);   /* ivedimas baigesi - uzdarom programa */
        }
        if (result == 1 && number >= min && number <= max) {
            return number;
        }

        /* neteisinga ivestis - isvalom ir bandom is naujo */
        while (getchar() != '\n');
        printf("Wrong input, try again.\n");
    }
}

/* Kauliukas: grazina skaiciu nuo -5 iki +5 (be nulio) */
int rollDice() {
    int dice = rand() % 10 - 5;   /* gauna -5 ... 4 */

    if (dice >= 0) {
        dice++;                   /* 0..4 tampa 1..5 */
    }
    return dice;
}

/* ---------- Trasa ---------- */

/* Sugeneruoja trasa: 0 = tuscias langelis, kitaip +1, +3, +5, -1, -3 arba -5 */
void createTrack(int track[], int length) {
    int specialTiles[6] = {1, 3, 5, -1, -3, -5};
    int i;

    for (i = 0; i < length; i++) {
        track[i] = 0;
    }

    /* pirmas (startas) ir paskutinis (finisas) langeliai lieka tusti */
    for (i = 1; i < length - 1; i++) {
        if (rand() % 4 == 0) {   /* apie kas ketvirtas langelis ypatingas */
            track[i] = specialTiles[rand() % 6];
        }
    }
}

/* ---------- Masinu judejimas ---------- */

/* Grazina nauja masinos pozicija po kauliuko metimo ir ypatingo langelio efekto */
int moveCar(int track[], int length, int position, int dice) {
    int finish = length - 1;
    int newPosition = position + dice;

    if (newPosition < 0) {
        newPosition = 0;               /* atgal uz starto neisim */
    }
    if (newPosition >= finish) {
        return finish;                 /* pasiekta finisa */
    }

    newPosition = newPosition + track[newPosition];   /* ypatingo langelio efektas */

    if (newPosition < 0) {
        newPosition = 0;
    }
    if (newPosition > finish) {
        newPosition = finish;
    }
    return newPosition;
}

/* Kompiuteris pasirenka, kuria masina judeti. Grazina 0 arba 1.
   difficulty: 1 = lengva (atsitiktinai), 2 = vidutine (puse atveju protingai), 3 = sunki (visada protingai) */
int chooseComputerCar(int track[], int length, int cars[], int dice, int difficulty) {
    int randomCar = rand() % CARS;
    int bestCar;

    /* "protingas" pasirinkimas - ta masina, kuri po ejimo bus toliausiai */
    if (moveCar(track, length, cars[0], dice) >= moveCar(track, length, cars[1], dice)) {
        bestCar = 0;
    } else {
        bestCar = 1;
    }

    if (difficulty == 1) {
        return randomCar;
    }
    if (difficulty == 2 && rand() % 2 == 0) {
        return randomCar;
    }
    return bestCar;
}

/* ---------- Zaidimas ---------- */

/* Parodo kompiuterio masinu vietas (displayTrack rodo tik zaidejo masinas) */
void showComputerCars(int cars[], int length) {
    printf("COMPUTER TEAM: Car C on tile %d, Car D on tile %d (finish: tile %d)\n",
           cars[0], cars[1], length - 1);
}

void playGame() {
    int track[MAX_TRACK];
    int playerCars[CARS] = {0, 0};     /* zaidejo masinos A ir B (abi pradeda nuo 0) */
    int computerCars[CARS] = {0, 0};   /* kompiuterio masinos C ir D */
    int length, difficulty, dice, car;

    /* pasiruosimas */
    length = MIN_TRACK + rand() % (MAX_TRACK - MIN_TRACK + 1);
    createTrack(track, length);

    chooseDifficulty();
    difficulty = getNumber(1, 3);

    /* pagrindinis ciklas - kartojasi, kol kas nors laimi */
    while (1) {

        /* ----- zaidejo ejimas ----- */
        displayTurn(1);
        displayTrack(track, length, playerCars);
        showComputerCars(computerCars, length);

        dice = rollDice();
        printf("\nYou rolled: %d\n", dice);

        chooseCar();
        car = getNumber(1, CARS) - 1;

        playerCars[car] = moveCar(track, length, playerCars[car], dice);
        printf("Car %c is now on tile %d.\n", 'A' + car, playerCars[car]);

        if (playerCars[car] == length - 1) {
            displayWinner(1);
            return;
        }

        /* ----- kompiuterio ejimas ----- */
        displayTurn(2);

        dice = rollDice();
        car = chooseComputerCar(track, length, computerCars, dice, difficulty);
        printf("Computer rolled %d and moves car %c.\n", dice, 'C' + car);

        computerCars[car] = moveCar(track, length, computerCars[car], dice);
        printf("Car %c is now on tile %d.\n", 'C' + car, computerCars[car]);

        if (computerCars[car] == length - 1) {
            displayGameOver();
            return;
        }
    }
}

/* ---------- Pagrindine programa ---------- */

int main() {
    int choice;

    srand((unsigned int)time(NULL));   /* kad kiekviena karta butu kitokia trasa */

    do {
        printf("\n===== RACING GAME =====\n");
        printf("1. START GAME\n");
        printf("2. HOW TO PLAY\n");
        printf("3. EXIT\n");
        choice = getNumber(1, 3);

        if (choice == 1) {
            playGame();
        } else if (choice == 2) {
            displayHowToPlay();
        }
    } while (choice != 3);

    return 0;
}