//5. Napisati program koji iz datoteke cita postfiks izraz i zatim koristenjem stoga racuna rezultat.
//Stog je potrebno realizirati preko vezane liste

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Cvor {
    double vrijednost;
    struct Cvor* sljedeci;
} Cvor;


//dodavanje na vrh stoga
int push(Cvor* glava, double vrijednost) {
    Cvor* novi = (Cvor*)malloc(sizeof(Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije\n");
        return 0;
    }

    novi->vrijednost = vrijednost;
    novi->sljedeci = glava->sljedeci;
    glava->sljedeci = novi;

    return 1;
}

//uklanjanje s vrha stoga
int pop(Cvor* glava, double* vrijednost) {
    if (glava->sljedeci == NULL) {
        printf("Greska- prazan stog\n");
        return 0;
    }

    Cvor* pomocni = glava->sljedeci;

    *vrijednost = pomocni->vrijednost;
    glava->sljedeci = pomocni->sljedeci;

    free(pomocni);

    return 1;
}

int izracunajIzraz(FILE* datoteka, double* rezultat) {
    Cvor glava = { 0, NULL };   //prazan cvor, stog prazan
    char znak[50];
    double a, b;

    while (fscanf(datoteka, "%s", znak) != EOF) {

        //broj ide na stog
        if (znak[0] >= '0' && znak[0] <= '9') {
            push(&glava, atof(znak));    //str u double
        }
        else {
            //ako je operator, skida 2 broja
            if (!pop(&glava, &b)) return 0;
            if (!pop(&glava, &a)) return 0;

            if (znak[0] == '+')
                push(&glava, a + b);
            if (znak[0] == '-')
                push(&glava, a - b);
            if (znak[0] == '*')
                push(&glava, a * b);
            if (znak[0] == '/')
                push(&glava, a / b);
        }
    }

    //uzmi rezultat
    return pop(&glava, rezultat);
}

int main() {
    FILE* datoteka;
    double rezultat;

    datoteka = fopen("postfixdatoteka.txt", "r");

    if (datoteka == NULL) {
        printf("Greska pri otvaranju datoteke\n");
        return 1;
    }

    if (izracunajIzraz(datoteka, &rezultat)) {
        printf("Rezultat: %f\n", rezultat);
    }

    fclose(datoteka);

    return 0;
}