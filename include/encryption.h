#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <stdbool.h>

/**
 * Encrypts image data using deterministic Fisher-Yates permutation and XOR layer.
 * @param data Pointer to raw pixel data (RGBA).
 * @param width Image width.
 * @param height Image height.
 * @param key Numeric key for deterministic seeding.
 * @return true on success, false on memory allocation failure.
 */
bool encrypt_pixels(unsigned char* data, int width, int height, int key);

/**
 * Decrypts image data by reversing the XOR layer and permutation.
 * @param data Pointer to raw pixel data (RGBA).
 * @param width Image width.
 * @param height Image height.
 * @param key Numeric key for deterministic seeding.
 * @return true on success, false on memory allocation failure.
 */
bool decrypt_pixels(unsigned char* data, int width, int height, int key);

#endif // ENCRYPTION_H