# Rubrica telefonica in C

Rubrica telefonica da terminale scritta in C: il mio **esame finale di programmazione**. Le strutture dati sono gestite tutte a mano con **puntatori**: i contatti stanno in una **lista concatenata** tenuta sempre in ordine alfabetico.

| Concetto | Dove viene usato |
|---|---|
| **Struttura autoreferenziale** (`struct nodo` con `nextPtr`) | Ogni contatto punta al successivo |
| **Allocazione dinamica** (`malloc`, `free`) | Un nodo per ogni contatto, liberato quando si elimina e all'uscita |
| **Puntatore a puntatore** (`NodoPtr *sPtr`) | Le funzioni possono cambiare la testa della lista |
| **Inserimento ordinato** | Il nuovo contatto viene agganciato tra il precedente e il successivo |
| **Eliminazione con nodo precedente** | Il nodo viene staccato ricollegando il precedente al successivo |
| **File** (`fopen`, `fprintf`, `fgets`) | La rubrica viene salvata su `rubrica.txt` e ricaricata all'avvio |

Si compila e si usa da terminale.

---

## Indice

1. [Compilazione ed esecuzione](#compilazione-ed-esecuzione)
2. [Esempio](#esempio)
3. [La lista concatenata](#la-lista-concatenata)
4. [Contatti con lo stesso cognome](#contatti-con-lo-stesso-cognome)
5. [Il file della rubrica](#il-file-della-rubrica)
6. [Dettagli](#dettagli)
7. [Autore](#autore)

---

## Compilazione ed esecuzione

Serve solo `gcc` (o qualsiasi compilatore C):

```bash
make
./rubrica
```

oppure, senza `make`:

```bash
gcc -std=gnu99 -Wall -o rubrica rubrica.c
./rubrica
```

Il menu:

```
-scegli tra le varie opzioni:
    1 per inserire un numero di telefono nella rubrica.
    2 per eliminare un numero di telefono dalla rubrica.
    3 per cercare un contatto in rubrica.
    4 per modificare un contatto in rubrica.
    5 per terminare.
```

Dopo ogni inserimento, eliminazione o modifica la rubrica viene stampata e salvata. Si esce con `5` oppure con `Ctrl+D`.

## Esempio

Il repository contiene già `rubrica.txt` con **10 contatti di esempio** (inventati), che vengono caricati all'avvio:

```
					    rubrica telefonica

Caricati 10 contatti da rubrica.txt
```

Tra questi ci sono due contatti con lo stesso cognome (Rossi), due numeri fissi con lo zero iniziale e un numero con il prefisso internazionale, così si possono provare subito tutte le funzioni. Per partire con la rubrica vuota basta cancellare il file (`rm rubrica.txt`).

**Ricerca** (maiuscole e minuscole non contano):

```
-3
inserisci il cognome del contatto da cercare: rossi

1 Contatto trovato

-cognome:  Rossi
-nome:     Anna
-telefono: 0934567890
-mail:     anna.rossi@example.com
------------

2 Contatto trovato

-cognome:  Rossi
-nome:     Mario
-telefono: 3331234567
-mail:     mario.rossi@example.com
------------
```

**Inserimento:** il nuovo contatto finisce subito al suo posto in ordine alfabetico, poi la rubrica viene stampata e salvata (i puntini indicano i contatti omessi):

```
-1
inserisci il cognome: Ferrari
inserisci il nome: Paolo
inserisci il numero: 3459876123
inserisci la mail: paolo.ferrari@example.com

Contatto inserito.

---------------
Rubrica contatti

...

-cognome:  Esposito
-nome:     Chiara
-telefono: 3209876543
-mail:     chiara.esposito@example.com

-cognome:  Ferrari
-nome:     Paolo
-telefono: 3459876123
-mail:     paolo.ferrari@example.com

-cognome:  Greco
-nome:     Elena
-telefono: 0935123456
-mail:     elena.greco@example.com

...
```

## La lista concatenata

Ogni contatto è un nodo allocato con `malloc`:

```c
struct nodo {
	char cognome[SIZE];
	char nome [SIZE];
	char numero[SIZE];
	char mail[SIZE];
	struct nodo *nextPtr;
};

typedef struct nodo Nodo;
typedef Nodo *NodoPtr;
```

La lista è identificata da un solo puntatore, `startPtr`, che punta al primo nodo:

```
startPtr
   │
   ▼
┌─────────┐     ┌─────────┐     ┌─────────┐
│ Bianchi │ ──► │  Rossi  │ ──► │  Rossi  │ ──► NULL
│  Luca   │     │  Anna   │     │  Mario  │
└─────────┘     └─────────┘     └─────────┘
```

**Inserimento in ordine.** Si scorre la lista con due puntatori, `precPtr` e `currPtr`, finché non si trova il primo nodo che viene dopo il nuovo; il nuovo nodo viene agganciato in mezzo ai due:

```c
while ( currPtr != NULL && confronta(newPtr, currPtr) >= 0 ) {
	precPtr = currPtr;
	currPtr = currPtr->nextPtr;
}
if (precPtr == NULL) {          // va in testa: cambia startPtr
	newPtr->nextPtr = *sPtr;
	*sPtr = newPtr;
}
else {                          // va in mezzo o in coda
	precPtr->nextPtr = newPtr;
	newPtr->nextPtr = currPtr;
}
```

Per questo le funzioni ricevono `NodoPtr *sPtr`, cioè l'**indirizzo** di `startPtr`: quando il contatto va in testa, la funzione deve poter modificare il puntatore del `main`.

L'ordine è per cognome e, a parità di cognome, per nome, senza distinguere maiuscole e minuscole (`rossi` e `Rossi` sono lo stesso cognome).

**Eliminazione.** Si cerca il nodo tenendo traccia del precedente, poi lo si scavalca e lo si libera:

```
prima:   Bianchi ──► Rossi Anna ──► Rossi Mario ──► NULL
dopo:    Bianchi ──────────────────► Rossi Mario ──► NULL      free(Rossi Anna)
```

**Modifica.** Il contatto viene staccato dalla lista, riempito con i dati nuovi e reinserito: se cambia il cognome, cambia anche la sua posizione.

## Contatti con lo stesso cognome

Per eliminare o modificare si indica il cognome. Se c'è un solo contatto con quel cognome si agisce direttamente su di lui; se ce ne sono di più vengono mostrati tutti e si sceglie con il **numero di telefono**:

```
-2
inserisci il cognome del contatto da eliminare: rossi

1  contatto trovato
-cognome:  Rossi
-nome:     Anna
-telefono: 0934567890
-mail:     anna.rossi@example.com

2  contatto trovato
-cognome:  Rossi
-nome:     Mario
-telefono: 3331234567
-mail:     mario.rossi@example.com

inserisci il numero di telefono del contatto: 3331234567

Contatto eliminato.
```

Se il numero non corrisponde a nessuno dei contatti mostrati, la rubrica resta com'era.

## Il file della rubrica

Dopo ogni modifica la lista viene scritta su `rubrica.txt`, in un formato leggibile anche a occhio:

```
1^ contatto:

cognome: Bianchi
nome: Luca
telefono: 3471112233
mail: luca.bianchi@example.com

2^ contatto:

cognome: Bruno
nome: Alessandro
telefono: 3664443322
mail: alessandro.bruno@example.com

...
```

All'avvio il programma rilegge lo stesso file e ricostruisce la lista. Se il file non c'è si parte con la rubrica vuota.

## Dettagli

- Il **numero di telefono** è salvato come stringa e non come numero intero, così i fissi non perdono lo zero iniziale (`0934...`) e si può scrivere il prefisso internazionale (`+39...`). Sono accettate solo cifre, con il `+` iniziale facoltativo.
- L'input è letto una riga alla volta con `fgets`: se si scrive più dei 49 caratteri previsti per un campo, il resto viene scartato e non finisce nella domanda successiva.
- Il cognome non può essere vuoto.
- Se l'input finisce a metà di un inserimento o di una modifica (`Ctrl+D`), il contatto non viene salvato a metà: la rubrica resta com'era.
- All'uscita tutta la memoria viene liberata. Il programma è stato provato con **AddressSanitizer** e **UndefinedBehaviorSanitizer** (nessun errore, nessuna perdita di memoria):

```bash
gcc -std=gnu99 -g -fsanitize=address,undefined -o rubrica rubrica.c
```

## Autore

Gabriele Fiorino, 2021
