#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define GRID 16                 // Griglia normalizzata 16x16
#define DIM (GRID * GRID)       // 256 ingressi
#define HIDDEN_SIZE 32          // Strato nascosto per separare forme complesse
#define NUM_NEURONI 3           // 3 neuroni -> 2^3 = 8 combinazioni binarie
#define NUM_LETTERE 8           // A, B, C, D, E, F, G, H

const char LETTERE[NUM_LETTERE] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};

// Carica PNG (anche trasparente RGBA), ritaglia il bounding box e ridimensiona a 16x16
int caricaImmaginePNG(const char *filename, float vettore_pixel[]) {
    int w, h, canali;
    unsigned char *img = stbi_load(filename, &w, &h, &canali, 4);
    if (!img) {
        printf("Errore: impossibile aprire '%s'\n", filename);
        return 0;
    }

    float grigio[h][w];
    int min_x = w, max_x = 0, min_y = h, max_y = 0;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int idx = (y * w + x) * 4;
            float r = img[idx + 0] / 255.0f;
            float g = img[idx + 1] / 255.0f;
            float b = img[idx + 2] / 255.0f;
            float a = img[idx + 3] / 255.0f;

            float lum = (r + g + b) / 3.0f;
            float inchiostro = (1.0f - lum) * a;
            grigio[y][x] = inchiostro;

            if (inchiostro > 0.2f) {
                if (x < min_x) min_x = x;
                if (x > max_x) max_x = x;
                if (y < min_y) min_y = y;
                if (y > max_y) max_y = y;
            }
        }
    }
    stbi_image_free(img);

    if (min_x > max_x || min_y > max_y) {
        for (int i = 0; i < DIM; i++) vettore_pixel[i] = 0.0f;
        return 1;
    }

    int box_w = max_x - min_x + 1;
    int box_h = max_y - min_y + 1;

    for (int y = 0; y < GRID; y++) {
        for (int x = 0; x < GRID; x++) {
            int x0 = min_x + (x * box_w) / GRID;
            int x1 = min_x + ((x + 1) * box_w) / GRID;
            int y0 = min_y + (y * box_h) / GRID;
            int y1 = min_y + ((y + 1) * box_h) / GRID;
            if (x1 <= x0) x1 = x0 + 1;
            if (y1 <= y0) y1 = y0 + 1;

            float somma = 0.0f;
            int count = 0;
            for (int sy = y0; sy < y1 && sy < h; sy++) {
                for (int sx = x0; sx < x1 && sx < w; sx++) {
                    somma += grigio[sy][sx];
                    count++;
                }
            }
            vettore_pixel[y * GRID + x] = (count > 0) ? (somma / count) : 0.0f;
        }
    }
    return 1;
}

void augmentImmagine(const float src[], float dst[]) {
    int shift_x = (rand() % 3) - 1;
    int shift_y = (rand() % 3) - 1;
    float scale_x = 0.85f + ((float)rand() / RAND_MAX) * 0.30f;
    float scale_y = 0.85f + ((float)rand() / RAND_MAX) * 0.30f;

    for (int y = 0; y < GRID; y++) {
        for (int x = 0; x < GRID; x++) {
            int sx = (int)((x - GRID / 2.0f) / scale_x + GRID / 2.0f) - shift_x;
            int sy = (int)((y - GRID / 2.0f) / scale_y + GRID / 2.0f) - shift_y;

            if (sx >= 0 && sx < GRID && sy >= 0 && sy < GRID) {
                float rumore = (((float)rand() / RAND_MAX) - 0.5f) * 0.05f;
                float val = src[sy * GRID + sx] + rumore;
                dst[y * GRID + x] = (val < 0.0f) ? 0.0f : (val > 1.0f ? 1.0f : val);
            } else {
                dst[y * GRID + x] = 0.0f;
            }
        }
    }
}

float sigmoide(float x) {
    return 1.0f / (1.0f + expf(-x));
}

// Restituisce il bit target (0.0 o 1.0) per la lettera 'indice_lettera' (0..7) sul neurone 'n' (0..2)
// Neurone 0 = bit più significativo (peso 4), Neurone 1 = bit centrale (peso 2), Neurone 2 = bit meno significativo (peso 1)
float getTargetBinario(int indice_lettera, int neurone) {
    int shift = (NUM_NEURONI - 1) - neurone;
    return (float)((indice_lettera >> shift) & 1);
}

int main() {
    srand(time(NULL));

    float w1[HIDDEN_SIZE][DIM], b1[HIDDEN_SIZE];
    float w2[NUM_NEURONI][HIDDEN_SIZE], b2[NUM_NEURONI];

    for (int h = 0; h < HIDDEN_SIZE; h++) {
        b1[h] = 0.0f;
        for (int i = 0; i < DIM; i++)
            w1[h][i] = (((float)rand() / RAND_MAX) - 0.5f) * 0.2f;
    }
    for (int o = 0; o < NUM_NEURONI; o++) {
        b2[o] = 0.0f;
        for (int h = 0; h < HIDDEN_SIZE; h++)
            w2[o][h] = (((float)rand() / RAND_MAX) - 0.5f) * 0.2f;
    }

    const char *file_training[NUM_LETTERE] = {
        "A.png", "B.png", "C.png", "D.png",
        "E.png", "F.png", "G.png", "H.png"
    };
    float dataset_x[NUM_LETTERE][DIM];

    printf("Caricamento dataset (8 lettere: A..H) e tabella verita':\n");
    for (int i = 0; i < NUM_LETTERE; i++) {
        if (!caricaImmaginePNG(file_training[i], dataset_x[i])) {
            printf("Assicurati di avere A.png, B.png, C.png, D.png, E.png, F.png, G.png, H.png nella cartella.\n");
            return 1;
        }
        printf("  Lettera %c -> Target Binario: [%.0f, %.0f, %.0f]\n",
               LETTERE[i],
               getTargetBinario(i, 0),
               getTargetBinario(i, 1),
               getTargetBinario(i, 2));
    }

    float lr = 0.08f;
    float weight_decay = 0.0002f;
    int epoche = 4000;

    // --- ADDESTRAMENTO CON TARGET BINARIO A 3 BIT ---
    printf("\nAddestramento dei 3 neuroni cooperanti in corso (%d epoche)...\n", epoche);
    for (int epoca = 0; epoca < epoche; epoca++) {
        for (int c = 0; c < NUM_LETTERE; c++) {
            float img_aug[DIM];
            if (epoca % 2 == 0) {
                for (int i = 0; i < DIM; i++) img_aug[i] = dataset_x[c][i];
            } else {
                augmentImmagine(dataset_x[c], img_aug);
            }

            // Forward Strato Nascosto
            float hidden[HIDDEN_SIZE];
            for (int h = 0; h < HIDDEN_SIZE; h++) {
                float sum = b1[h];
                for (int i = 0; i < DIM; i++) sum += img_aug[i] * w1[h][i];
                hidden[h] = sigmoide(sum);
            }

            // Forward Strato di Uscita (3 neuroni con sigmoide indipendente -> uscita 0..1)
            float out[NUM_NEURONI];
            for (int o = 0; o < NUM_NEURONI; o++) {
                float sum = b2[o];
                for (int h = 0; h < HIDDEN_SIZE; h++) sum += hidden[h] * w2[o][h];
                out[o] = sigmoide(sum);
            }

            // Backpropagation sull'errore binario di ciascuno dei 3 bit
            float delta_out[NUM_NEURONI];
            for (int o = 0; o < NUM_NEURONI; o++) {
                float target_bit = getTargetBinario(c, o);
                float errore = target_bit - out[o];
                // Derivata della sigmoide: out * (1 - out)
                delta_out[o] = errore * out[o] * (1.0f - out[o]);
            }

            float delta_hidden[HIDDEN_SIZE];
            for (int h = 0; h < HIDDEN_SIZE; h++) {
                float err = 0.0f;
                for (int o = 0; o < NUM_NEURONI; o++) err += delta_out[o] * w2[o][h];
                delta_hidden[h] = err * hidden[h] * (1.0f - hidden[h]);
            }

            // Aggiornamento pesi
            for (int o = 0; o < NUM_NEURONI; o++) {
                b2[o] += lr * delta_out[o];
                for (int h = 0; h < HIDDEN_SIZE; h++)
                    w2[o][h] = w2[o][h] * (1.0f - lr * weight_decay) + lr * delta_out[o] * hidden[h];
            }
            for (int h = 0; h < HIDDEN_SIZE; h++) {
                b1[h] += lr * delta_hidden[h];
                for (int i = 0; i < DIM; i++)
                    w1[h][i] = w1[h][i] * (1.0f - lr * weight_decay) + lr * delta_hidden[h] * img_aug[i];
            }
        }
    }
    printf("Addestramento completato!\n\n");

    // --- TEST E DECODIFICA BINARIA ---
    char file_test[256];
    printf("Inserisci il nome del file PNG da riconoscere (es. test.png): ");
    scanf("%255s", file_test);

    float input_test[DIM];
    if (!caricaImmaginePNG(file_test, input_test)) return 1;

    float hidden[HIDDEN_SIZE];
    for (int h = 0; h < HIDDEN_SIZE; h++) {
        float sum = b1[h];
        for (int i = 0; i < DIM; i++) sum += input_test[i] * w1[h][i];
        hidden[h] = sigmoide(sum);
    }

    int indice_decodificato = 0;
    int bits[NUM_NEURONI];
    float confidenza_totale = 1.0f;

    printf("\n--- USCITA BINARIA DEI 3 NEURONI ---\n");
    for (int o = 0; o < NUM_NEURONI; o++) {
        float sum = b2[o];
        for (int h = 0; h < HIDDEN_SIZE; h++) sum += hidden[h] * w2[o][h];
        float y = sigmoide(sum);

        // Soglia a 0.5 per decidere se il neurone emette 0 o 1
        bits[o] = (y >= 0.5f) ? 1 : 0;

        // Sposta a sinistra e aggiunge il bit corrente per ricostruire l'indice 0..7
        indice_decodificato = (indice_decodificato << 1) | bits[o];

        // Quanto è sicuro questo singolo neurone del suo bit
        float certezza_bit = (bits[o] == 1) ? y : (1.0f - y);
        confidenza_totale *= certezza_bit;

        printf("Neurone %d (Bit peso %d): uscita = %.4f  ->  Bit = %d (Certezza: %.1f%%)\n",
               o + 1, 1 << (NUM_NEURONI - 1 - o), y, bits[o], certezza_bit * 100.0f);
    }

    printf("\nCodice binario risultante: [%d%d%d] (Decimale: %d)\n",
           bits[0], bits[1], bits[2], indice_decodificato);
    printf(">>> La lettera nella foto e': %c (Confidenza combinata: %.2f%%) <<<\n",
           LETTERE[indice_decodificato], confidenza_totale * 100.0f);

    return 0;
}
