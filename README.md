# MP3 ID3 Tag Editor in C

## Project Overview
This is a **command-line utility** written in C to read and edit ID3 metadata tags in MP3 audio files. Users can view and modify attributes like **title, artist, album, year, genre, and comments**.

---

## Core Implementation
- **Big-endian to little-endian conversion** for proper tag size reading  
- **Binary file I/O operations** to maintain MP3 file integrity  
- **Dynamic memory allocation** for handling variable-sized tag data  

---

## Features
- Read ID3v1 and ID3v2 tags from MP3 files  
- Edit tag attributes (title, artist, album, year, genre, comments)  
- Safe modification preserving the original MP3 file structure  
- Works via simple command-line interface  

---

## Requirements
- C compiler (GCC recommended)  
- Standard C libraries (`stdio.h`, `stdlib.h`, `string.h`, etc.)  

---

