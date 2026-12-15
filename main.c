#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "visualization.h"

//prasoma skaiciaus nuo min iki max
int ivestiSkaiciu(int min, int max) {
    int skaicius;

    printf("Your choice (%d-%d): ", min, max);
    while (scanf("%d", &skaicius) != 1 || skaicius < min || skaicius > max) {
        while (getchar() != '\n');
        printf("Wrong input, try again: ");
    }
    while (getchar() != '\n');   //isvalo likusi ENTER
    return skaicius;
}

//kauliukas
int metiKauliuka() {
    int ejimai[6] = {1, 3, 5, -1, -3, -5};

    return ejimai[rand() % 6];
}

//atsitiktinai parenkamas trasos ilgis 10-55
int nustatytiTrasosIlgi() {
    return 10 + rand() % 46;
}

//sukuria trasos tuscius langelius ir special(ypatingus)
void sukurtiTrasa(int trasa[], int ilgis) {
    int ejimai[6] = {1, 3, 5, -1, -3, -5};
    int i;

    //1. visi langeliai tusti
    for (i = 0; i < ilgis; i++) {
        trasa[i] = 0;
    }

    //2. kas penktas(20% sansas, kad bus spec.) langelis yra specialus neskaitant finiso ir starto langelio
    for (i = 1; i < ilgis - 1; i++) {
        if (rand() % 5 == 0) {
            trasa[i] = ejimai[rand() % 6];
        }
    }
}

//grazina nauja masinos vieta: pajuda per kauliuka ir per ypatinga langeli(jeigu ant jo sustojo)
int pajudintiMasina(int trasa[], int ilgis, int vieta, int kauliukas) {
    int finisas = ilgis - 1;

    vieta = vieta + kauliukas;
    if (vieta < 0) {
        vieta = 0;
    }
    if (vieta >= finisas) {
        return finisas;
    }

    vieta = vieta + trasa[vieta];   //ypatingo langelio ejimas
    if (vieta < 0) {
        vieta = 0;
    }
    if (vieta > finisas) {
        vieta = finisas;
    }
    return vieta;
}

//kompiuteris parenka masina (0 arba 1)
// sunkumas: 1 = lengva (atsitiktinai), 2 = vidutine (puse karte gerai), 3 = sunki (visada gerai)
int kompiuterioMasina(int trasa[], int ilgis, int masinos[], int kauliukas, int sunkumas) {
    int renkasiAtsitiktinai = 0;   // 1 = renkasi atsitiktinai, 0 = renkasi protingai
    int pirma, antra;

    //1. Patikriname ar kompiuteris renkasi atsitiktinai ar protingai pagal sunkuma
    if (sunkumas == 1) {
        renkasiAtsitiktinai = 1;               // lengva: visada atsitiktinai
    }
    if (sunkumas == 2 && rand() % 2 == 0) {
        renkasiAtsitiktinai = 1;               // vidutine: puse kartu atsitiktinai
    }
    // sunki (3): renkasiAtsitiktinai lieka 0, visada renkasi protingai

    // 2. Atsitiktinis pasirinkimas
    if (renkasiAtsitiktinai == 1) {
        return rand() % 2;                     // atsitiktinai 0 arba 1
    }

    // 3. Protingas pasirinkimas: kuri mašina po ėjimo bus toliau?
    pirma = pajudintiMasina(trasa, ilgis, masinos[0], kauliukas);
    antra = pajudintiMasina(trasa, ilgis, masinos[1], kauliukas);

    if (antra > pirma) {
        return 1;                              // antra masina bus toliau
    }
    return 0;                                  // pirma masina bus toliau (arba vienodai)
}

//valdo visa zaidima iki finiso
void zaisti() {
    int trasa[55];
    int zaidejas[2] = {0, 0};       // zaidėjo masinos A ir B
    int kompiuteris[2] = {0, 0};    // kompiuterio masinos C ir D
    int ilgis = nustatytiTrasosIlgi();
    int finisas = ilgis - 1;
    int sunkumas, kauliukas, masina;

    sukurtiTrasa(trasa, ilgis);

    chooseDifficulty();
    sunkumas = ivestiSkaiciu(1, 3);

    while (1) { //ciklas baigiasi tik per return, kai kas nors pasiekia finisa
        // --- zaidejo ejimas ---

        displayTurn(1);
        displayTrack(trasa, ilgis, zaidejas);

        printf("COMPUTER: Car C on tile %d, Car D on tile %d (finish: %d)\n",
               kompiuteris[0], kompiuteris[1], finisas);

        printf("\nPress ENTER to roll the dice...");
        getchar();

        kauliukas = metiKauliuka();
        printf("You rolled: %d\n", kauliukas);

        chooseCar();
        masina = ivestiSkaiciu(1, 2) - 1;

        zaidejas[masina] = pajudintiMasina(trasa, ilgis, zaidejas[masina], kauliukas);

        printf("Car %c is now on tile %d.\n", 'A' + masina, zaidejas[masina]);

        if (zaidejas[masina] == finisas) {
            displayWinner(1);
            return;
        }

        // ---- kompiuterio ejimas ----
        displayTurn(2);

        kauliukas = metiKauliuka();
        masina = kompiuterioMasina(trasa, ilgis, kompiuteris, kauliukas, sunkumas);

        kompiuteris[masina] = pajudintiMasina(trasa, ilgis, kompiuteris[masina], kauliukas);

        printf("Computer rolled %d and moved car %c to tile %d.\n",
               kauliukas, 'C' + masina, kompiuteris[masina]);

        if (kompiuteris[masina] == finisas) {
            displayGameOver();
            return;
        }
    }
}

int main() {
    int pasirinkimas; //saugomas meniu

    srand(time(0));   //skirtas, kad kiekviena karta butu nauja trasa

    do {
        printf("\n1. START GAME\n2. HOW TO PLAY\n3. EXIT\n");
        pasirinkimas = ivestiSkaiciu(1, 3);

        if (pasirinkimas == 1) {
            zaisti();
        } else if (pasirinkimas == 2) {
            displayHowToPlay();
        }
    } while (pasirinkimas != 3);

    return 0;
}
