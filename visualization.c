#include <stdio.h>

int main() {

    printf("============================================\n");
    printf("                                    _____   \n");
    printf("   __          ___ _   _  ____  / ____|     \n");
    printf("   \\ \\        / (_) \\ | |/ ___ | (___    \n");
    printf("    \\ \\  /\\  / /| |  \\| | |  _   \\___ \\\n");
    printf("     \\ \\/  \\/ / | | |\\  | |_| | ____) | \n");
    printf("      \\  /\\  /  | | | \\ |\\____| |_____/ \n");
    printf("       \\/  \\/   |_|_|  \\_\\              \n");
    printf("                                            \n");
    printf("              R A C I N G   G A M E         \n");
    printf("                                            \n");
    printf("============================================\n");
    printf("          WELCOME TO THE RACE!              \n");
    printf("                                            \n");
    printf("     Two teams. Four cars. One finish line. \n");
    printf("                                            \n");
    printf("============================================\n");
    printf("                                            \n");
    printf("              1. START GAME                 \n");
    printf("              2. HOW TO PLAY                \n");
    printf("              3. EXIT                       \n");
    printf("                                            \n");
    printf("============================================\n");
    printf("\n");
    return 0;
}
void displayHowToPlay() {
    printf("============================================\n");
    printf("                HOW TO PLAY                 \n");
    printf("============================================\n");
    printf("1. Choose your difficulty and car.          \n");
    printf("2. Choose which car to move each turn.      \n");
    printf("3. Be careful of the extra tiles!           \n");
    printf("4. Have fun and good luck!                  \n");
    printf("============================================\n");
}
void displayGameOver() {
    printf("============================================\n");
    printf("                GAME OVER                   \n");
    printf("           you have lost the race!          \n");
    printf("============================================\n");
    printf("          Thank you for playing!            \n");
    printf("============================================\n");
}
void displayWinner(int team) {
    printf("============================================\n");
    printf("                Congratulations!            \n");
    printf("============================================\n");
    printf("            You have won the race!          \n");
    printf("============================================\n");
}
void chooseDifficulty() {
    printf("============================================\n");
    printf("                CHOOSE DIFFICULTY           \n");
    printf("============================================\n");
    printf("1. Easy\n");
    printf("2. Medium\n");
    printf("3. Hard\n");
    printf("============================================\n");
}
void chooseCar() {
    printf("============================================\n");
    printf("                CHOOSE CAR TO MOVE          \n");
    printf("============================================\n");
    printf("1. Car A\n");
    printf("2. Car B\n");
    printf("============================================\n");
}