#ifndef VISUALIZATION_H
#define VISUALIZATION_H

void clearConsole(void);
void waitForEnter(void);
void displayMenu(void);
void displayHowToPlay(void);
void displayGameOver(void);
void displayWinner(int team);
void chooseDifficulty(void);
void chooseCar(void);
void displayTrack(int track[], int trackLength, int playerCars[], int computerCars[]);
void displayTurn(int team);

#endif