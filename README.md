# Neural-OCR

**Un progetto di riconoscimento ottico dei caratteri (OCR) realizzato in C utilizzando una rete neurale implementata da zero.**

Neural-OCR è un progetto sperimentale che permette di riconoscere lettere maiuscole dalla **A alla H** attraverso una rete neurale completamente connessa, sviluppata senza utilizzare framework di Machine Learning esterni.

Il progetto esplora i principi fondamentali delle reti neurali, dell'elaborazione delle immagini, del data augmentation e dell'algoritmo di backpropagation.

## Funzionalità

- **Elaborazione di immagini PNG** – Caricamento di immagini PNG, comprese quelle con trasparenza RGBA.
- **Preprocessing delle immagini** – Individuazione dei contorni del carattere e normalizzazione in una griglia di 16×16 pixel.
- **Rete neurale personalizzata** – Implementazione di una rete neurale con un livello nascosto.
- **Data augmentation** – Applicazione di traslazioni, ridimensionamenti e rumore casuale per migliorare la generalizzazione.
- **Backpropagation** – Addestramento della rete attraverso l'aggiornamento dei pesi.
- **Codifica binaria** – Utilizzo di tre neuroni di output per rappresentare otto lettere differenti.
- **Stima della confidenza** – Calcolo di un valore indicativo di confidenza a partire dalle uscite della rete.

## Architettura della rete neurale

La rete neurale è composta da tre livelli:

| Livello | Neuroni | Descrizione |
|---|---:|---|
| Input | 256 | Immagine normalizzata 16×16 |
| Hidden | 32 | Elaborazione delle caratteristiche |
| Output | 3 | Classificazione binaria della lettera |

Il livello di output utilizza tre neuroni con funzione di attivazione sigmoide, permettendo di rappresentare otto classi differenti.

A ogni lettera viene assegnato un codice binario univoco a 3 bit:

| Lettera | Codice binario |
|---|---|
| A | `000` |
| B | `001` |
| C | `010` |
| D | `011` |
| E | `100` |
| F | `101` |
| G | `110` |
| H | `111` |

## Preprocessing delle immagini

Ogni immagine viene elaborata attraverso le seguenti operazioni:

1. Caricamento dell'immagine PNG tramite `stb_image.h`.
2. Conversione dei valori RGB in scala di grigi.
3. Gestione della trasparenza attraverso il canale alpha.
4. Individuazione del bounding box del carattere.
5. Normalizzazione dell'immagine in una griglia di 16×16 pixel.
6. Conversione dell'immagine in un vettore di input composto da 256 valori.

Questo processo permette alla rete neurale di elaborare immagini con dimensioni originali differenti.

## Addestramento

La rete viene addestrata utilizzando otto immagini di riferimento:

- `A.png`
- `B.png`
- `C.png`
- `D.png`
- `E.png`
- `F.png`
- `G.png`
- `H.png`

### Parametri di addestramento

| Parametro | Valore |
|---|---:|
| Epoche | 4.000 |
| Learning rate | 0.08 |
| Weight decay | 0.0002 |
| Neuroni nascosti | 32 |
| Neuroni di output | 3 |
| Dimensioni input | 16×16 |

Durante l'addestramento, il programma alterna le immagini originali con versioni modificate tramite data augmentation.

Le modifiche introducono piccole variazioni di posizione, dimensione e intensità dei pixel.

L'aggiornamento dei pesi avviene attraverso l'algoritmo di backpropagation.

## Requisiti

Per compilare ed eseguire il progetto sono necessari:

- Un compilatore C (GCC o Clang).
- La libreria standard del C.
- La libreria matematica.
- `stb_image.h`.

Non sono necessarie librerie esterne di Machine Learning.

## Installazione

Clonare il repository:

```bash
git clone https://github.com/CFSKorry/Neural-OCR.git
cd Neural-OCR
```

## Compilazione

Utilizzando GCC su Linux/macOS:

```bash
gcc rete_lettere.c -o neural-ocr -lm
```

Su Windows con MinGW:

```bash
gcc rete_lettere.c -o neural-ocr.exe -lm
```

## Utilizzo

Eseguire il programma dalla directory del progetto.

**Linux / macOS**

```bash
./neural-ocr
```

**Windows**

```bash
neural-ocr.exe
```

Il programma eseguirà le seguenti operazioni:

1. Caricamento delle otto immagini di riferimento.
2. Inizializzazione della rete neurale.
3. Addestramento per 4.000 epoche.
4. Richiesta del nome dell'immagine PNG da riconoscere.
5. Elaborazione e classificazione del carattere.
6. Visualizzazione dell'output binario e della confidenza stimata.

### Esempio di input

```text
test.png
```

### Esempio di output

```text
--- OUTPUT BINARIO DEI 3 NEURONI ---

Neurone 1: output = 0.XXXX -> Bit = 0
Neurone 2: output = 0.XXXX -> Bit = 1
Neurone 3: output = 0.XXXX -> Bit = 0

Codice binario: [010]
Valore decimale: 2

Lettera riconosciuta: C
Confidenza complessiva: XX.XX%
```

*I valori riportati sono puramente illustrativi e non rappresentano risultati di test effettivi.*

## Struttura del progetto

```text
Neural-OCR/
│
├── rete_lettere.c    # Implementazione della rete neurale
├── stb_image.h       # Libreria per il caricamento delle immagini
│
├── A.png             # Immagine di addestramento: A
├── B.png             # Immagine di addestramento: B
├── C.png             # Immagine di addestramento: C
├── D.png             # Immagine di addestramento: D
├── E.png             # Immagine di addestramento: E
├── F.png             # Immagine di addestramento: F
├── G.png             # Immagine di addestramento: G
├── H.png             # Immagine di addestramento: H
│
├── test.png          # Immagine di esempio per il riconoscimento
│
└── README.md
```

## Limitazioni

Il progetto è attualmente sperimentale e presenta alcune limitazioni:

- Supporta esclusivamente le lettere maiuscole dalla A alla H.
- Utilizza una sola immagine di riferimento per ogni classe.
- Riconosce un solo carattere per immagine.
- Accetta immagini in formato PNG.
- Riaddestra la rete a ogni esecuzione.
- Non salva i pesi della rete neurale tra un'esecuzione e l'altra.
- La precisione del riconoscimento dipende dalla qualità e dalla coerenza delle immagini di addestramento.

## Tecnologie utilizzate

- **C** – Linguaggio principale del progetto.
- **stb_image** – Caricamento e decodifica delle immagini.
- **Funzione sigmoide** – Funzione di attivazione dei neuroni.
- **Backpropagation** – Algoritmo di addestramento della rete neurale.
- **Data augmentation** – Tecniche di trasformazione casuale delle immagini.

## Sviluppi futuri

Possibili miglioramenti e funzionalità da implementare:

- Estensione del riconoscimento a tutte le 26 lettere maiuscole.
- Supporto per lettere minuscole e numeri.
- Utilizzo di dataset di addestramento più ampi e diversificati.
- Salvataggio e caricamento dei pesi della rete neurale.
- Miglioramento delle tecniche di normalizzazione delle immagini.
- Riconoscimento di più caratteri e parole complete.
- Valutazione dell'accuratezza tramite dataset separati di training e testing.

## Licenza

Il progetto utilizza `stb_image.h`, distribuita con una propria licenza. Per maggiori informazioni è possibile consultare il file sorgente della libreria.

---

**Neural-OCR** – Sperimentare il riconoscimento ottico dei caratteri e le reti neurali da zero, utilizzando il linguaggio C.