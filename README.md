# Libreria personale — Fondamenti di Informatica T-1 (Modulo 2)

## File

| File | Cosa contiene |
|---|---|
| `element.h` / `element.c` | **L'unico da adattare all'esame:** la struct, `compare`, `isEqual`, `leggiElemento`, `printElement`. Contiene anche **`readField`**, la funzione del professore per i campi con separatore (`;`, `@`), con l'esempio completo nei commenti |
| `list.h` / `list.c` | ADT lista del corso (primitive identiche a quelle di `list.h`) più `member`, `length`, `append`, `reverse`, `copy`, `insord`, `insord_p`, `deleteElem`, `insertCoda`, `cercaLista`, `listToArray`, `arrayToList` |
| `ordinamento.h` / `ordinamento.c` | I **5 algoritmi** delle slide (naive, bubble, insert, merge, quick), in versione generica (`element` + `compare`) e in versione `int`; più **`ordina(v, dim)`** (il "contenitore" delle soluzioni, usa mergeSort) e `ricercaBinaria` |
| `utility.h` / `utility.c` | Le funzioni che ricorrono nelle soluzioni d'esame: lettura file → lista o vettore dinamico, `leggiCampo` (stringhe con spazi), `posMin`/`posMax`, `ricerca`, `senzaDuplicati`, `filtraVettore`/`filtraLista`/`contaSe`, `listaOrdinata`, funzioni sulle stringhe (`maiuscolo`/`minuscolo`, `contiene`, `contaCarattere`) |
| `main.c` + `prodotti.txt` | Programma di prova con i dati dell'esame del 07/01/2026 |
| `Libreria personale - stampa.pdf` | Tutto il codice impaginato, da stampare |
| `Libreria personale - guida alle funzioni.pdf` | Per ogni funzione: cosa fa, cosa richiede da `element.c`, cosa restituisce, a cosa stare attenti |

## Cosa ricorre nelle soluzioni d'esame (36 prove di programmazione, 2020–2026)

| Cosa | In quante prove |
|---|---|
| Lettura da file con `fopen`/`fscanf`, `malloc`/`free` | 35 / 36 |
| Lista del corso (`emptylist`, `cons`, `empty`, `freelist`, `showlist`) | 33–34 / 36 |
| Vettore dinamico di lunghezza ignota: **conta → `rewind` → `malloc` → rileggi** | 30 / 36 |
| Funzione `compare` a più criteri + ordinamento | 29 / 36 |
| Ricerca di massimi e minimi | 27–28 / 36 |
| `strcmp` / `strcpy` | 31 / 16 |
| `member` / inserimento ordinato (`insord`) | 19 / 18 |
| Funzione **`ordina`** (stesso nome; 22 contando `ordina_clienti`, `ordinaLibri`, …) | 17 / 36 |
| Ordinamento usato: **mergeSort** 14, scambia 13, bubbleSort 7, quickSort 7 | — |
| `NaiveSort` **esplicitamente vietato** nel testo | 7 / 36 |
| Lettura di stringhe con spazi fino a un separatore (`fgetc`; dal 2025 con `readField(buffer, sep, fp)`, separatori `;` e `@`) | 11 / 36 |

## Come usarla all'esame (2 ore)

1. **Copia tutti i `.h`/`.c` nel progetto**, tranne `main.c` (all'esame scrivi il tuo).
   - Se il testo fornisce già `list.h`/`list.c`, tieni i suoi e aggiungi solo le funzioni che ti servono dalla mia `list.c`.
2. **In `element.h`** sostituisci la struct `Prodotto` con quella del testo e lascia `typedef ... element;`.
3. **In `element.c`** riscrivi quattro funzioni:
   - `compare`: il criterio d'ordinamento. Nel file ci sono gli schemi pronti per crescente/decrescente, numeri e stringhe. **Non usare `a.prezzo - b.prezzo` con i float**: viene troncato.
   - `isEqual`: quando due elementi sono "lo stesso" (di solito l'id).
   - `leggiElemento`: il `fscanf` di **una** riga del file. Deve restituire 1 se la lettura è riuscita.
   - `printElement`: la stampa di un elemento.
4. **Tutto il resto funziona senza modifiche.** Per esempio:

   ```c
   list l = leggiLista("prodotti.txt");                 /* file -> lista */
   element* v = leggiVettore("ordini.txt", &dim);       /* file -> vettore dinamico */
   ordina(v, dim);                                      /* vettore ordinato secondo compare */
   element* ord = ordinaLista(l, &dimOrd);              /* lista -> vettore ordinato */
   list lo = ordinaListaInLista(l);                     /* lista -> nuova lista ordinata */
   ```

5. **Stringa con spazi seguita da un separatore**, es. `1 Isola d'Elba;Livorno V 10 3 120` (esame 19/06/2025). In `leggiElemento` scrivi:

   ```c
   if (fscanf(fp, "%d ", &g->id) != 1) return 0;          /* lo spazio dopo %d salta gli spazi */
   if (readField(g->destinazione, ';', fp) != ';') return 0;
   return fscanf(fp, "%s %c %d %d %d", g->partenza, &g->imbarcazione,
                 &g->posti, &g->durata, &g->costo) == 5;
   ```

   Se invece la stringa sta all'inizio della riga (es. `Mario Rossi@gold 150.5`), metti prima `fscanf(fp, " ");` per saltare l'a-capo della riga precedente.

6. Se le righe hanno **un numero variabile di campi** (es. "ORD100 Alice 2 11-1 35-2"), scrivi tu `leggiSingolo(FILE*)` come nelle soluzioni del professore. Lo schema conta → `rewind` → `malloc` → rileggi è in `leggiVettore`: basta copiarlo.

### Cose a cui fare attenzione

- `leggiLista` usa `cons`, quindi la lista esce in **ordine inverso** rispetto al file. Per avere lo stesso ordine del file usa `leggiListaInOrdine`.
- `insord(el, l)` è la versione ricorsiva del corso: va usata come `l = insord(el, l);`, e **non** bisogna liberare la vecchia lista, perché ne condivide una parte.
  - `insord_p` modifica la lista in place.
- `ordina` usa mergeSort. Se il testo vieta un algoritmo o ne chiede uno preciso, cambia l'unica riga dentro `ordina`.
- Tutti gli algoritmi ordinano in modo che `compare(v[i], v[i+1]) <= 0`: per cambiare ordine basta cambiare `compare`.
- `filtraVettore`/`filtraLista` prendono una funzione condizione:

  ```c
  int elettronico(element e) { return e.tipo == 'E'; }
  element* r = filtraVettore(v, dim, elettronico, &dimR);
  ```

  Se a lezione non avete visto i puntatori a funzione, copia il corpo e scrivi la condizione direttamente al posto di `cond(...)`.
- `_CRT_SECURE_NO_WARNINGS` è già definito in `element.h`, quindi Visual Studio non dà warning su `fscanf`/`strcpy`.
  - Includi sempre prima i tuoi header (`#include "element.h"`), poi gli altri.
- La libreria **non usa `<ctype.h>`**: `element.h` include solo `stdio.h`, `stdlib.h` e `string.h`.
  - `maiuscolo`/`minuscolo` convertono a mano con `s[i] - 'a' + 'A'` (lo stesso trucco del professore nell'esercizio "codice segreto"). Cambiano solo le lettere a–z / A–Z: cifre, spazi, simboli e lettere accentate restano uguali.
  - Nessuna delle 36 prove d'esame le richiede. Servono solo per confronti che non distinguono maiuscole e minuscole: converti due **copie** delle stringhe e poi usa `strcmp`.
  - Se ti serve riconoscere un carattere senza `ctype` (es. contare le parole di un file): `c >= '0' && c <= '9'` al posto di `isdigit(c)`, `c == ' ' || c == '\n' || c == '\t'` al posto di `isspace(c)`.

## Verifica fatta

- Compilazione senza warning in C90, C99 e C++ (`-Wall -Wextra -pedantic`).
  - `leggiLista`, `leggiListaInOrdine` e `leggiVettore` prendono il nome del file come `const char*`, così `leggiLista("prodotti.txt")` non dà warning nemmeno in C++.
- Esecuzione con AddressSanitizer: nessun errore di memoria.
- 3000 vettori casuali con molti valori ripetuti: i 5 algoritmi (versioni `element` e `int`) danno lo stesso risultato di `qsort`.
- `readField` provata su file con `;` (stringa con spazi in mezzo alla riga, ultima riga senza a-capo) e con `@` (stringa a inizio riga).
- Testate anche `ricercaBinaria`, `insord`, `insord_p`, `deleteElem`, `senzaDuplicati`, `append`/`reverse`/`arrayToList` e `leggiCampo`.

## Aggiornare il repository GitHub

Il repository è privato: [alessandrosabbadini/libreria-c-fondamenti](https://github.com/alessandrosabbadini/libreria-c-fondamenti). Dopo una modifica, da questa cartella:

```bash
git add .
git commit -m "descrizione della modifica"
git push
```

L'eseguibile `main` e i file di compilazione sono esclusi da `.gitignore`.
