# Neural-OCR

<p align="center">
  <strong>A lightweight Optical Character Recognition system built from scratch in C using a custom neural network.</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-blue?style=flat-square" />
  <img src="https://img.shields.io/badge/License-MIT-green?style=flat-square" />
  <img src="https://img.shields.io/badge/Neural%20Network-Custom-orange?style=flat-square" />
  <img src="https://img.shields.io/badge/OCR-A--H-purple?style=flat-square" />
</p>

---

# 🇮🇹 Italiano

## Panoramica

**Neural-OCR** è un progetto sperimentale di riconoscimento ottico dei caratteri (*Optical Character Recognition*), sviluppato interamente in linguaggio C attraverso una rete neurale artificiale implementata da zero.

L'obiettivo del progetto è riconoscere caratteri alfabetici maiuscoli dalla **A alla H**, analizzando immagini PNG e classificandole attraverso una rete neurale completamente connessa.

A differenza delle soluzioni OCR tradizionali, Neural-OCR non utilizza framework esterni di Machine Learning: l'architettura della rete, le funzioni di attivazione, l'addestramento e la backpropagation sono implementati direttamente in C.

Il progetto nasce con finalità sperimentali e didattiche, per approfondire il funzionamento delle reti neurali e le tecniche fondamentali di elaborazione delle immagini.

## Funzionalità principali

- **Riconoscimento OCR:** classificazione di caratteri maiuscoli dalla A alla H.
- **Elaborazione PNG:** caricamento di immagini PNG, comprese quelle con trasparenza RGBA.
- **Image preprocessing:** conversione in scala di grigi e normalizzazione delle immagini.
- **Bounding box detection:** individuazione dell'area occupata dal carattere.
- **Rete neurale personalizzata:** architettura completamente implementata in C.
- **Data augmentation:** applicazione di trasformazioni casuali per aumentare la varietà dei dati di addestramento.
- **Backpropagation:** aggiornamento dei pesi attraverso la propagazione dell'errore.
- **Codifica binaria:** classificazione di otto caratteri mediante tre neuroni di output.
- **Confidence estimation:** calcolo di un valore indicativo di confidenza del riconoscimento.

## Architettura della rete neurale

La rete neurale utilizzata da Neural-OCR è una rete completamente connessa (*Fully Connected Neural Network*) composta da tre livelli.

| Livello | Neuroni | Funzione |
|---|---:|---|
| Input Layer | 256 | Ricezione dei pixel dell'immagine |
| Hidden Layer | 32 | Elaborazione delle caratteristiche |
| Output Layer | 3 | Classificazione binaria del carattere |

### Input Layer

L'immagine viene normalizzata a una risoluzione di 16×16 pixel.

Ogni pixel viene convertito in un valore numerico, formando un vettore di input composto da:

`16 × 16 = 256 input`

### Hidden Layer

Il livello nascosto contiene 32 neuroni, che elaborano le informazioni ricevute dal livello di input.

### Output Layer

Il livello di output contiene tre neuroni con funzione di attivazione sigmoide.

Ogni neurone rappresenta un bit e la combinazione dei tre valori permette di identificare otto classi differenti.

### Codifica delle lettere

Ogni carattere viene associato a un codice binario univoco a 3 bit.

| Carattere | Codice binario | Valore decimale |
|---|---|---:|
| A | `000` | 0 |
| B | `001` | 1 |
| C | `010` | 2 |
| D | `011` | 3 |
| E | `100` | 4 |
| F | `101` | 5 |
| G | `110` | 6 |
| H | `111` | 7 |

La combinazione dei tre neuroni permette quindi di rappresentare tutte le otto classi supportate.

## Elaborazione delle immagini

Prima di essere inviata alla rete neurale, ogni immagine viene sottoposta a una serie di operazioni di preprocessing.

La pipeline comprende:

1. **Image loading:** caricamento dell'immagine PNG tramite `stb_image.h`.
2. **Grayscale conversion:** conversione dei valori RGB in scala di grigi.
3. **Alpha handling:** gestione del canale alpha per le immagini trasparenti.
4. **Bounding box detection:** individuazione dell'area occupata dal carattere.
5. **Normalization:** ridimensionamento e normalizzazione in una griglia di 16×16 pixel.
6. **Vectorization:** conversione dell'immagine in un vettore numerico di 256 elementi.

Questo procedimento consente di elaborare immagini con dimensioni originali differenti mantenendo una dimensione di input costante.

## Addestramento della rete

L'addestramento avviene utilizzando otto immagini di riferimento, una per ciascuna classe.

Dataset di riferimento:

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
| Epochs | 4.000 |
| Learning Rate | 0.08 |
| Weight Decay | 0.0002 |
| Hidden Neurons | 32 |
| Output Neurons | 3 |
| Input Resolution | 16×16 |
| Input Features | 256 |

### Data Augmentation

Durante l'addestramento vengono utilizzate versioni modificate delle immagini originali.

Le trasformazioni introducono variazioni casuali di:

- Posizione.
- Dimensione.
- Intensità dei pixel.
- Rumore dell'immagine.

L'obiettivo è rendere la rete meno dipendente dalla forma esatta delle immagini originali e migliorarne la capacità di generalizzazione.

### Backpropagation

L'apprendimento avviene attraverso l'algoritmo di backpropagation.

L'errore calcolato durante l'addestramento viene propagato attraverso la rete per aggiornare i pesi e migliorare progressivamente la classificazione.

## Requisiti

Per compilare ed eseguire Neural-OCR sono necessari:

- GCC oppure Clang.
- Un sistema operativo Windows, Linux o macOS.
- Libreria standard del C.
- Libreria matematica (`libm`).
- File `stb_image.h`.

Non sono necessari framework esterni di Machine Learning.

## Installazione

Clonare il repository:

```bash
git clone https://github.com/CFSKorry/Neural-OCR.git
```

Accedere alla directory:

```bash
cd Neural-OCR
```

## Compilazione

### Linux / macOS

Utilizzando GCC:

```bash
gcc rete_lettere.c -o neural-ocr -lm
```

In alternativa, utilizzando Clang:

```bash
clang rete_lettere.c -o neural-ocr -lm
```

### Windows

Con GCC tramite MinGW:

```bash
gcc rete_lettere.c -o neural-ocr.exe -lm
```

## Esecuzione

Avviare il programma dalla directory principale del progetto.

**Linux / macOS**

```bash
./neural-ocr
```

**Windows**

```bash
neural-ocr.exe
```

Durante l'esecuzione, il programma:

1. Carica le immagini di riferimento.
2. Inizializza i parametri della rete neurale.
3. Esegue l'addestramento per 4.000 epoche.
4. Richiede il nome dell'immagine PNG da analizzare.
5. Elabora e normalizza l'immagine.
6. Esegue la classificazione attraverso la rete neurale.
7. Mostra il codice binario ottenuto e la lettera riconosciuta.

## Esempio di utilizzo

Inserire il nome dell'immagine da riconoscere quando richiesto:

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

*Nota: i valori riportati sono puramente illustrativi e non rappresentano risultati effettivi di un test.*

## Struttura del progetto

```text
Neural-OCR/
│
├── rete_lettere.c       # Implementazione della rete neurale
├── stb_image.h          # Libreria per il caricamento delle immagini
│
├── A.png                # Immagine di riferimento: A
├── B.png                # Immagine di riferimento: B
├── C.png                # Immagine di riferimento: C
├── D.png                # Immagine di riferimento: D
├── E.png                # Immagine di riferimento: E
├── F.png                # Immagine di riferimento: F
├── G.png                # Immagine di riferimento: G
├── H.png                # Immagine di riferimento: H
│
├── test.png             # Immagine di test
│
├── LICENSE              # Licenza MIT
└── README.md             # Documentazione del progetto
```

## Limitazioni conosciute

Neural-OCR è attualmente un progetto sperimentale e presenta alcune limitazioni:

- Supporta esclusivamente le lettere maiuscole dalla A alla H.
- Utilizza una sola immagine di riferimento per ciascuna classe.
- Riconosce un singolo carattere per immagine.
- Supporta immagini in formato PNG.
- Esegue nuovamente l'addestramento a ogni avvio.
- Non dispone ancora di un sistema di salvataggio dei pesi.
- La qualità del riconoscimento dipende dalle immagini utilizzate durante l'addestramento.

## Sviluppi futuri

Tra i possibili miglioramenti del progetto:

- Estensione del riconoscimento a tutte le 26 lettere dell'alfabeto.
- Supporto per lettere minuscole e numeri.
- Utilizzo di dataset più ampi e diversificati.
- Salvataggio e caricamento dei pesi della rete neurale.
- Miglioramento delle tecniche di preprocessing.
- Supporto per il riconoscimento di parole e frasi complete.
- Introduzione di un sistema di valutazione dell'accuratezza.
- Separazione tra dataset di training e testing.

## Contributi

I contributi sono benvenuti!

Se desideri migliorare Neural-OCR, puoi contribuire attraverso:

- Segnalazione di bug e problemi.
- Proposte di nuove funzionalità.
- Miglioramenti all'algoritmo di riconoscimento.
- Ottimizzazioni del codice sorgente.
- Miglioramenti alla documentazione.

Per contribuire puoi aprire una Issue oppure inviare una Pull Request tramite GitHub.

## Licenza

Neural-OCR è distribuito sotto licenza **MIT**.

Copyright (c) 2026 CFSKorry.

È consentito utilizzare, modificare e distribuire il software nel rispetto delle condizioni indicate nel file [LICENSE](LICENSE).

La libreria `stb_image.h` mantiene la propria licenza, consultabile nel relativo file sorgente.

---

<p align="center">
  <strong>Neural-OCR</strong><br>
  Sviluppato in C. Dalle immagini alle reti neurali, da zero.
</p>

---

# 🇬🇧 English

## Overview

**Neural-OCR** is an experimental Optical Character Recognition (OCR) project developed entirely in C, using an artificial neural network implemented from scratch.

The main goal is to recognize uppercase alphabetic characters from **A to H** by processing PNG images and classifying them through a fully connected neural network.

Unlike traditional OCR solutions, Neural-OCR does not rely on external Machine Learning frameworks. The network architecture, activation functions, training process and backpropagation algorithm are implemented directly in C.

The project is designed for educational and experimental purposes, exploring the fundamentals of neural networks and image processing.

## Key Features

- **OCR Recognition:** classification of uppercase characters from A to H.
- **PNG Image Processing:** loading PNG images, including RGBA transparency.
- **Image Preprocessing:** grayscale conversion and image normalization.
- **Bounding Box Detection:** identification of the character's occupied area.
- **Custom Neural Network:** fully implemented in C.
- **Data Augmentation:** random transformations to increase training data variability.
- **Backpropagation:** weight updates through error propagation.
- **Binary Encoding:** classification of eight characters using three output neurons.
- **Confidence Estimation:** calculation of an estimated recognition confidence score.

## Neural Network Architecture

Neural-OCR uses a fully connected neural network consisting of three layers.

| Layer | Neurons | Description |
|---|---:|---|
| Input Layer | 256 | Receives the normalized image pixels |
| Hidden Layer | 32 | Processes extracted features |
| Output Layer | 3 | Performs binary character classification |

### Input Layer

Each input image is normalized to a resolution of 16×16 pixels.

Every pixel is converted into a numerical value, creating an input vector containing:

`16 × 16 = 256 inputs`

### Hidden Layer

The hidden layer contains 32 neurons responsible for processing the information received from the input layer.

### Output Layer

The output layer consists of three neurons using the sigmoid activation function.

Each neuron represents one bit, and their combined outputs identify one of eight possible classes.

### Character Encoding

Each character is assigned a unique 3-bit binary code.

| Character | Binary Code | Decimal Value |
|---|---|---:|
| A | `000` | 0 |
| B | `001` | 1 |
| C | `010` | 2 |
| D | `011` | 3 |
| E | `100` | 4 |
| F | `101` | 5 |
| G | `110` | 6 |
| H | `111` | 7 |

This encoding allows the network to represent all eight supported character classes.

## Image Processing

Before being passed to the neural network, each image goes through a preprocessing pipeline.

The pipeline includes:

1. **Image Loading:** loading PNG images using `stb_image.h`.
2. **Grayscale Conversion:** converting RGB values into grayscale.
3. **Alpha Handling:** processing the alpha channel for transparent images.
4. **Bounding Box Detection:** identifying the character's occupied area.
5. **Normalization:** resizing and normalizing the image to a 16×16 grid.
6. **Vectorization:** converting the image into a numerical vector containing 256 elements.

This process allows images with different original dimensions to be processed using a consistent input size.

## Network Training

The network is trained using eight reference images, one for each supported class.

Reference dataset:

- `A.png`
- `B.png`
- `C.png`
- `D.png`
- `E.png`
- `F.png`
- `G.png`
- `H.png`

### Training Parameters

| Parameter | Value |
|---|---:|
| Epochs | 4,000 |
| Learning Rate | 0.08 |
| Weight Decay | 0.0002 |
| Hidden Neurons | 32 |
| Output Neurons | 3 |
| Input Resolution | 16×16 |
| Input Features | 256 |

### Data Augmentation

During training, modified versions of the original images are generated and used alongside the reference images.

These transformations introduce random variations in:

- Position.
- Scale.
- Pixel intensity.
- Image noise.

The purpose is to reduce the network's dependence on the exact appearance of the original training images and improve its ability to generalize.

### Backpropagation

The network learns through the backpropagation algorithm.

The training error is propagated through the network to update its weights and progressively improve classification.

## Requirements

To compile and run Neural-OCR, you need:

- GCC or Clang.
- Windows, Linux or macOS.
- The C standard library.
- The mathematical library (`libm`).
- The `stb_image.h` header file.

No external Machine Learning frameworks are required.

## Installation

Clone the repository:

```bash
git clone https://github.com/CFSKorry/Neural-OCR.git
```

Navigate to the project directory:

```bash
cd Neural-OCR
```

## Compilation

### Linux / macOS

Using GCC:

```bash
gcc rete_lettere.c -o neural-ocr -lm
```

Alternatively, using Clang:

```bash
clang rete_lettere.c -o neural-ocr -lm
```

### Windows

Using GCC with MinGW:

```bash
gcc rete_lettere.c -o neural-ocr.exe -lm
```

## Execution

Run the program from the project's root directory.

**Linux / macOS**

```bash
./neural-ocr
```

**Windows**

```bash
neural-ocr.exe
```

During execution, the program:

1. Loads the reference images.
2. Initializes the neural network parameters.
3. Trains the network for 4,000 epochs.
4. Requests the name of the PNG image to recognize.
5. Processes and normalizes the image.
6. Performs character classification.
7. Displays the resulting binary code and recognized character.

## Usage Example

Enter the image filename when prompted:

```text
test.png
```

### Example Output

```text
--- BINARY OUTPUT OF THE 3 NEURONS ---

Neuron 1: output = 0.XXXX -> Bit = 0
Neuron 2: output = 0.XXXX -> Bit = 1
Neuron 3: output = 0.XXXX -> Bit = 0

Binary code: [010]
Decimal value: 2

Recognized character: C
Overall confidence: XX.XX%
```

*Note: The values shown above are illustrative and do not represent actual test results.*

## Project Structure

```text
Neural-OCR/
│
├── rete_lettere.c       # Neural network implementation
├── stb_image.h          # Image loading library
│
├── A.png                # Reference image: A
├── B.png                # Reference image: B
├── C.png                # Reference image: C
├── D.png                # Reference image: D
├── E.png                # Reference image: E
├── F.png                # Reference image: F
├── G.png                # Reference image: G
├── H.png                # Reference image: H
│
├── test.png             # Test image
│
├── LICENSE              # MIT License
└── README.md             # Project documentation
```

## Known Limitations

Neural-OCR is currently an experimental project and has several limitations:

- Only supports uppercase characters from A to H.
- Uses a single reference image for each class.
- Recognizes one character per image.
- Supports PNG images.
- Retrains the network every time the program starts.
- Does not currently support saving and loading network weights.
- Recognition quality depends on the images used during training.

## Future Improvements

Potential improvements include:

- Extending recognition to all 26 uppercase letters.
- Adding support for lowercase letters and digits.
- Using larger and more diverse training datasets.
- Saving and loading trained neural network weights.
- Improving image preprocessing techniques.
- Supporting complete words and sentences.
- Introducing an accuracy evaluation system.
- Separating training and testing datasets.

## Contributing

Contributions are welcome!

If you would like to improve Neural-OCR, you can contribute by:

- Reporting bugs and issues.
- Suggesting new features.
- Improving the recognition algorithm.
- Optimizing the source code.
- Improving the documentation.

You can contribute by opening an Issue or submitting a Pull Request on GitHub.

## License

Neural-OCR is released under the **MIT License**.

Copyright (c) 2026 CFSKorry.

You are free to use, modify and distribute the software, subject to the conditions specified in the [LICENSE](LICENSE) file.

The `stb_image.h` library retains its own license, which can be found in its source file.

---

<p align="center">
  <strong>Neural-OCR</strong><br>
  Built in C. From images to neural networks, from scratch.
</p>
