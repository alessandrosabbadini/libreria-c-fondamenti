/* main.c -- prova della libreria con il file d'esempio prodotti.txt (esame 07/01/2026) */
#include "utility.h"

int elettronico(element e) { return e.tipo == 'E'; }

int main(void) {
    int dim, dimF, i, k;
    int vi[] = { 5, -2, 9, 0, 9, 3, 1, -7 };
    int n = sizeof(vi) / sizeof(vi[0]);
    element *v, *f, *ord;
    list l, l2;
    void (*algoritmi[6])(element[], int) = { naiveSort, bubbleSort, insertSort, mergeSort, quickSort, ordina };
    const char* nomi[6] = { "naive", "bubble", "insert", "merge", "quick", "ordina" };

    printf("== Lista letta da file (inversa) ==\n");
    l = leggiLista("prodotti.txt");
    showlist(l);
    printf("lunghezza = %d, member(13) = %d\n\n", length(l), member(head(l), l));

    printf("== Vettore letto da file, ordinato con i 5 algoritmi ==\n");
    for (k = 0; k < 6; k++) {
        v = leggiVettore("prodotti.txt", &dim);
        algoritmi[k](v, dim);
        printf("%-7s:", nomi[k]);
        for (i = 0; i < dim; i++) printf(" %d", v[i].id);
        printf("\n");
        free(v);
    }

    printf("\n== Lista ordinata con insord_p ==\n");
    l2 = emptylist();
    for (ord = listToArray(l, &dim), i = 0; i < dim; i++) l2 = insord_p(ord[i], l2);
    showlist(l2);

    printf("== Filtro tipo 'E' ==\n");
    f = filtraVettore(ord, dim, elettronico, &dimF);
    stampaVettore(f, dimF);
    printf("Prodotto \"primo\" secondo compare: "); printElement(ord[posMin(ord, dim)]);

    printf("\n== ordinaLista (lista -> vettore ordinato) e ordinaListaInLista ==\n");
    {
        int d2; element* o = ordinaLista(l, &d2); list lo = ordinaListaInLista(l), q;
        for (i = 0; i < d2; i++) printf("%d ", o[i].id);
        printf("| lista: ");
        for (q = lo; !empty(q); q = tail(q)) printf("%d ", head(q).id);
        printf("| lista originale intatta, testa = %d\n", head(l).id);
        free(o); freelist(lo);
    }

    printf("\n== Vettore di int ==\n");
    quickSortInt(vi, n);
    for (i = 0; i < n; i++) printf("%d ", vi[i]);
    printf("\n");

    free(f); free(ord); freelist(l); freelist(l2);
    return 0;
}
