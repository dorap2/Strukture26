/*7. Napisati program koji pomoću vezanih listi (stabala) predstavlja strukturu direktorija.
Omogućiti unos novih direktorija i pod-direktorija, ispis sadržaja direktorija i
povratak u prethodni direktorij. Točnije program treba preko menija simulirati
korištenje DOS naredbi: 1- "md", 2 - "cd dir", 3 - "cd..", 4 - "dir" i 5 – izlaz.*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Dir {
    char ime[30];
    struct Dir* roditelj;   
    struct Dir* dijete;     
    struct Dir* sljedeci;   
};

struct Dir* novi(char* ime, struct Dir* roditelj) {
    struct Dir* d = malloc(sizeof(struct Dir));
    strcpy(d->ime, ime);
    d->roditelj = roditelj;  
    d->dijete = NULL;
    d->sljedeci = NULL;  
    return d;
}

int main() {
    struct Dir* korijen = novi("prvi_dir", NULL);
    struct Dir* trenutni = korijen;
    struct Dir* p; 
    char ime[30];
    int broj_naredbe;

    do {
        printf("\nTrenutni direktorij: %s", trenutni->ime);
        printf("\n1 - md\n2 - cd dir\n3 - cd..\n4 - dir\n5 - izlaz\n");
        printf("Odabir: ");
        scanf("%d", &broj_naredbe);

        switch (broj_naredbe) {
        //md
        case 1:                                 
            printf("Ime: ");
            scanf("%s", ime);

            // ubacivanje na pocetsk vezane liste
            p = novi(ime, trenutni);
            p->sljedeci = trenutni->dijete;
            trenutni->dijete = p;
            break;
        //cd dir
        case 2:       
            printf("Ime: ");
            scanf("%s", ime);

            p = trenutni->dijete;
            while (p != NULL && strcmp(p->ime, ime) != 0)
                p = p->sljedeci;

            if (p == NULL)
                printf("Greska- nije moguce pronaci direktorij\n");
            else
                trenutni = p;                  
            break;
        //dir
        case 4:
            printf("U %s:\n", trenutni->ime);
            for (p = trenutni->dijete; p != NULL; p = p->sljedeci)
                printf(" dir: %s\n", p->ime);
            break;
       
        //izlaz
        case 5:                                 
            printf("Kraj");
            break;

        default:
            printf("Krivi unos");
        }
    } while (broj_naredbe != 5);

    return 0;
}