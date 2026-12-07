//6. Napisati program koji čita datoteku racuni.txt u kojoj su zapisani nazivi svih datoteka koji
//predstavljaju pojedini račun. Na početku svake datoteke je zapisan datum u kojem vremenu je
//račun izdat u formatu YYYY-MM-DD. Svaki sljedeći red u datoteci predstavlja artikl u formatu
//naziv, količina, cijena. Potrebno je formirati vezanu listu računa sortiranu po datumu. Svaki čvor
//vezane liste sadržava vezanu listu artikala sortiranu po nazivu artikla. Nakon toga potrebno je
//omogućiti upit kojim će korisnik saznati koliko je novaca sveukupno potrošeno na specifični
//artikl u određenom vremenskom razdoblju i u kojoj je količini isti kupljen  (slicno ispitnom pitanju)


//dodaj svoje funkcionalnosti npr najcesci artikl u nekom razdoblju,  iznos najranijeg racuna svake godine, ispisivanje, storno, izbacivanje

//racuni.txt -->/racun1.txt     ===> yyy - MM - DD
//              /racun2.txt          kruh  4  2,99
//                                  mlijeko 2  1,85

//usporedivanje datuma- oduzimanje

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Artikal;
struct Racun;
typedef struct Artikal* PositionArt;
typedef struct Racun* Position;

typedef struct Artikal {
	char naziv[100];
	int kolicina;
	double cijena;
	PositionArt next;
} Artikal;

typedef struct Datum {
	int godina;
	int mjesec;
	int dan;
} Datum;

typedef struct Racun {
	Datum datum;
	PositionArt artHead;   
	Position next;
} Racun;

int usporediDatume(Datum a, Datum b) {
	if (a.godina != b.godina) return a.godina - b.godina;
	if (a.mjesec != b.mjesec) return a.mjesec - b.mjesec;
	return a.dan - b.dan;
}


int citajDatum(FILE* f, Datum* d) {
	char linija[100];
	if (fgets(linija, 100, f) == NULL) return 0;
	if (sscanf(linija, "%d-%d-%d", &d->godina, &d->mjesec, &d->dan) != 3) return 0;
	return 1;
}

//!!!!
int citajArtikal(const char* linija, char* naziv, int* kolicina, double* cijena) {
	return sscanf(linija, "%s %d %lf", naziv, kolicina, cijena) == 3;
}


PositionArt stvoriArtikal(const char* naziv, int kolicina, double cijena) {
	PositionArt novi = (PositionArt)malloc(sizeof(Artikal));
	if (novi == NULL) return NULL;
	strcpy(novi->naziv, naziv);
	novi->kolicina = kolicina;
	novi->cijena = cijena;
	novi->next = NULL;
	return novi;
}

//umetni novi artikal po abecedi
void umetniArtikalSortirano(PositionArt head, PositionArt novi) {
	PositionArt p = head;
	while (p->next != NULL && strcmp(p->next->naziv, novi->naziv) < 0) { 
		p = p->next;
	}
	novi->next = p->next;
	p->next = novi;
}

Position stvoriRacun(Datum d) {
	Position novi = (Position)malloc(sizeof(Racun));
	if (novi == NULL) return NULL;
	novi->datum = d;
	novi->artHead = stvoriArtikal("", 0, 0); 
	novi->next = NULL;
	return novi;
}

//umetni novi racun po abecedi
void umetniRacunSortirano(Position head, Position novi) {
	Position p = head;
	while (p->next != NULL && usporediDatume(p->next->datum, novi->datum) < 0) {
		p = p->next;
	}
	novi->next = p->next;
	p->next = novi;
}

Position citajRacun(const char* imeDatoteke) {
	FILE* f = fopen(imeDatoteke, "r");
	if (f == NULL) {
		printf("Greska kod otvaranja datoteke %s\n", imeDatoteke);
		return NULL;
	}

	Datum d = { 0, 0, 0 };
	if (!citajDatum(f, &d)) {
		printf("Greska- datum u %s", imeDatoteke);
		fclose(f);
		return NULL;
	}

	Position racun = stvoriRacun(d);

	char linija[100];
	while (fgets(linija, 100, f) != NULL) {
		char naziv[100];
		int kolicina;
		double cijena;

		if (citajArtikal(linija, naziv, &kolicina, &cijena)) {
			umetniArtikalSortirano(racun->artHead, stvoriArtikal(naziv, kolicina, cijena));
		}
	}

	fclose(f);
	return racun;
}

void citajSveRacune(const char* imeDatoteke, Position head) {
	FILE* f = fopen(imeDatoteke, "r");
	if (f == NULL) {
		printf("Greska kod otvaranja datoteke %s", imeDatoteke);
		return;
	}

	char ime[100];
	while (fscanf(f, "%s", ime) == 1) {
		Position r = citajRacun(ime);
		if (r != NULL) {
			umetniRacunSortirano(head, r);
		}
	}

	fclose(f);
}

double iznosRacuna(Position r) {
	double suma = 0;
	for (PositionArt a = r->artHead->next; a != NULL; a = a->next) {
		suma += a->kolicina * a->cijena;
	}
	return suma;
}


void ispisiSve(Position head) {
	for (Position r = head->next; r != NULL; r = r->next) {
		printf("\nRacun: %d-%d-%d\n", r->datum.godina, r->datum.mjesec, r->datum.dan);
		for (PositionArt a = r->artHead->next; a != NULL; a = a->next) {
			printf("  %s  kol: %d  cijena: %.2f EUR\n", a->naziv, a->kolicina, a->cijena);
		}
		printf("  UKUPNO: %.2f", iznosRacuna(r));
	}
}

//pronadi artikl u nekom razdoblju
void upit(Position head, char* naziv, Datum od, Datum kraj) {
	double ukupnoNovca = 0;
	int ukupnoKolicina = 0;

	for (Position r = head->next; r != NULL; r = r->next) {
		if (usporediDatume(r->datum, od) >= 0 && usporediDatume(r->datum, kraj) <= 0) {
			for (PositionArt a = r->artHead->next; a != NULL; a = a->next) {
				if (strcmp(a->naziv, naziv) == 0) {
					ukupnoNovca += a->kolicina * a->cijena;
					ukupnoKolicina += a->kolicina;
				}
			}
		}
	}

	printf("Potroseno: %.2f, kolicina: %d\n", ukupnoNovca, ukupnoKolicina);
}


//funkcionalnost povrata
int uDane(Datum d) {
	return d.godina * 360 + d.mjesec * 30 + d.dan;
}


void povratArtikla(Position head, Datum datumRacuna, char* naziv, Datum danas) {
	Position p = head->next;
	while (p != NULL && usporediDatume(p->datum, datumRacuna) != 0) {
		p = p->next;
	}
	if (p == NULL) {
		printf("Nema racuna s tim datumom\n");
		return;
	}

	if (uDane(danas) - uDane(datumRacuna) > 30) {
		printf("Rok za povrat od 30 dana je istekao\n");
		return;
	}

	Position novi = stvoriRacun(danas);
	double vraceno = 0;

	for (PositionArt a = p->artHead->next; a != NULL; a = a->next) {
		umetniArtikalSortirano(novi->artHead, stvoriArtikal(a->naziv, a->kolicina, a->cijena));
		if (strcmp(a->naziv, naziv) == 0) {
			vraceno += a->kolicina * a->cijena;
		}
	}

	umetniArtikalSortirano(novi->artHead, stvoriArtikal("povrat", 1, -vraceno));

	umetniRacunSortirano(head, novi);
	printf("Vraceno kupcu: %.2f\n", vraceno);
}




int main() {
	Racun headRacun = { {0, 0, 0}, NULL, NULL };

	citajSveRacune("racuni.txt", &headRacun);
	ispisiSve(&headRacun);


	char naziv[100];
	Datum od, kraj;

	printf("Naziv artikla: ");
	scanf("%s", naziv);
	printf("Od (YYYY-MM-DD): ");
	scanf("%d-%d-%d", &od.godina, &od.mjesec, &od.dan);
	printf("Do (YYYY-MM-DD): ");
	scanf("%d-%d-%d", &kraj.godina, &kraj.mjesec, &kraj.dan);

	upit(&headRacun, naziv, od, kraj);


	Datum datumRacuna, danas;
	char vracen[100];

	printf("\nDatum racuna za povrat (YYYY-MM-DD): ");
	scanf("%d-%d-%d", &datumRacuna.godina, &datumRacuna.mjesec, &datumRacuna.dan);
	printf("Artikl koji se vraca: ");
	scanf("%s", vracen);
	printf("Danasnji datum (YYYY-MM-DD): ");
	scanf("%d-%d-%d", &danas.godina, &danas.mjesec, &danas.dan);

	povratArtikla(&headRacun, datumRacuna, vracen, danas);
	ispisiSve(&headRacun);

	return 0;
}