#include "utility.h"

/* ======================= FILE ======================= */
list leggiLista(const char* fileName) {
    list l = emptylist();
    element e;
    FILE* fp = fopen(fileName, "r");
    if (fp == NULL) {
        printf("Errore nell'apertura del file %s\n", fileName);
        return l;
    }
    while (leggiElemento(fp, &e))
        l = cons(e, l);
    fclose(fp);
    return l;
}

list leggiListaInOrdine(const char* fileName) {
    list l = leggiLista(fileName), r = reverse(l);
    freelist(l);
    return r;
}

element* leggiVettore(const char* fileName, int* dim) {
    element* v = NULL;
    element e;
    int i = 0;
    FILE* fp = fopen(fileName, "r");
    *dim = 0;
    if (fp == NULL) {
        printf("Errore nell'apertura del file %s\n", fileName);
        return NULL;
    }
    while (leggiElemento(fp, &e)) (*dim)++;      /* 1) conta */
    rewind(fp);                                  /* 2) torna all'inizio */
    v = (element*)malloc(sizeof(element) * (*dim > 0 ? *dim : 1));   /* 3) alloca */
    while (i < *dim && leggiElemento(fp, &e))    /* 4) rilegge */
        v[i++] = e;
    fclose(fp);
    return v;
}

int leggiCampo(FILE* fp, char buffer[], int maxLen, char sep) {
    int i = 0, ch = fgetc(fp);
    while (ch != sep && ch != '\n' && ch != EOF) {
        if (i < maxLen - 1) buffer[i++] = (char)ch;
        ch = fgetc(fp);
    }
    buffer[i] = '\0';
    return ch;
}

/* ======================= VETTORI ======================= */
void stampaVettore(element v[], int dim) {
    int i;
    for (i = 0; i < dim; i++) printElement(v[i]);
    printf("\n");
}

element* copiaVettore(element v[], int dim) {
    int i;
    element* c = (element*)malloc(sizeof(element) * (dim > 0 ? dim : 1));
    for (i = 0; i < dim; i++) c[i] = v[i];
    return c;
}

int ricerca(element v[], int dim, element x) {
    int i;
    for (i = 0; i < dim; i++)
        if (isEqual(v[i], x)) return i;
    return -1;
}

int posMin(element v[], int dim) {
    int i, p = 0;
    for (i = 1; i < dim; i++)
        if (compare(v[i], v[p]) < 0) p = i;
    return p;
}

int posMax(element v[], int dim) {
    int i, p = 0;
    for (i = 1; i < dim; i++)
        if (compare(v[i], v[p]) > 0) p = i;
    return p;
}

element* senzaDuplicati(element v[], int dim, int* dimOut) {
    int i;
    element* r = (element*)malloc(sizeof(element) * (dim > 0 ? dim : 1));
    *dimOut = 0;
    for (i = 0; i < dim; i++)
        if (ricerca(r, *dimOut, v[i]) == -1)
            r[(*dimOut)++] = v[i];
    return r;
}

element* filtraVettore(element v[], int dim, int (*cond)(element), int* dimOut) {
    int i, j = 0;
    element* r;
    *dimOut = contaSe(v, dim, cond);             /* prima conto, poi alloco giusto */
    r = (element*)malloc(sizeof(element) * (*dimOut > 0 ? *dimOut : 1));
    for (i = 0; i < dim; i++)
        if (cond(v[i])) r[j++] = v[i];
    return r;
}

list filtraLista(list l, int (*cond)(element)) {
    list r = emptylist();
    while (!empty(l)) {
        if (cond(head(l))) r = cons(head(l), r);
        l = tail(l);
    }
    return r;
}

int contaSe(element v[], int dim, int (*cond)(element)) {
    int i, n = 0;
    for (i = 0; i < dim; i++)
        if (cond(v[i])) n++;
    return n;
}

element* ordinaLista(list l, int* dim) {
    element* v = listToArray(l, dim);
    ordina(v, *dim);
    return v;
}

element* listaOrdinata(list l, int* dim) {
    return ordinaLista(l, dim);
}

list ordinaListaInLista(list l) {
    int dim;
    element* v = ordinaLista(l, &dim);
    list r = arrayToList(v, dim);
    free(v);
    return r;
}

/* ======================= STRINGHE ======================= */
void maiuscolo(char s[]) {
    int i;
    for (i = 0; s[i] != '\0'; i++)
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] = s[i] - 'a' + 'A';   /* stessa distanza da 'a' e da 'A' */
}

void minuscolo(char s[]) {
    int i;
    for (i = 0; s[i] != '\0'; i++)
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] = s[i] - 'A' + 'a';
}

int contiene(char s[], char sub[]) {
    return strstr(s, sub) != NULL;
}

int contaCarattere(char s[], char c) {
    int i, n = 0;
    for (i = 0; s[i] != '\0'; i++)
        if (s[i] == c) n++;
    return n;
}
