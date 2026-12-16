/* ============================================================
 * ordinamento.h  --  I 5 algoritmi di ordinamento del corso
 *                    (slide 19-ordinamento)
 * ------------------------------------------------------------
 * Versione GENERICA: lavora su element e usa compare()
 *   -> ordina in modo che compare(v[i], v[i+1]) <= 0
 *   -> per cambiare criterio (crescente/decrescente/piu' campi)
 *      modifica SOLO compare() in element.c
 * Versione INT: identica alle slide, per vettori di interi.
 *
 *  Algoritmo     | Caso peggiore | Caso migliore | Note
 *  naiveSort     | O(N^2/2)      | O(N^2/2)      | spesso VIETATO all'esame
 *  bubbleSort    | O(N^2/2)      | O(N)          | si ferma se gia' ordinato
 *  insertSort    | O(N^2/2)      | O(N)          | buono se quasi ordinato
 *  mergeSort     | O(N log N)    | O(N log N)    | serve vettore d'appoggio
 *  quickSort     | O(N^2)        | O(N log N)    | dipende dal pivot
 * ============================================================ */
#ifndef ORDINAMENTO_H
#define ORDINAMENTO_H

#include "element.h"

/* ---------- versione generica (element + compare) ---------- */
void scambia(element* a, element* b);

int  trovaPosMax(element v[], int n);          /* usata da naiveSort */
void naiveSort(element v[], int n);

void bubbleSort(element v[], int n);

void insOrd(element v[], int pos);             /* usata da insertSort */
void insertSort(element v[], int n);

void merge(element v[], int i1, int i2, int fine, element vout[]);
void mergeSortR(element v[], int first, int last, element vout[]);  /* come slide */
void mergeSort(element v[], int n);            /* comodo: alloca e libera vout da solo */

void quickSortR(element a[], int iniz, int fine);
void quickSort(element a[], int dim);

/* ---------- versione per vettori di int (codice delle slide) ---------- */
void scambiaInt(int* a, int* b);
int  trovaPosMaxInt(int v[], int n);
void naiveSortInt(int v[], int n);
void bubbleSortInt(int v[], int n);
void insOrdInt(int v[], int pos);
void insertSortInt(int v[], int n);
void mergeInt(int v[], int i1, int i2, int fine, int vout[]);
void mergeSortRInt(int v[], int first, int last, int vout[]);
void mergeSortInt(int v[], int n);
void quickSortRInt(int a[], int iniz, int fine);
void quickSortInt(int a[], int dim);

/* ---------- ordina: la funzione "contenitore" delle soluzioni (17 prove su 36) ----------
 * void ordina(Ordine* v, int dim)  ->  ordina il vettore secondo compare (con mergeSort).
 * Se il testo vieta un algoritmo o ne chiede uno preciso, cambia la riga dentro ordina().
 * Per "da una lista restituisci un vettore ordinato" vedi ordinaLista() in utility.h */
void ordina(element v[], int dim);

/* ---------- ricerca su vettore ORDINATO con compare ---------- */
int ricercaBinaria(element v[], int dim, element x);   /* indice, -1 se assente */

#endif
