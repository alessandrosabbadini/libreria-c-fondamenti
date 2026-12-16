/* ============================================================
 * element.h  --  TIPO DELL'ELEMENTO (da adattare all'esame)
 * ------------------------------------------------------------
 * All'esame cambia SOLO questo file e element.c:
 *   1) la struct (campi del testo)          -> typedef ... element
 *   2) compare()       criterio di ordinamento
 *   3) isEqual()       quando due elementi sono "lo stesso"
 *   4) leggiElemento() lettura di UNA riga dal file
 *   5) printElement()  stampa di un elemento
 * Tutto il resto (list, utility, ordinamento) e' generico.
 * ============================================================ */
#ifndef _ELEMENT_H
#define _ELEMENT_H

#define _CRT_SECURE_NO_WARNINGS   /* Visual Studio: niente warning su fscanf/strcpy */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define DIM_NOME 31   /* 30 caratteri + '\0' : ricordati sempre il +1 */

/* ESEMPIO (esame 07/01/2026): "11 Smartphone_Eco E 299.99 15" */
typedef struct {
    int   id;
    char  nome[DIM_NOME];
    char  tipo;
    float prezzo;
    int   quant;
} Prodotto;

typedef Prodotto element;

/* Funzione del professore (soluzioni 23/01/2025, 19/06/2025, 10/07/2025):
 * legge caratteri fino al separatore sep (es. ';' o '@'), li mette in buffer
 * con '\0' finale e restituisce l'ultimo carattere letto (sep, '\n' o EOF).
 * Serve per le stringhe CON SPAZI: "1 Isola d'Elba;Livorno V 10 3 120"  */
int  readField(char buffer[], char sep, FILE* f);

int  compare(element a, element b);        /* <0 se a va PRIMA di b, 0 se pari, >0 se dopo */
int  isEqual(element a, element b);        /* 1 se uguali (di solito stesso id/nome) */
int  isLess(element a, element b);         /* 1 se a va prima di b */
int  leggiElemento(FILE* fp, element* e);  /* 1 se ha letto un elemento, 0 altrimenti */
void printElement(element e);

#endif
