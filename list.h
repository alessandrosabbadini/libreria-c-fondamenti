/* ============================================================
 * list.h  --  ADT Lista (versione del corso + funzioni extra)
 * ============================================================ */
#ifndef LIST_H
#define LIST_H

#include "element.h"

typedef struct list_element {
    element value;
    struct list_element* next;
} item;

typedef item* list;
typedef int boolean;

/* ---- PRIMITIVE (identiche al list.h del corso) ---- */
list    emptylist(void);
boolean empty(list l);
list    cons(element e, list l);       /* inserimento IN TESTA */
element head(list l);
list    tail(list l);

void showlist(list l);                 /* stampa con printElement */
void freelist(list l);
int  member(element el, list l);       /* 1 se el e' nella lista (usa isEqual) */

/* ---- NON PRIMITIVE ---- */
int  length(list l);
list append(list l1, list l2);         /* copia di l1 seguita da l2 (l2 NON copiata: condivisa) */
list reverse(list l);                  /* NUOVA lista rovesciata */
list copy(list l);                     /* NUOVA lista, stesso ordine */
list insord(element el, list l);       /* versione ricorsiva del corso: usa l = insord(el, l);
                                          la parte dopo el e' CONDIVISA con la vecchia l:
                                          non fare freelist della vecchia lista */
list insord_p(element el, list l);     /* inserimento ordinato "in place" (modifica l) */
list deleteElem(element el, list l);   /* toglie (e libera) la 1a occorrenza di el */
list insertCoda(element el, list l);   /* inserimento IN CODA (mantiene ordine del file) */
element* cercaLista(element el, list l); /* puntatore all'elemento uguale, NULL se assente */

/* ---- conversioni lista <-> vettore ---- */
element* listToArray(list l, int* dim);       /* vettore dinamico (da liberare con free) */
list     arrayToList(element v[], int dim);   /* lista nello STESSO ordine del vettore */

#endif
