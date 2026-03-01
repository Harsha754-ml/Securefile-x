#include "encryption.h"
#include <stdlib.h>
#include <string.h>

bool encrypt_pixels(unsigned char* data, int width, int height, int key) {
    if (!data) return false;

    int pixelCount = width * height;
    int totalBytes = pixelCount * 4;

    int* indices = malloc(pixelCount * sizeof(int));
    unsigned char* tempData = malloc(totalBytes);
    if (!indices || !tempData) {
        free(indices);
        free(tempData);
        return false;
    }

    // Initialize and Shuffle indices deterministically
    for (int i = 0; i < pixelCount; i++) indices[i] = i;
    srand(key);
    for (int i = pixelCount - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }

    // Permutation Layer
    for (int i = 0; i < pixelCount; i++) {
        memcpy(&tempData[i * 4], &data[indices[i] * 4], 4);
    }
    memcpy(data, tempData, totalBytes);

    // XOR Layer
    for (int i = 0; i < totalBytes; i++) {
        data[i] ^= (unsigned char)(key * 31 + i % 97);
    }

    free(indices);
    free(tempData);
    return true;
}

bool decrypt_pixels(unsigned char* data, int width, int height, int key) {
    if (!data) return false;

    int pixelCount = width * height;
    int totalBytes = pixelCount * 4;

    // Reverse XOR Layer first
    for (int i = 0; i < totalBytes; i++) {
        data[i] ^= (unsigned char)(key * 31 + i % 97);
    }

    int* indices = malloc(pixelCount * sizeof(int));
    unsigned char* tempData = malloc(totalBytes);
    if (!indices || !tempData) {
        free(indices);
        free(tempData);
        return false;
    }

    // Reconstruct the same shuffle sequence
    for (int i = 0; i < pixelCount; i++) indices[i] = i;
    srand(key);
    for (int i = pixelCount - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }

    // Reverse Permutation
    for (int i = 0; i < pixelCount; i++) {
        memcpy(&tempData[indices[i] * 4], &data[i * 4], 4);
    }
    memcpy(data, tempData, totalBytes);

    free(indices);
    free(tempData);
    return true;
}