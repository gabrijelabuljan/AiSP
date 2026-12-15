#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct Stog* pozicija;
typedef struct Stog {
	int broj;
	pozicija next;
}stog;

int push(pozicija p,int x) {
	pozicija q;
	q = (pozicija)malloc(sizeof(stog));
	if (q == NULL) {
		printf("Greska pri alokaciji memorije!\n");
		return -1;
	}
	q->broj = x;
	q->next = p->next;
	p->next = q;
	return 0;
}

int pop(pozicija p) {
	pozicija temp;
	int x;
	if (p->next == NULL) {
		printf("Stog je prazan!\n");
		return -1;
	}
	else {
		temp = p->next;
		x = temp->broj;
		p->next = temp->next;
		free(temp);
	}
	return x;
}

int main() {
	stog head;
	head.next = NULL;
	FILE* fp;
	fp = fopen("postfiks.txt", "r");
	if (fp == NULL) {
		printf("Greska pri otvaranju datoteke!\n");
		return -1;
	}
	int a, b,x,rezultat;
	char c;
	while (fscanf(fp," %c", &c) == 1) {
		if (isdigit(c) || c == '-') {
			int predznak = 1;
			if (c == '-') {
				if (fscanf(fp, "%c", &c) != 1) {
					b = pop(&head);
					a = pop(&head);
					push(&head, a - b);
					break;
				}

				if (c == ' ' || c == '\n' || c == '\t') {
					b = pop(&head);
					a = pop(&head);
					push(&head, a - b);
					continue;
				}
				else {
					predznak = -1;
				}
			}
			x = c - '0';
			while (fscanf(fp,"%c", &c) == 1 && isdigit(c)) {
				x = x * 10 + (c - '0');
			}
			x = x * predznak;
			push(&head, x);
		}else if (c == '+' || c == '*' || c == '/') {
			b = pop(&head);
			a = pop(&head);
			switch (c) {
			case '+':
				rezultat = a + b;
				break;
			case '*':
				rezultat = a * b;
				break;
			case '/':
				if (b == 0) {
					printf("Dijeljenje s nulom!\n");
					fclose(fp);
					return -1;
				}
				rezultat = a / b;
				break;
			}
			push(&head, rezultat);
		}
	}
	if (head.next != NULL && head.next->next == NULL)
		printf("Rezultat postfiks izraza je: %d\n", pop(&head));
	else
		printf("Neispravan postfiks izraz!\n");
	fclose(fp);
	while (head.next != NULL) {
		pop(&head);
	}
	return 0;
}