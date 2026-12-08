#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
//7. Napisati program koji pomoću vezanih listi simulira rad :
//a) cirkularnog stoga(maksimalni broj elemenata na stogu definira korisnik kad se program
//pokrene),
//b) reda s prioritetom(prioritet može biti od 1 - 5 i generira se slučajno, a veći broj znači i veći
//prioritet).
//Napomena: Funkcija "push" sprema cijeli broj, slučajno generirani u opsegu od 10 - 100.

typedef struct Red* pozicija;
typedef struct Red {
    int broj;
    int prioritet;
    pozicija prev;
    pozicija next;
} red;

int enqueue(pozicija p, int x) {
    int min = 10, max = 100;
    pozicija q, zadnji, pocetak;

    for (int i = 0; i < x; i++) {
        q = (pozicija)malloc(sizeof(red));
        if (q == NULL) {
            printf("Greska pri alokaciji memorije.\n");
            return -1;
        }
        q->broj = (rand() % (max - min + 1)) + min;
        q->prioritet = 0;
        if (p->next == NULL) {
            q->next = q;
            q->prev = q;
            p->next = q;
        }
        else {
            pocetak = p->next;
            zadnji = pocetak->prev;
            q->next = pocetak;
            q->prev = zadnji;
            zadnji->next = q;
            pocetak->prev = q;
        }
    }

    return 0;
}

int ispis(pozicija p) {
    pozicija prvi = p->next;
    if (prvi == NULL) {
        return 0;
    }
    do {
        printf("%d %d\n", prvi->broj, prvi->prioritet);
        prvi = prvi->next;
    } while (prvi != p->next);

    return 0;
}

int dodajPrioritet(pozicija p) {
    pozicija q;
    int min = 1, max = 5;
    if (p->next == NULL) {
        return 0;
    }
    q = p->next;
    do {
        q->prioritet = (rand() % (max - min + 1)) + min;
        q = q->next;
    } while (q != p->next);

    return 0;
}

int sortiraniIspis(pozicija p) {
    pozicija prvi, max, temp;
    while (p->next != NULL) {
        prvi = p->next;
        max = prvi;
        do {
            if (prvi->prioritet > max->prioritet) {
                max = prvi;
            }
            prvi = prvi->next;
        } while (prvi != p->next);
        printf("%d %d\n", max->broj, max->prioritet);
        if (max->next == max) {
            p->next = NULL;
        }
        else {
            max->prev->next = max->next;
            max->next->prev = max->prev;

            if (p->next == max) {
                p->next = max->next;
            }
        }
        temp = max;
        free(temp);
    }

    return 0;
}

int main() {
    red head;
    head.next = NULL;
    head.prev = NULL;
    srand((unsigned)time(NULL));
    int velicina=0;
    printf("Unesite velicinu reda: ");
    scanf_s("%d", &velicina);
    enqueue(&head, velicina);
    printf("\nRed prije dodjele prioriteta:\n");
    ispis(&head);
    dodajPrioritet(&head);
    printf("\nRed nakon dodjele prioriteta:\n");
    ispis(&head);
    printf("Ispis reda po prioritetu:\n");
    sortiraniIspis(&head);  
    return 0;
}

