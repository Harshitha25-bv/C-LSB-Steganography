# LSB Image Steganography

A C-based Image Steganography project that hides secret file data inside BMP images using the **Least Significant Bit (LSB) technique**.

The project implements both encoding and decoding operations, allowing users to securely hide information inside an image and retrieve it later.

## Project Information

| Detail | Description |
|---|---|
| Project | LSB Image Steganography |
| Language | C |
| Technique | Least Significant Bit (LSB) |
| Image Format | BMP |
| Operations | Encoding and Decoding |

## Features

- Hides secret file data inside BMP images.
- Extracts hidden data from encoded images.
- Uses LSB manipulation for data encoding.
- Supports secret file extension and size encoding.
- Checks image capacity before encoding.
- Preserves the BMP image header.
- Uses command-line arguments for operations.

## Project Structure

| File | Description |
|---|---|
| `main.c` | Main program and operation selection |
| `encode.c` | Encoding implementation |
| `encode.h` | Encoding function declarations |
| `decode.c` | Decoding implementation |
| `decode.h` | Decoding function declarations |
| `types.h` | Project type definitions |
| `beautiful.bmp` | Sample BMP image |
| `secret.txt` | Sample secret text file |

## Working Principle

### Encoding
1. Read and validate command-line arguments.
2. Open the source BMP image and secret file.
3. Check whether the image has sufficient capacity.
4. Copy the BMP header.
5. Encode the magic string, secret file extension and file size.
6. Encode secret file data into the image using LSB manipulation.
7. Copy the remaining image data.

### Decoding
1. Open the encoded BMP image.
2. Verify the magic string.
3. Extract the secret file extension and size.
4. Decode the hidden data.
5. Reconstruct the original secret file.

## Concepts Used

- C Programming
- File Handling
- Bitwise Operators
- Pointers
- Structures
- Command-Line Arguments
- LSB Encoding and Decoding

## Learning Outcomes

Through this project, I gained practical experience in bit-level data manipulation, file handling, image processing and implementing encoding and decoding algorithms in C.

---

**Developed by:** Harshitha Bharadwaj V  
**Branch:** Electronics and Communication Engineering
