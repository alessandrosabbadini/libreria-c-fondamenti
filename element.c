#include "element.h"

int readField(char buffer[], char sep, FILE* f) {
    int i = 0;
    int ch = fgetc(f);                 /* int (non char) per riconoscere bene EOF */
    while (ch != sep && ch != '\n' && ch != '\0' && ch != EOF) {
        buffer[i] = (char)ch;
        i++;
        ch = fgetc(f);
    }
    buffer[i] = '\0';
    return ch;
}

/* Criterio d'ordinamento. Schema a cascata per piu' criteri:
 *   - numero CRESCENTE   : if (a.x < b.x) return -1; if (a.x > b.x) return 1;
 *   - numero DECRESCENTE : if (a.x > b.x) return -1; if (a.x < b.x) return 1;
 *   - stringa crescente  : r = strcmp(a.s, b.s); if (r != 0) return r;
 *   - stringa decresc.   : r = strcmp(b.s, a.s); if (r != 0) return r;
 * ATTENZIONE con i float: NON fare "return a.prezzo - b.prezzo" (viene troncato a int!) */
int compare(element a, element b) {
    /* esempio: prezzo decrescente, poi quantita' crescente, poi id crescente */
    if (a.prezzo > b.prezzo) return -1;
    if (a.prezzo < b.prezzo) return 1;
    if (a.quant < b.quant) return -1;
    if (a.quant > b.quant) return 1;
    return a.id - b.id;
}

int isEqual(element a, element b) {
    return a.id == b.id;      /* oppure: strcmp(a.nome, b.nome) == 0 */
}

int isLess(element a, element b) {
    return compare(a, b) < 0;
}

/* Legge una riga "id nome tipo prezzo quant".
 * Nota: lo spazio prima di %c salta spazi e a-capo. */
int leggiElemento(FILE* fp, element* e) {
    return fscanf(fp, "%d %s %c %f %d",
                  &e->id, e->nome, &e->tipo, &e->prezzo, &e->quant) == 5;
}

/* ---- SCHEMA con separatore (esame 19/06/2025, file gite.txt) ----
 * riga: "1 Isola d'Elba;Livorno V 10 3 120"
 *        id  destinazione con spazi ; porto tipo posti durata costo
 *
 * int leggiElemento(FILE* fp, element* g) {
 *     if (fscanf(fp, "%d ", &g->id) != 1) return 0;   // lo spazio dopo %d salta gli spazi
 *     if (readField(g->destinazione, ';', fp) != ';') return 0;
 *     return fscanf(fp, "%s %c %d %d %d", g->partenza, &g->imbarcazione,
 *                   &g->posti, &g->durata, &g->costo) == 5;
 * }
 * Se la stringa con spazi e' all'INIZIO della riga (es. "Mario Rossi@gold 150.5"):
 *     fscanf(fp, " ");                    // salta l'a-capo della riga precedente
 *     if (readField(c->nome, '@', fp) != '@') return 0;
 *     return fscanf(fp, "%s %f", c->tipo, &c->budget) == 2;
 */
void printElement(element e) {
    printf("%d %s %c %.2f %d\n", e.id, e.nome, e.tipo, e.prezzo, e.quant);
}
