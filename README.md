# Neural-OCR

**English** | [Italiano](README.it.md)

A simple Optical Character Recognition (OCR) experiment written in C, using a small neural network to recognize handwritten or printed uppercase letters from **A to H**.

## Features

- Written in C.
- Uses a simple feedforward neural network.
- Recognizes uppercase letters from A to H.
- Processes PNG images.
- Converts images to grayscale.
- Resizes and normalizes images to 16×16 pixels.
- Uses data augmentation during training.
- Uses the `stb_image.h` library to load images.

## How it works

The program follows these main steps:

1. Loads an image from a PNG file.
2. Converts the image to grayscale.
3. Finds the area containing the letter.
4. Resizes the image to 16×16 pixels.
5. Converts the image into a 256-value input vector.
6. Processes the input using a neural network.
7. Produces a prediction corresponding to one of the supported letters.

## Neural network architecture

The network uses three layers:

| Layer | Neurons |
|---|---:|
| Input layer | 256 |
| Hidden layer | 32 |
| Output layer | 3 |

The three output neurons represent the letters A–H using binary codes.

## Training

The network is trained using the reference images included in the repository.

Training uses data augmentation, introducing small variations to the images to help the network recognize letters under different conditions.

The training configuration includes:

- Epochs: 4,000
- Learning rate: 0.08
- Weight decay: 0.0002

## Requirements

- GCC or another compatible C compiler.
- Standard C library.
- Math library (`-lm`).

## Compilation

Compile the program with:

```bash
gcc rete_lettere.c -o neural-ocr -lm
```

On Windows, you can use:

```bash
gcc rete_lettere.c -o neural-ocr.exe -lm
```

## Running

On Linux or macOS:

```bash
./neural-ocr
```

On Windows:

```bash
neural-ocr.exe
```

## Project structure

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

## Current limitations

- Recognizes only uppercase letters from A to H.
- Uses a limited set of reference images.
- Designed for images containing a single character.
- Supports PNG images.
- The network is trained again when the program runs.

## Possible improvements

- Add support for all alphabet letters.
- Support lowercase letters and numbers.
- Use a larger training dataset.
- Save and load trained neural network weights.
- Improve image preprocessing.
- Support more image formats.

## License

This project is released under the MIT License. See the [LICENSE](LICENSE) file for details.

The `stb_image.h` library has its own license, which must also be respected.
