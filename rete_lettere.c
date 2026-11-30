#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define GRID 16                 // Griglia normalizzata 16x16
#define DIM (GRID * GRID)       // 256 ingressi
#define HIDDEN_SIZE 96          // 96 neuroni nascosti per maggiore capacità di generalizzazione
#define NUM_NEURONI 5           // 5 neuroni -> 2^5 = 32 combinazioni binarie
#define NUM_CARATTERI 32        // A-Z (26) + 1-5 (5) + 0 (1) = 32 caratteri

const char CARATTERI[NUM_CARATTERI] = {
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H',
    'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P',
    'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X',
    'Y', 'Z', '1', '2', '3', '4', '5', '0'
};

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

// Data Augmentation avanzata: scala, traslazione, inclinazione (shear), spessore tratto e rumore
void augmentImmagine(const float src[], float dst[]) {
    float shift_x = (((float)rand() / RAND_MAX) - 0.5f) * 3.0f;  // -1.5 .. +1.5
    float shift_y = (((float)rand() / RAND_MAX) - 0.5f) * 2.0f;  // -1.0 .. +1.0
    float scale_x = 0.72f + ((float)rand() / RAND_MAX) * 0.56f;  // 0.72 .. 1.28
    float scale_y = 0.82f + ((float)rand() / RAND_MAX) * 0.36f;  // 0.82 .. 1.18
    float shear_x = (((float)rand() / RAND_MAX) - 0.5f) * 0.35f; // Inclinazione corsiva
    float gamma   = 0.75f + ((float)rand() / RAND_MAX) * 0.55f;  // Simula tratto più spesso o sottile

    float cx = GRID / 2.0f;
    float cy = GRID / 2.0f;

    for (int y = 0; y < GRID; y++) {
        for (int x = 0; x < GRID; x++) {
            float dx = (x - cx) / scale_x - shear_x * (y - cy) - shift_x;
            float dy = (y - cy) / scale_y - shift_y;

            int sx = (int)roundf(dx + cx);
            int sy = (int)roundf(dy + cy);

            if (sx >= 0 && sx < GRID && sy >= 0 && sy < GRID) {
                float val = src[sy * GRID + sx];
                if (val > 0.01f) val = powf(val, gamma);
                float rumore = (((float)rand() / RAND_MAX) - 0.5f) * 0.06f;
                val += rumore;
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

float getTargetBinario(int indice_carattere, int neurone) {
    int shift = (NUM_NEURONI - 1) - neurone;
    return (float)((indice_carattere >> shift) & 1);
}

int main() {
    srand(time(NULL));

    float w1[HIDDEN_SIZE][DIM], b1[HIDDEN_SIZE];
    float w2[NUM_NEURONI][HIDDEN_SIZE], b2[NUM_NEURONI];

    // Inizializzazione Xavier/Glorot per evitare saturazione iniziale
    float scale1 = sqrtf(2.0f / (DIM + HIDDEN_SIZE));
    float scale2 = sqrtf(2.0f / (HIDDEN_SIZE + NUM_NEURONI));

    for (int h = 0; h < HIDDEN_SIZE; h++) {
        b1[h] = 0.0f;
        for (int i = 0; i < DIM; i++)
            w1[h][i] = (((float)rand() / RAND_MAX) * 2.0f - 1.0f) * scale1;
    }
    for (int o = 0; o < NUM_NEURONI; o++) {
        b2[o] = 0.0f;
        for (int h = 0; h < HIDDEN_SIZE; h++)
            w2[o][h] = (((float)rand() / RAND_MAX) * 2.0f - 1.0f) * scale2;
    }

    float dataset_x[NUM_CARATTERI][DIM];
    char filename[256];

    printf("Caricamento dataset (32 caratteri: A-Z, 1-5, 0) dalla cartella 'caratteri/'...\n");
    for (int i = 0; i < NUM_CARATTERI; i++) {
        snprintf(filename, sizeof(filename), "caratteri/%c.png", CARATTERI[i]);
        if (!caricaImmaginePNG(filename, dataset_x[i])) {
            printf("Assicurati di avere tutti i 32 file in 'caratteri/'.\n");
            return 1;
        }
    }

    float lr_iniziale = 0.035f;
    float weight_decay = 0.0001f;
    int epoche = 12000;

    printf("Addestramento dei 5 neuroni cooperanti in corso (%d epoche)...\n", epoche);
    for (int epoca = 0; epoca < epoche; epoca++) {
        // Decadimento progressivo del learning rate per stabilizzare i bit finali
        float lr = lr_iniziale * (1.0f - 0.7f * ((float)epoca / epoche));

        for (int c = 0; c < NUM_CARATTERI; c++) {
            float img_aug[DIM];
            if (epoca % 4 == 0) {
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

            // Forward Strato di Uscita (5 neuroni binari)
            float out[NUM_NEURONI];
            for (int o = 0; o < NUM_NEURONI; o++) {
                float sum = b2[o];
                for (int h = 0; h < HIDDEN_SIZE; h++) sum += hidden[h] * w2[o][h];
                out[o] = sigmoide(sum);
            }

            // Backpropagation con Binary Cross-Entropy
            float delta_out[NUM_NEURONI];
            for (int o = 0; o < NUM_NEURONI; o++) {
                delta_out[o] = getTargetBinario(c, o) - out[o];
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
    printf("Addestramento completato!\n");

    char file_test[256];
    while (1) {
        printf("\nInserisci il nome del file PNG da riconoscere (oppure 'esci' per terminare): ");
        scanf("%255s", file_test);

        if (strcmp(file_test, "esci") == 0) break;

        float input_test[DIM];
        if (!caricaImmaginePNG(file_test, input_test)) continue;

        float hidden[HIDDEN_SIZE];
        for (int h = 0; h < HIDDEN_SIZE; h++) {
            float sum = b1[h];
            for (int i = 0; i < DIM; i++) sum += input_test[i] * w1[h][i];
            hidden[h] = sigmoide(sum);
        }

        float out_test[NUM_NEURONI];
        printf("\n--- USCITA BINARIA DEI 5 NEURONI ---\n");
        for (int o = 0; o < NUM_NEURONI; o++) {
            float sum = b2[o];
            for (int h = 0; h < HIDDEN_SIZE; h++) sum += hidden[h] * w2[o][h];
            out_test[o] = sigmoide(sum);
            printf("Neurone %d (Bit peso %2d): uscita = %.4f (arrotondato: %d)\n",
                   o + 1, 1 << (NUM_NEURONI - 1 - o), out_test[o], (out_test[o] >= 0.5f) ? 1 : 0);
        }

        // Classifica i 2 candidati più vicini nello spazio binario a 5 bit
        int primo = 0, secondo = 1;
        float dist1 = 1e9f, dist2 = 1e9f;

        for (int c = 0; c < NUM_CARATTERI; c++) {
            float dist = 0.0f;
            for (int o = 0; o < NUM_NEURONI; o++) {
                float diff = getTargetBinario(c, o) - out_test[o];
                dist += diff * diff;
            }
            if (dist < dist1) {
                dist2 = dist1;
                secondo = primo;
                dist1 = dist;
                primo = c;
            } else if (dist < dist2) {
                dist2 = dist;
                secondo = c;
            }
        }

        float confidenza = (1.0f - (dist1 / (float)NUM_NEURONI)) * 100.0f;
        if (confidenza < 0.0f) confidenza = 0.0f;

        printf("\nTarget ideale di '%c': [%.0f%.0f%.0f%.0f%.0f]\n",
               CARATTERI[primo],
               getTargetBinario(primo, 0), getTargetBinario(primo, 1),
               getTargetBinario(primo, 2), getTargetBinario(primo, 3), getTargetBinario(primo, 4));
        printf(">>> 1a Scelta: %c (Confidenza: %.2f%%) | 2a Scelta: %c (distanza: %.3f) <<<\n",
               CARATTERI[primo], confidenza, CARATTERI[secondo], dist2);
    }

    return 0;
}
