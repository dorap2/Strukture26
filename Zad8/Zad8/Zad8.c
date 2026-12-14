//8. Napisati program koji omogućava rad s binarnim stablom pretraživanja. Treba
//omogućiti unošenje novog elementa u stablo, ispis elemenata (inorder, preorder, postorder i
//level order), brisanje i pronalaženje nekog elementa.
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

struct cvor {
    int broj;
    struct cvor* lijevo;
    struct cvor* desno;
};

struct cvor* unesi(struct cvor* korijen, int broj) {
    if (korijen == NULL) {
        korijen = malloc(sizeof(struct cvor));
        korijen->broj = broj;
        korijen->lijevo = NULL;
        korijen->desno = NULL;
    }
    else if (broj < korijen->broj)
        korijen->lijevo = unesi(korijen->lijevo, broj);
    else if (broj > korijen->broj)
        korijen->desno = unesi(korijen->desno, broj);
    return korijen;
}

void inorder(struct cvor* korijen) {
    if (korijen != NULL) {
        inorder(korijen->lijevo);
        printf("%d ", korijen->broj);
        inorder(korijen->desno);
    }
}

void preorder(struct cvor* korijen) {
    if (korijen != NULL) {
        printf("%d ", korijen->broj);
        preorder(korijen->lijevo);
        preorder(korijen->desno);
    }
}

void postorder(struct cvor* korijen) {
    if (korijen != NULL) {
        postorder(korijen->lijevo);
        postorder(korijen->desno);
        printf("%d ", korijen->broj);
    }
}

int visina(struct cvor* korijen) {
    int l, d;
    if (korijen == NULL)
        return 0;
    l = visina(korijen->lijevo);
    d = visina(korijen->desno);
    if (l > d)
        return l + 1;
    else
        return d + 1;
}

void ispisiRazinu(struct cvor* korijen, int razina) {
    if (korijen == NULL)
        return;
    if (razina == 1)
        printf("%d ", korijen->broj);
    else {
        ispisiRazinu(korijen->lijevo, razina - 1);
        ispisiRazinu(korijen->desno, razina - 1);
    }
}

void levelOrder(struct cvor* korijen) {
    int i;
    int h = visina(korijen);
    for (i = 1; i <= h; i++)
        ispisiRazinu(korijen, i);
}

struct cvor* najmanji(struct cvor* korijen) {
    if (korijen == NULL)
        return NULL;
    if (korijen->lijevo == NULL)
        return korijen;
    return najmanji(korijen->lijevo);
}

struct cvor* trazi(struct cvor* korijen, int broj) {
    if (korijen == NULL)
        return NULL;
    if (broj < korijen->broj)
        return trazi(korijen->lijevo, broj);
    if (broj > korijen->broj)
        return trazi(korijen->desno, broj);
    return korijen;
}

struct cvor* obrisi(struct cvor* korijen, int broj) {
    struct cvor* pom;

    if (korijen == NULL)
        return NULL;

    if (broj < korijen->broj)
        korijen->lijevo = obrisi(korijen->lijevo, broj);
    else if (broj > korijen->broj)
        korijen->desno = obrisi(korijen->desno, broj);
    else {
        if (korijen->lijevo != NULL && korijen->desno != NULL) {
            pom = najmanji(korijen->desno);
            korijen->broj = pom->broj;
            korijen->desno = obrisi(korijen->desno, pom->broj);
        }
        else {
            pom = korijen;
            if (korijen->lijevo != NULL)
                korijen = korijen->lijevo;
            else
                korijen = korijen->desno;
            free(pom);
        }
    }
    return korijen;
}

int main() {
    struct cvor* korijen = NULL;
    int izbor, broj;

    do {
        printf("\n1 Unos\n");
        printf("2 Inorder\n");
        printf("3 Preorder\n");
        printf("4 Postorder\n");
        printf("5 Level order\n");
        printf("6 Brisanje\n");
        printf("7 Trazenje\n");
        printf("0 Izlaz\n");
        printf("Izbor: ");
        scanf("%d", &izbor);

        if (izbor == 1) {
            printf("Unesi broj: ");
            scanf("%d", &broj);
            korijen = unesi(korijen, broj);
        }
        else if (izbor == 2) {
            inorder(korijen);
            printf("\n");
        }
        else if (izbor == 3) {
            preorder(korijen);
            printf("\n");
        }
        else if (izbor == 4) {
            postorder(korijen);
            printf("\n");
        }
        else if (izbor == 5) {
            levelOrder(korijen);
            printf("\n");
        }
        else if (izbor == 6) {
            printf("Unesi broj: ");
            scanf("%d", &broj);
            korijen = obrisi(korijen, broj);
        }
        else if (izbor == 7) {
            printf("Unesi broj: ");
            scanf("%d", &broj);
            if (trazi(korijen, broj) != NULL)
                printf("Element postoji");
            else
                printf("Element ne postoji");
        }
    } while (izbor != 0);

    return 0;
}