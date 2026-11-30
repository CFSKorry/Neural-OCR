# Neural-OCR

[English](README.md) | **Italiano**

Un semplice esperimento di riconoscimento ottico dei caratteri (OCR), scritto in C, che utilizza una piccola rete neurale per riconoscere lettere maiuscole dalla **A alla H**.

## Funzionalità

- Scritto in linguaggio C.
- Utilizza una semplice rete neurale feedforward.
- Riconosce lettere maiuscole dalla A alla H.
- Elabora immagini PNG.
- Converte le immagini in scala di grigi.
- Ridimensiona e normalizza le immagini a 16×16 pixel.
- Utilizza tecniche di data augmentation durante l'addestramento.
- Utilizza la libreria `stb_image.h` per caricare le immagini.

## Come funziona

Il programma segue questi passaggi principali:

1. Carica un'immagine in formato PNG.
2. Converte l'immagine in scala di grigi.
3. Individua l'area contenente la lettera.
4. Ridimensiona l'immagine a 16×16 pixel.
5. Trasforma l'immagine in un vettore di 256 valori.
6. Elabora i dati attraverso una rete neurale.
7. Restituisce una previsione corrispondente a una delle lettere supportate.

## Architettura della rete neurale

La rete utilizza tre livelli:

| Livello | Neuroni |
|---|---:|
| Livello di input | 256 |
| Livello nascosto | 32 |
| Livello di output | 3 |

I tre neuroni di output rappresentano le lettere dalla A alla H attraverso codici binari.

## Addestramento

La rete viene addestrata utilizzando le immagini di riferimento presenti nel repository.

Durante l'addestramento viene utilizzata la tecnica di data augmentation, che introduce piccole variazioni alle immagini per aiutare la rete a riconoscere le lettere in condizioni differenti.

La configurazione di addestramento comprende:

- Epoche: 4.000
- Learning rate: 0,08
- Weight decay: 0,0002

## Requisiti

- GCC o un altro compilatore C compatibile.
- Libreria standard del C.
- Libreria matematica (`-lm`).

## Compilazione

Per compilare il programma:

```bash
gcc rete_lettere.c -o neural-ocr -lm
```

Su Windows puoi utilizzare:

```bash
gcc rete_lettere.c -o neural-ocr.exe -lm
```

## Esecuzione

Su Linux o macOS:

```bash
./neural-ocr
```

Su Windows:

```bash
neural-ocr.exe
```

## Struttura del progetto

```text
Neural-OCR/
├── README.md
├── README.it.md
├── LICENSE
├── rete_lettere.c
├── stb_image.h
├── A.png
├── B.png
├── C.png
├── D.png
├── E.png
├── F.png
├── G.png
└── H.png
```

## Limitazioni attuali

- Riconosce solamente lettere maiuscole dalla A alla H.
- Utilizza un numero limitato di immagini di riferimento.
- È progettato per immagini contenenti un singolo carattere.
- Supporta immagini PNG.
- La rete viene addestrata nuovamente ogni volta che il programma viene eseguito.

## Possibili miglioramenti

- Aggiungere il supporto a tutte le lettere dell'alfabeto.
- Riconoscere lettere minuscole e numeri.
- Utilizzare un dataset di addestramento più ampio.
- Salvare e caricare i pesi della rete neurale.
- Migliorare il pre-processing delle immagini.
- Supportare altri formati di immagine.

## Licenza

Questo progetto è distribuito con licenza MIT. Per maggiori informazioni consulta il file [LICENSE](LICENSE).

La libreria `stb_image.h` possiede una propria licenza, che deve essere rispettata.
