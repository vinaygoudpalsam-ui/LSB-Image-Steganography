# LSB Image Steganography in C

A C project that implements image steganography using the Least Significant Bit (LSB) technique to hide secret messages inside image data.

## Overview

The project uses bitwise operations to encode secret message bits into the least significant bits of image pixel data. It also provides decoding functionality to retrieve the hidden message.

## Features
- Encode secret messages into image data.
- Decode and retrieve hidden messages.
- Use LSB-based data hiding techniques.
- Perform bitwise operations for encoding and decoding.
- Handle image data through file operations.

## Technologies Used
- C Programming
- Pointers
- File Handling
- Bitwise Operations
- Image Processing Fundamentals

## Concepts Covered
- Least Significant Bit (LSB) Steganography
- Binary Data Manipulation
- Bitwise AND, OR, and Shift Operations
- File I/O Operations
- Encoding and Decoding Logic

## Compilation

Compile using GCC:

```bash
gcc *.c -o steganography
```

## Execution

Run the program according to the command-line arguments supported by the implementation.

## Learning Outcomes
- Understanding binary-level data manipulation.
- Applying bitwise operations in practical applications.
- Learning image-based data encoding and decoding.
- Improving file handling and pointer manipulation skills.
