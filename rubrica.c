//  rubrica telefonica
//  lista concatenata ordinata per cognome, salvata su file e ricaricata all'avvio
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#define SIZE 50
#define FILE_RUBRICA "rubrica.txt"

struct nodo {
	char cognome[SIZE];
	char nome [SIZE];
	char numero[SIZE];
	char mail[SIZE];
	struct nodo *nextPtr;
};

typedef struct nodo Nodo;
typedef Nodo *NodoPtr;


void menu(void);
int leggi(char *s, int n);
unsigned int leggi_scelta(void);
int numero_valido(const char *s);
void copia(char *dest, const char *src);
int leggi_contatto(char *cognome, char *nome, char *numero, char *mail);
int confronta(NodoPtr a, NodoPtr b);
void inserisci_in_ordine(NodoPtr *sPtr, NodoPtr newPtr);
int inserisci_nodo(NodoPtr *sPtr, const char *cognome, const char *nome, const char *numero, const char *mail);
void inserisci(NodoPtr *sPtr);
void stacca(NodoPtr *sPtr, NodoPtr target);
NodoPtr trova_contatto(NodoPtr sPtr, unsigned int temp, char *cognome);
NodoPtr caso_eliminazione(NodoPtr sPtr, char *cognome);
void elimina(NodoPtr *sPtr, unsigned int temp, char *cognome);
void cerca(NodoPtr sPtr);
void modifica(NodoPtr *sPtr, unsigned int temp, char *cognome);
void stampa_contatto(NodoPtr p);
void stampa(NodoPtr sPtr);
unsigned int numero_contatti_trovati(NodoPtr sPtr, char *cognome);
void carica_file(NodoPtr sPtr);
void leggi_file(NodoPtr *sPtr);
void libera(NodoPtr *sPtr);

int main(void)
{
	NodoPtr startPtr = NULL;

	char cognome[SIZE];

	unsigned int scelta = 0, temp;

	puts("\t\t\t\t\t    rubrica telefonica\n");

	leggi_file(&startPtr);

	while (scelta != 5)  {
		menu();
		printf("-");
		scelta = leggi_scelta();

		if (feof(stdin)) {          // Ctrl+D: si esce come con il 5
			puts("");
			break;
		}

		switch (scelta) {
			case 1:  {
				inserisci(&startPtr);
				carica_file(startPtr);
				stampa(startPtr);
				break;
			}
			case 2:  {
				printf("inserisci il cognome del contatto da eliminare: ");
				leggi(cognome, SIZE);

				temp = numero_contatti_trovati(startPtr, cognome);
				elimina(&startPtr, temp, cognome);
				carica_file(startPtr);
				stampa(startPtr);
				break;
			}
			case 3:  {
				cerca(startPtr);
				break;
			}
			case 4: {
				printf("inserisci il cognome del contatto da modificare: ");
				leggi(cognome, SIZE);

				temp = numero_contatti_trovati(startPtr, cognome);
				modifica(&startPtr, temp, cognome);
				carica_file(startPtr);
				stampa(startPtr);
				break;
			}
			case 5:  {
				break;
			}
			default: {
				puts("Opzione non valida. riprova.\n");
				break;
			}
		}
	}
	puts(" Fine. sei uscito dalla rubrica.\n");

	libera(&startPtr);
	return 0;
}


void menu(void) {

	puts("-scegli tra le varie opzioni: ");
	puts("    1 per inserire un numero di telefono nella rubrica.");
	puts("    2 per eliminare un numero di telefono dalla rubrica.");
	puts("    3 per cercare un contatto in rubrica.");
	puts("    4 per modificare un contatto in rubrica.");
	puts("    5 per terminare.");

}
//funzioni

// legge una riga da tastiera e toglie l'a capo finale.
// Se la riga e' piu' lunga del buffer il resto viene scartato,
// cosi' non finisce nella domanda successiva.
// Restituisce 0 se l'input e' finito (Ctrl+D).
int leggi(char *s, int n)
{
	int c;

	if (fgets(s, n, stdin) == NULL) {
		s[0] = '\0';
		return 0;
	}
	if (strchr(s, '\n') == NULL) {
		while ((c = getchar()) != '\n' && c != EOF)
			;
	}
	s[strcspn(s, "\r\n")] = '\0';
	return 1;
}

// legge la scelta del menu (0 se non e' un numero)
unsigned int leggi_scelta(void)
{
	char buf[SIZE];

	if (!leggi(buf, SIZE)) {
		return 0;
	}
	return (unsigned int) strtoul(buf, NULL, 10);
}

// il numero di telefono e' una stringa di cifre (con il + iniziale ammesso):
// salvato come stringa non perde lo zero iniziale dei fissi (es. 0934...)
int numero_valido(const char *s)
{
	if (*s == '+') {
		s++;
	}
	if (*s == '\0') {
		return 0;
	}
	for (; *s != '\0'; s++) {
		if (!isdigit((unsigned char) *s)) {
			return 0;
		}
	}
	return 1;
}

// copia una stringa in un campo del nodo senza mai superare SIZE
void copia(char *dest, const char *src)
{
	size_t len = strlen(src);

	if (len > SIZE - 1) {
		len = SIZE - 1;
	}
	memcpy(dest, src, len);
	dest[len] = '\0';
}

// chiede i dati di un contatto; restituisce 0 se l'input finisce a meta'
int leggi_contatto(char *cognome, char *nome, char *numero, char *mail)
{
	printf("inserisci il cognome: ");
	if (!leggi(cognome, SIZE)) {
		return 0;
	}
	while (cognome[0] == '\0') {
		printf("il cognome non puo' essere vuoto, riprova: ");
		if (!leggi(cognome, SIZE)) {
			return 0;
		}
	}

	printf("inserisci il nome: ");
	if (!leggi(nome, SIZE)) {
		return 0;
	}

	printf("inserisci il numero: ");
	if (!leggi(numero, SIZE)) {
		return 0;
	}
	while (!numero_valido(numero)) {
		printf("numero non valido (solo cifre, + iniziale ammesso), riprova: ");
		if (!leggi(numero, SIZE)) {
			return 0;
		}
	}

	printf("inserisci la mail: ");
	if (!leggi(mail, SIZE)) {
		return 0;
	}
	return 1;
}

// ordine alfabetico: per cognome e, a parita' di cognome, per nome
int confronta(NodoPtr a, NodoPtr b)
{
	int c = strcasecmp(a->cognome, b->cognome);

	if (c == 0) {
		c = strcasecmp(a->nome, b->nome);
	}
	return c;
}

// aggancia il nodo nella lista in ordine alfabetico
// (dopo gli eventuali contatti uguali, cosi' l'ordine del file si conserva)
void inserisci_in_ordine(NodoPtr *sPtr, NodoPtr newPtr)
{
	NodoPtr precPtr = NULL;
	NodoPtr currPtr = *sPtr;

	while ( currPtr != NULL && confronta(newPtr, currPtr) >= 0 ) {
		precPtr = currPtr;
		currPtr = currPtr->nextPtr;
	}
	if (precPtr == NULL) {
		newPtr->nextPtr = *sPtr;
		*sPtr = newPtr;
	}
	else {
		precPtr->nextPtr = newPtr;
		newPtr->nextPtr = currPtr;
	}
}

// crea un nuovo nodo con i dati e lo inserisce in ordine
int inserisci_nodo(NodoPtr *sPtr, const char *cognome, const char *nome, const char *numero, const char *mail)
{
	NodoPtr newPtr = malloc(sizeof(Nodo));
	if (newPtr == NULL) {
		puts("Errore: memoria esaurita.");
		return 0;
	}

	copia(newPtr->cognome, cognome);
	copia(newPtr->nome, nome);
	copia(newPtr->numero, numero);
	copia(newPtr->mail, mail);
	newPtr->nextPtr = NULL;

	inserisci_in_ordine(sPtr, newPtr);
	return 1;
}

void inserisci(NodoPtr *sPtr)
{
	char cognome[SIZE];
	char nome [SIZE];
	char numero[SIZE];
	char mail[SIZE];

	if (!leggi_contatto(cognome, nome, numero, mail)) {
		return;
	}
	if (inserisci_nodo(sPtr, cognome, nome, numero, mail)) {
		puts("\nContatto inserito.");
	}
}

// toglie il nodo dalla lista senza liberarlo
void stacca(NodoPtr *sPtr, NodoPtr target)
{
	NodoPtr precPtr = NULL;
	NodoPtr currPtr = *sPtr;

	while (currPtr != NULL && currPtr != target) {
		precPtr = currPtr;
		currPtr = currPtr->nextPtr;
	}
	if (currPtr == NULL) {
		return;
	}
	if (precPtr == NULL) {
		*sPtr = currPtr->nextPtr;
	}
	else {
		precPtr->nextPtr = currPtr->nextPtr;
	}
	currPtr->nextPtr = NULL;
}

// trova il contatto da eliminare o modificare: se c'e' un solo contatto
// con quel cognome e' lui, se ce ne sono di piu' si sceglie con il telefono
NodoPtr trova_contatto(NodoPtr sPtr, unsigned int temp, char *cognome)
{
	if (temp == 0) {
		puts("\nContatto non trovato.");
		return NULL;
	}
	if (temp == 1) {
		while (strcasecmp(cognome, sPtr->cognome) != 0) {
			sPtr = sPtr->nextPtr;
		}
		return sPtr;
	}
	return caso_eliminazione(sPtr, cognome);
}

// piu' contatti con lo stesso cognome: si mostrano e si sceglie con il telefono
NodoPtr caso_eliminazione(NodoPtr sPtr, char *cognome)
{
	NodoPtr aux;
	char telefono[SIZE];
	unsigned int i = 1;

	for (aux = sPtr; aux != NULL; aux = aux->nextPtr) {
		if (strcasecmp(cognome, aux->cognome) == 0) {
			printf("\n%u  contatto trovato\n", i);
			stampa_contatto(aux);
			i++;
		}
	}
	printf("\ninserisci il numero di telefono del contatto: ");
	if (!leggi(telefono, SIZE)) {
		return NULL;
	}

	for (aux = sPtr; aux != NULL; aux = aux->nextPtr) {
		if (strcasecmp(cognome, aux->cognome) == 0 && strcmp(telefono, aux->numero) == 0) {
			return aux;
		}
	}
	puts("\nElemento non trovato in lista");
	return NULL;
}

void elimina(NodoPtr *sPtr, unsigned int temp, char *cognome)
{
	NodoPtr target = trova_contatto(*sPtr, temp, cognome);

	if (target == NULL) {
		return;
	}
	stacca(sPtr, target);
	free(target);
	puts("\nContatto eliminato.");
}


void cerca(NodoPtr sPtr)
{
	char cognome[SIZE];
	unsigned int i = 1;

	if (sPtr == NULL) {
		puts("\nRubrica vuota.");
		return;
	}
	printf("inserisci il cognome del contatto da cercare: ");
	leggi(cognome, SIZE);

	while ( sPtr != NULL ) {

		if (strcasecmp(cognome, sPtr->cognome) == 0) {
			printf("\n%u Contatto trovato \n\n", i);
			stampa_contatto(sPtr);
			puts("------------");
			i++;
		}
		sPtr = sPtr->nextPtr;
	}
	if (i == 1) {
		puts("\nContatto non trovato.");
	}
}


// il contatto viene tolto dalla lista, riempito con i dati nuovi e
// reinserito in ordine (se cambia il cognome cambia anche la posizione).
// Se l'utente non completa i dati il contatto resta com'era.
void modifica(NodoPtr *sPtr, unsigned int temp, char *cognome)
{
	char nuovo_cognome[SIZE];
	char nome [SIZE];
	char numero[SIZE];
	char mail[SIZE];
	NodoPtr target = trova_contatto(*sPtr, temp, cognome);

	if (target == NULL) {
		return;
	}
	if (temp == 1) {
		puts("\ncontatto attuale:");
		stampa_contatto(target);
	}
	puts("\nmodifica il contatto.\n");
	if (!leggi_contatto(nuovo_cognome, nome, numero, mail)) {
		return;
	}

	stacca(sPtr, target);
	copia(target->cognome, nuovo_cognome);
	copia(target->nome, nome);
	copia(target->numero, numero);
	copia(target->mail, mail);
	inserisci_in_ordine(sPtr, target);
	puts("\nContatto modificato.");
}


void stampa_contatto(NodoPtr p)
{
	printf("-cognome:  %s\n", p->cognome);
	printf("-nome:     %s\n", p->nome);
	printf("-telefono: %s\n", p->numero);
	printf("-mail:     %s\n", p->mail);
}


void stampa(NodoPtr sPtr)
{
	if (sPtr == NULL) {
		puts("\nNon e' presente nessun elemento. Lista vuota.\n");
	}
	else {
		puts("\n---------------");
		puts("Rubrica contatti\n");

		while ( sPtr != NULL ) {
			stampa_contatto(sPtr);
			puts("");
			sPtr = sPtr->nextPtr;
		}
		puts("-------------------\n");
	}
}


unsigned int numero_contatti_trovati(NodoPtr sPtr, char *cognome)
{
	unsigned int a = 0;

	while( sPtr != NULL) {

		if(strcasecmp(cognome, sPtr->cognome) == 0) {

			a++;
		}
		sPtr = sPtr->nextPtr;
	}
	return a;
}


// salva tutta la rubrica su file (viene riscritto dopo ogni modifica)
void carica_file(NodoPtr sPtr)
{
	int i = 1;

	FILE *fp = fopen(FILE_RUBRICA, "w");

	if (fp == NULL) {
		puts("Errore il file non e' stato aperto correttamente.");
		return;
	}
	while(sPtr != NULL) {
		fprintf(fp, "%d^ contatto:\n\n", i);
		fprintf(fp, "cognome: %s\n", sPtr->cognome);
		fprintf(fp, "nome: %s\n", sPtr->nome);
		fprintf(fp, "telefono: %s\n", sPtr->numero);
		fprintf(fp, "mail: %s\n\n", sPtr->mail);
		sPtr = sPtr->nextPtr;
		i++;
	}
	fclose(fp);
}


// all'avvio rilegge il file scritto da carica_file e ricostruisce la lista
void leggi_file(NodoPtr *sPtr)
{
	char riga[2 * SIZE];
	char cognome[SIZE] = "";
	char nome[SIZE] = "";
	char numero[SIZE] = "";
	unsigned int n = 0;

	FILE *fp = fopen(FILE_RUBRICA, "r");

	if (fp == NULL) {               // prima esecuzione: il file non c'e' ancora
		return;
	}
	while (fgets(riga, sizeof riga, fp) != NULL) {
		riga[strcspn(riga, "\r\n")] = '\0';

		if (strncmp(riga, "cognome: ", 9) == 0) {
			copia(cognome, riga + 9);
		}
		else if (strncmp(riga, "nome: ", 6) == 0) {
			copia(nome, riga + 6);
		}
		else if (strncmp(riga, "telefono: ", 10) == 0) {
			copia(numero, riga + 10);
		}
		else if (strncmp(riga, "mail: ", 6) == 0) {      // la mail chiude il contatto
			if (cognome[0] != '\0' && inserisci_nodo(sPtr, cognome, nome, numero, riga + 6)) {
				n++;
			}
			cognome[0] = nome[0] = numero[0] = '\0';
		}
	}
	fclose(fp);

	if (n > 0) {
		printf("Caricati %u contatti da %s\n\n", n, FILE_RUBRICA);
	}
}


void libera(NodoPtr *sPtr)
{
	while (*sPtr != NULL) {
		NodoPtr tempPtr = *sPtr;
		*sPtr = (*sPtr)->nextPtr;
		free(tempPtr);
	}
}
