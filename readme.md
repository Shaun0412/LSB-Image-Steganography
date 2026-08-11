# LSB Image Steganography

A command-line **C project that implements Least Significant Bit (LSB) steganography** to hide a secret file inside a BMP image. The project supports encoding and provides the interface required for decoding hidden data.

## Overview

This project demonstrates how data can be concealed inside an image by modifying the **least significant bits of image data bytes**.

The encoder embeds the following information into the BMP image:

1. Magic string
2. Secret file extension size
3. Secret file extension
4. Secret file size
5. Secret file contents

The remaining image data is then copied to the output stego image.

The project uses the magic string:

```text
#*
```

to identify encoded images.

## Features

- Encode a secret file into a BMP image
- LSB-based data hiding
- Decode operation interface
- BMP image validation
- Image capacity checking
- Secret file size detection
- Secret file extension storage
- Magic string encoding
- Preservation of the BMP header
- Custom output image filename
- Command-line interface

## How LSB Steganography Works

Each byte of secret data contains 8 bits.

The encoder reads 8 bytes from the image and stores one secret-data bit in the LSB of each image byte.

Conceptually:

```text
Secret byte
10100110
 ↓ ↓ ↓ ↓ ↓ ↓ ↓ ↓
Image bytes
xxxxxxx0 xxxxxxx1 xxxxxxx0 xxxxxxx1 ...
 ↓
LSB modified
xxxxxxx1 xxxxxxx0 xxxxxxx1 xxxxxxx0 ...
```

Only the least significant bit is modified, while the remaining bits of each image byte are preserved.

## Encoding Data Format

The secret information is embedded in the following order:

```text
+---------------------------+
|      BMP Header           |
+---------------------------+
|      Magic String         |
+---------------------------+
| Extension Size             |
+---------------------------+
| Secret File Extension     |
+---------------------------+
| Secret File Size          |
+---------------------------+
| Secret File Data          |
+---------------------------+
| Remaining Image Data      |
+---------------------------+
```

## Encoding Process

The encoding operation performs these steps:

1. Validate command-line arguments.
2. Verify that the source image has a `.bmp` extension.
3. Validate the secret file extension.
4. Open the source image, secret file, and output image.
5. Calculate the source image capacity.
6. Calculate the secret file size.
7. Verify that the image has enough capacity.
8. Copy the 54-byte BMP header.
9. Encode the magic string.
10. Encode the secret file extension size.
11. Encode the secret file extension.
12. Encode the secret file size.
13. Encode the secret file contents.
14. Copy the remaining image data.

The encoder uses binary file operations to process the image and secret file.

## Command-Line Usage

The program identifies the requested operation using:

```text
-e    Encode
-d    Decode
```

### Encoding

```bash
./steganography -e beautiful.bmp secret.cpp
```

By default, the encoded image is written to:

```text
stego.bmp
```

A custom output filename can also be specified:

```bash
./steganography -e beautiful.bmp secret.cpp output.bmp
```

The output filename must have a `.bmp` extension.

### Decoding

The program also supports the decoding operation:

```bash
./steganography -d stego.bmp
```

The provided decoding interface includes functions for decoding the magic string, secret-file extension size, secret-file extension, secret-file size, and secret message.

## Project Structure

```text
LSB-Steganography/
│
├── main.c
├── encode.c
├── encode.h
├── decode.h
├── common.h
├── types.h
├── beautiful.bmp
└── secret.cpp
```

### File Description

| File | Description |
|---|---|
| `main.c` | Handles command-line arguments and selects encoding or decoding |
| `encode.c` | Contains the complete encoding implementation |
| `encode.h` | Contains encoding structures and function declarations |
| `decode.h` | Contains decoding structures and function declarations |
| `common.h` | Contains common headers and the magic string |
| `types.h` | Defines status and operation-type enumerations |
| `beautiful.bmp` | Source BMP image used for encoding |
| `secret.cpp` | Example secret file |

## BMP Image Handling

The project works with BMP images and reads the image width and height from the BMP header.

The image size is calculated using:

```text
54 + (3 × height × width)
```

where:

- `54` represents the BMP header
- `3` represents the three bytes used for RGB data per pixel

The BMP header is copied unchanged to the output image before the secret data is embedded.

## Capacity Checking

Before encoding, the project verifies that the source image has sufficient capacity for:

- Magic string
- Secret file extension size
- Secret file extension
- Secret file size
- Secret file contents

If the image does not have sufficient capacity, encoding is stopped.

## File Handling

The source BMP image is opened using binary read mode:

```c
fopen(..., "rb");
```

The secret file is also opened in binary read mode.

The output stego image is created using:

```c
fopen(..., "wb");
```

This allows the project to work with raw binary data.

## Technologies Used

- **Language:** C
- **Compiler:** GCC
- **Image Format:** BMP
- **Technique:** LSB Steganography
- **Interface:** Command Line
- **File Handling:** Standard C File I/O

## C Concepts Demonstrated

- Structures
- Enumerations
- Pointers
- Arrays
- Strings
- Bitwise operations
- File handling
- Binary file I/O
- Command-line arguments
- Function decomposition
- Header files
- Error handling
- BMP file structure
- Data encoding at bit level

## Compilation

For the supplied encoding implementation:

```bash
gcc main.c encode.c -o steganography
```

Run the program using:

```bash
./steganography -e beautiful.bmp secret.cpp
```

If the complete decoding implementation is added as a separate source file, compile it along with the other source files:

```bash
gcc main.c encode.c decode.c -o steganography
```

## Example

### Encode

```bash
./steganography -e beautiful.bmp secret.cpp
```

The program validates the input files, checks image capacity, embeds the secret information using LSB encoding, and creates:

```text
stego.bmp
```

### Decode

```bash
./steganography -d stego.bmp
```

The decoding interface is designed to recover the encoded metadata and secret file data from the stego image.

## Limitations

- The encoder specifically requires a BMP source image.
- The source image must have sufficient capacity.
- The current image-size calculation assumes 3 bytes per pixel.
- The provided source files contain the decoding interface, but a complete decoding implementation source file was not included with the uploaded project files.
- The project is designed as a command-line application.

## Future Improvements

- Add and integrate the complete decoding implementation.
- Improve BMP header and format validation.
- Add automated encoding and decoding test cases.
- Improve error handling and file cleanup.
- Add command-line help and usage information.
- Improve support for different image and secret-file formats.

## Author

**Shaun Varghese**

Developed as a C programming project to practice **file handling, bitwise operations, command-line arguments, modular programming, and image steganography**.