/* ============================================================
 * utility.h  --  Funzioni ricorrenti nelle soluzioni d'esame
 * (analisi di 36 prove di programmazione 2020-2026)
 * ============================================================ */
#ifndef UTILITY_H
#define UTILITY_H

#include "element.h"
#include "list.h"
#include "ordinamento.h"

/* ---------- LETTURA DA FILE (in 34 prove su 36) ---------- */
/* File -> lista (cons in testa: ordine INVERSO rispetto al file) */
list     leggiLista(const char* fileName);
/* File -> lista nello stesso ordine del file */
list     leggiListaInOrdine(const char* fileName);
/* File -> vettore dinamico: conta, rewind, malloc, rilegge (in 30 prove su 36) */
element* leggiVettore(const char* fileName, int* dim);

/* Come readField (element.h) ma con limite di lunghezza maxLen.
 * Legge caratteri fino a sep (o '\n' o EOF), li mette in buffer con '\0'.
 * Per stringhe CON SPAZI, es. "Mario Rossi;..." -> leggiCampo(fp, nome, 50, ';')
 * Restituisce l'ultimo carattere letto (sep, '\n' o EOF). */
int leggiCampo(FILE* fp, char buffer[], int maxLen, char sep);

/* ---------- VETTORI ---------- */
void     stampaVettore(element v[], int dim);
element* copiaVettore(element v[], int dim);
int      ricerca(element v[], int dim, element x);      /* lineare: indice o -1 (isEqual) */
int      posMin(element v[], int dim);                  /* secondo compare: il "primo" */
int      posMax(element v[], int dim);                  /* secondo compare: l'"ultimo" */
element* senzaDuplicati(element v[], int dim, int* dimOut);  /* tiene la 1a occorrenza */

/* Filtro: nuovo vettore/lista con gli elementi per cui cond(e) e' vero.
 * Uso: int costoso(element e) { return e.prezzo > 100; }
 *      element* r = filtraVettore(v, dim, costoso, &dimR);       */
element* filtraVettore(element v[], int dim, int (*cond)(element), int* dimOut);
list     filtraLista(list l, int (*cond)(element));
int      contaSe(element v[], int dim, int (*cond)(element));

/* Lista -> vettore ORDINATO (con ordina + compare): "restituisca un vettore ordinato".
 * Es. esame: Tennista* ordina(list tenniste, int* dim)  ->  return ordinaLista(tenniste, dim);
 * La lista NON viene modificata; il vettore va liberato con free. */
element* ordinaLista(list l, int* dim);
element* listaOrdinata(list l, int* dim);    /* stessa cosa (nome vecchio) */
/* Lista -> NUOVA lista ordinata secondo compare (la lista originale resta com'era) */
list     ordinaListaInLista(list l);

/* ---------- STRINGHE ---------- */
void maiuscolo(char s[]);
void minuscolo(char s[]);
int  contiene(char s[], char sub[]);        /* 1 se sub compare in s */
int  contaCarattere(char s[], char c);

#endif
