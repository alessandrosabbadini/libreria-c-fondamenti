#include "ordinamento.h"

/* ======================= GENERICA ======================= */
void scambia(element* a, element* b) {
    element tmp = *a;
    *a = *b;
    *b = tmp;
}

/* ---------------- NAIVE SORT ---------------- */
int trovaPosMax(element v[], int n) {
    int i, posMax = 0;
    for (i = 1; i < n; i++)
        if (compare(v[posMax], v[i]) < 0) posMax = i;
    return posMax;
}

void naiveSort(element v[], int n) {
    int p;
    while (n > 1) {
        p = trovaPosMax(v, n);
        if (p < n - 1) scambia(&v[p], &v[n - 1]);
        n--;
    }
}

/* ---------------- BUBBLE SORT ---------------- */
void bubbleSort(element v[], int n) {
    int i, ordinato = 0;
    while (n > 1 && !ordinato) {
        ordinato = 1;
        for (i = 0; i < n - 1; i++)
            if (compare(v[i], v[i + 1]) > 0) {
                scambia(&v[i], &v[i + 1]);
                ordinato = 0;
            }
        n--;
    }
}

/* ---------------- INSERT SORT ---------------- */
void insOrd(element v[], int pos) {
    int i = pos - 1;
    element x = v[pos];
    while (i >= 0 && compare(x, v[i]) < 0) {
        v[i + 1] = v[i];          /* crea lo spazio */
        i--;
    }
    v[i + 1] = x;                 /* inserisce l'elemento */
}

void insertSort(element v[], int n) {
    int k;
    for (k = 1; k < n; k++) insOrd(v, k);
}

/* ---------------- MERGE SORT ---------------- */
void merge(element v[], int i1, int i2, int fine, element vout[]) {
    int i = i1, j = i2, k = i1;
    while (i <= i2 - 1 && j <= fine) {
        if (compare(v[i], v[j]) <= 0) vout[k] = v[i++];   /* <= : stabile */
        else vout[k] = v[j++];
        k++;
    }
    while (i <= i2 - 1) { vout[k] = v[i++]; k++; }
    while (j <= fine)   { vout[k] = v[j++]; k++; }
    for (i = i1; i <= fine; i++) v[i] = vout[i];
}

void mergeSortR(element v[], int first, int last, element vout[]) {
    int mid;
    if (first < last) {
        mid = (last + first) / 2;
        mergeSortR(v, first, mid, vout);
        mergeSortR(v, mid + 1, last, vout);
        merge(v, first, mid + 1, last, vout);
    }
}

void mergeSort(element v[], int n) {
    element* vout;
    if (n < 2) return;
    vout = (element*)malloc(sizeof(element) * n);
    mergeSortR(v, 0, n - 1, vout);
    free(vout);
}

/* ---------------- QUICK SORT ---------------- */
void quickSortR(element a[], int iniz, int fine) {
    int i, j, iPivot;
    element pivot;
    if (iniz < fine) {
        i = iniz;
        j = fine;
        iPivot = fine;
        pivot = a[iPivot];
        do {    /* trova la posizione del pivot */
            while (i < j && compare(a[i], pivot) <= 0) i++;
            while (j > i && compare(a[j], pivot) >= 0) j--;
            if (i < j) scambia(&a[i], &a[j]);
        } while (i < j);
        /* posiziona il pivot */
        if (i != iPivot && compare(a[i], a[iPivot]) != 0) {
            scambia(&a[i], &a[iPivot]);
            iPivot = i;
        }
        /* ricorsione sulle sottoparti, se necessario */
        if (iniz < iPivot - 1) quickSortR(a, iniz, iPivot - 1);
        if (iPivot + 1 < fine) quickSortR(a, iPivot + 1, fine);
    }
}

void quickSort(element a[], int dim) {
    quickSortR(a, 0, dim - 1);
}

/* ---------------- ORDINA ---------------- */
void ordina(element v[], int dim) {
    mergeSort(v, dim);        /* oppure: quickSort(v, dim); bubbleSort(v, dim); insertSort(v, dim); */
}

/* ---------------- RICERCA BINARIA ---------------- */
int ricercaBinaria(element v[], int dim, element x) {
    int first = 0, last = dim - 1, med, c;
    while (first <= last) {
        med = (first + last) / 2;
        c = compare(x, v[med]);
        if (c == 0) return med;
        if (c < 0) last = med - 1;
        else first = med + 1;
    }
    return -1;
}

/* ======================= INT (slide) ======================= */
void scambiaInt(int* a, int* b) { int tmp = *a; *a = *b; *b = tmp; }

int trovaPosMaxInt(int v[], int n) {
    int i, posMax = 0;
    for (i = 1; i < n; i++)
        if (v[posMax] < v[i]) posMax = i;
    return posMax;
}

void naiveSortInt(int v[], int n) {
    int p;
    while (n > 1) {
        p = trovaPosMaxInt(v, n);
        if (p < n - 1) scambiaInt(&v[p], &v[n - 1]);
        n--;
    }
}

void bubbleSortInt(int v[], int n) {
    int i, ordinato = 0;
    while (n > 1 && !ordinato) {
        ordinato = 1;
        for (i = 0; i < n - 1; i++)
            if (v[i] > v[i + 1]) { scambiaInt(&v[i], &v[i + 1]); ordinato = 0; }
        n--;
    }
}

void insOrdInt(int v[], int pos) {
    int i = pos - 1, x = v[pos];
    while (i >= 0 && x < v[i]) { v[i + 1] = v[i]; i--; }
    v[i + 1] = x;
}

void insertSortInt(int v[], int n) {
    int k;
    for (k = 1; k < n; k++) insOrdInt(v, k);
}

void mergeInt(int v[], int i1, int i2, int fine, int vout[]) {
    int i = i1, j = i2, k = i1;
    while (i <= i2 - 1 && j <= fine) {
        if (v[i] < v[j]) vout[k] = v[i++];
        else vout[k] = v[j++];
        k++;
    }
    while (i <= i2 - 1) { vout[k] = v[i++]; k++; }
    while (j <= fine)   { vout[k] = v[j++]; k++; }
    for (i = i1; i <= fine; i++) v[i] = vout[i];
}

void mergeSortRInt(int v[], int first, int last, int vout[]) {
    int mid;
    if (first < last) {
        mid = (last + first) / 2;
        mergeSortRInt(v, first, mid, vout);
        mergeSortRInt(v, mid + 1, last, vout);
        mergeInt(v, first, mid + 1, last, vout);
    }
}

void mergeSortInt(int v[], int n) {
    int* vout;
    if (n < 2) return;
    vout = (int*)malloc(sizeof(int) * n);
    mergeSortRInt(v, 0, n - 1, vout);
    free(vout);
}

void quickSortRInt(int a[], int iniz, int fine) {
    int i, j, iPivot, pivot;
    if (iniz < fine) {
        i = iniz; j = fine; iPivot = fine; pivot = a[iPivot];
        do {
            while (i < j && a[i] <= pivot) i++;
            while (j > i && a[j] >= pivot) j--;
            if (i < j) scambiaInt(&a[i], &a[j]);
        } while (i < j);
        if (i != iPivot && a[i] != a[iPivot]) { scambiaInt(&a[i], &a[iPivot]); iPivot = i; }
        if (iniz < iPivot - 1) quickSortRInt(a, iniz, iPivot - 1);
        if (iPivot + 1 < fine) quickSortRInt(a, iPivot + 1, fine);
    }
}

void quickSortInt(int a[], int dim) { quickSortRInt(a, 0, dim - 1); }
