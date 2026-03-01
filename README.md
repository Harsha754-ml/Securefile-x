# SecureFileX

SecureFileX is a lightweight, GUI-based image encryption utility written in C using the Raylib framework. It provides a visual interface for securing images through deterministic pixel permutation and bitwise transformation.

## Features

- **Drag-and-Drop Interface:** Seamlessly load PNG or JPG files by dropping them into the window.
- **Deterministic Shuffle:** Uses the Fisher-Yates algorithm for high-entropy pixel rearrangement.
- **Symmetric Encryption:** Single numeric key for both encryption and restoration.
- **Cross-Platform:** Compiles on Windows (MinGW), Linux, and macOS.
- **Zero Dependencies:** Only requires standard C libraries and Raylib.

## How It Works

1. **Permutation Layer:** The image pixels are remapped to new coordinates using a pseudo-random sequence seeded by your numeric key.
2. **XOR Layer:** Every byte in the resulting buffer undergoes a bitwise XOR transformation to further obfuscate the data.
3. **Decryption:** The process is reversed by undoing the XOR layer and re-calculating the exact same shuffle sequence to restore pixels to their original indices.

## Compilation

### Windows (MinGW)
Ensure `raylib` is installed and in your path.
```bash
gcc src/main.c src/encryption.c -Iinclude -o SecureFileX.exe -lraylib -lgdi32 -lwinmm
```

### Linux (Debian/Ubuntu)
```bash
make
./SecureFileX
```

## Usage

1. Launch the application.
2. Enter a **Numeric Key** in the input box.
3. Drag and drop an image file (PNG/JPG) onto the window.
4. Press **[E]** to encrypt or **[D]** to decrypt.
5. Files are saved in the working directory as `encrypted_output.png` or `decrypted_output.png`.

## Security Disclaimer

**Note:** SecureFileX is intended for **educational and creative use**. While it provides significant visual obfuscation, it does not implement cryptographically secure primitives (like AES-GCM or ChaCha20). It is susceptible to advanced cryptanalysis if the key space is small. Do not use for sensitive, high-value data.

## Future Improvements

- [ ] **String Keys:** Implement SHA-256 hashing to allow alphanumeric passwords.
- [ ] **Batch Processing:** Support for encrypting entire folders of images.
- [ ] **Enhanced Obfuscation:** Add bit-rotation and multi-round Feistel network layers.
