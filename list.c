#include "list.h"

/* ================= PRIMITIVE ================= */
list emptylist(void) { return NULL; }

boolean empty(list l) { return (l == NULL); }

list cons(element e, list l) {
    list t = (list)malloc(sizeof(item));
    t->value = e;
    t->next = l;
    return t;
}

element head(list l) {
    if (empty(l)) exit(-2);
    return l->value;
}

list tail(list l) {
    if (empty(l)) exit(-1);
    return l->next;
}

void showlist(list l) {
    while (!empty(l)) {
        printElement(head(l));
        l = tail(l);
    }
    printf("\n");
}

void freelist(list l) {
    list tmp;
    while (!empty(l)) {
        tmp = tail(l);
        free(l);
        l = tmp;
    }
}

int member(element el, list l) {
    while (!empty(l)) {
        if (isEqual(el, head(l))) return 1;
        l = tail(l);
    }
    return 0;
}

/* ================= NON PRIMITIVE ================= */
int length(list l) {
    int n = 0;
    while (!empty(l)) { n++; l = tail(l); }
    return n;
}

list append(list l1, list l2) {
    if (empty(l1)) return l2;
    return cons(head(l1), append(tail(l1), l2));
}

list reverse(list l) {
    list r = emptylist();
    while (!empty(l)) {
        r = cons(head(l), r);
        l = tail(l);
    }
    return r;
}

list copy(list l) {
    if (empty(l)) return l;
    return cons(head(l), copy(tail(l)));
}

list insord(element el, list l) {
    if (empty(l) || compare(el, head(l)) <= 0)
        return cons(el, l);
    return cons(head(l), insord(el, tail(l)));
}

list insord_p(element el, list l) {
    list pprec = NULL, patt = l, paux;
    while (patt != NULL && compare(el, patt->value) > 0) {
        pprec = patt;
        patt = patt->next;
    }
    paux = (list)malloc(sizeof(item));
    paux->value = el;
    paux->next = patt;
    if (pprec == NULL) return paux;      /* inserito in testa */
    pprec->next = paux;
    return l;
}

list deleteElem(element el, list l) {
    list pprec = NULL, patt = l;
    while (patt != NULL && !isEqual(el, patt->value)) {
        pprec = patt;
        patt = patt->next;
    }
    if (patt == NULL) return l;          /* non trovato */
    if (pprec == NULL) l = patt->next;   /* era in testa */
    else pprec->next = patt->next;
    free(patt);
    return l;
}

list insertCoda(element el, list l) {
    list p = l, n = cons(el, emptylist());
    if (empty(l)) return n;
    while (p->next != NULL) p = p->next;
    p->next = n;
    return l;
}

element* cercaLista(element el, list l) {
    while (!empty(l)) {
        if (isEqual(el, l->value)) return &(l->value);
        l = tail(l);
    }
    return NULL;
}

/* ================= CONVERSIONI ================= */
element* listToArray(list l, int* dim) {
    element* v;
    int i = 0;
    *dim = length(l);
    v = (element*)malloc(sizeof(element) * (*dim > 0 ? *dim : 1));
    while (!empty(l)) {
        v[i++] = head(l);
        l = tail(l);
    }
    return v;
}

list arrayToList(element v[], int dim) {
    list l = emptylist();
    int i;
    for (i = dim - 1; i >= 0; i--)       /* al contrario: cons mette in testa */
        l = cons(v[i], l);
    return l;
}
