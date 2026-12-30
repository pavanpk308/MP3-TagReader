# MP3 Tag Reader and Editor (ID3v2.3)

## 1. Project Overview

The **MP3 Tag Reader and Editor** is a C-based application used to read, display, and modify metadata stored in MP3 audio files.

MP3 files contain audio data along with metadata such as:
- Song Title
- Artist Name
- Album Name
- Year
- Genre
- Comment

This metadata is stored using the **ID3 (Identify an MP3)** tagging format.

This project supports reading ID3 metadata and editing existing ID3v2.3 frames.

## 2. Features

### View Operation
- Reads ID3v2.3 metadata from an MP3 file.
- Extracts and displays the available tag information.
- Supports displaying:
  - Title (`TIT2`)
  - Artist (`TPE1`)
  - Album (`TALB`)
  - Year (`TYER`)
  - Genre (`TCON`)
  - Comment (`COMM`)

### Edit Operation
- Modifies existing ID3v2.3 metadata frames.
- Allows users to update individual tag values.
- Preserves the remaining metadata and audio data.
- Updates the ID3 tag header size after editing.
- Uses a temporary file (`temp.mp3`) to store the modified data before replacing the original file.

### Help Operation
- Displays the available application options.
- Provides information about the supported editing commands.

## 3. Technologies Used

- **Programming Language:** C
- **Standard:** C11
- **Concepts Used:**
  - File Handling
  - Structures
  - Pointers
  - Dynamic Memory Allocation
  - String Handling
  - Bitwise Operators
  - Binary File Processing
  - Command-Line Arguments

## 4. Project Structure

```text
mp3_tag_reader/
│
├── main.c
├── view.c
├── view.h
├── edit.c
├── edit.h
├── types.h
├── README.md
└── Makefile (optional)
```

### File Description

| File | Description |
|---|---|
| `main.c` | Contains the main function and application menu. |
| `view.c` | Implements the functionality for reading and displaying MP3 metadata. |
| `view.h` | Contains function declarations related to the view operation. |
| `edit.c` | Implements the functionality for modifying MP3 metadata. |
| `edit.h` | Contains function declarations related to the edit operation. |
| `types.h` | Contains structure definitions, macros, and common declarations. |
| `README.md` | Contains project documentation. |

## 5. ID3v2.3 Tag Structure

ID3v2.3 metadata is stored at the beginning of an MP3 file.

The ID3 header consists of 10 bytes.

| Byte Position | Description |
|---|---|
| 0–2 | Identifier (`ID3`) |
| 3 | Major version |
| 4 | Revision |
| 5 | Flags |
| 6–9 | Tag size (Synchsafe integer) |

Each metadata frame contains:
- Frame ID (4 bytes)
- Frame Size (4 bytes)
- Frame Flags (2 bytes)
- Frame Data (variable length)

### Common ID3v2.3 Frame Identifiers

| Frame ID | Description |
|---|---|
| `TIT2` | Title |
| `TPE1` | Artist |
| `TALB` | Album |
| `TYER` | Year |
| `TCON` | Genre |
| `COMM` | Comment |

## 6. Compilation

Make sure GCC is installed.

Compile the project using:

```bash
gcc -Wall -Wextra -std=c11 main.c view.c edit.c -o mp3_tag_reader
```

## 7. Execution

Run the application:

```bash
./mp3_tag_reader
```

After execution, the application displays a menu.

Choose one of the following operations:

1. View MP3 Tags
2. Edit MP3 Tags
3. Help
4. Exit

*The exact menu options depend on the implementation in `main.c`.*

## 8. View Operation

The View operation reads the MP3 file and extracts its ID3v2.3 metadata.

Example output:

```text
---------------- MP3 TAG DETAILS ----------------

Title   : Sample Song
Artist  : Sample Artist
Album   : Sample Album
Year    : 2025
Genre   : Rock
Comment : Sample Comment

--------------------------------------------------
```

*The displayed values depend on the selected MP3 file.*

## 9. Edit Operation

The Edit operation allows users to modify existing metadata.

### Supported Editing Options

| Option | Metadata | Frame ID |
|---|---|---|
| `-t` | Title | `TIT2` |
| `-a` | Artist | `TPE1` |
| `-A` | Album | `TALB` |
| `-y` | Year | `TYER` |
| `-G` | Genre | `TCON` |
| `-c` | Comment | `COMM` |

### Example Commands

```bash
./mp3_tag_reader -t "New Song Title" sample.mp3
```

```bash
./mp3_tag_reader -a "New Artist" sample.mp3
```

```bash
./mp3_tag_reader -A "New Album" sample.mp3
```

```bash
./mp3_tag_reader -y "2026" sample.mp3
```

```bash
./mp3_tag_reader -G "Rock" sample.mp3
```

```bash
./mp3_tag_reader -c "New Comment" sample.mp3
```

**Note:** These command examples assume your program accepts command-line arguments in this format. Adjust them if your actual `main.c` uses a different argument order or interactive input.

## 10. Big Endian and Synchsafe Conversion

ID3v2.3 uses two different integer representations.

### Big Endian Conversion

Frame sizes are stored as 4-byte Big Endian integers.

The project uses:

```c
unsigned int convert_Big_Endian(unsigned char *data);
```

This function converts four Big Endian bytes into an integer.

The reverse conversion is performed using:

```c
void convert_to_big_endian(unsigned int size, unsigned char *arr);
```

### Synchsafe Conversion

The ID3 header stores the total tag size as a Synchsafe integer.

Each byte uses only 7 bits, with the most significant bit set to zero.

The project uses:

```c
unsigned int read_synchsafe(unsigned char *data);
```

and:

```c
void write_synchsafe(unsigned int size, unsigned char *arr);
```

These functions decode and encode the ID3 header size.

## 11. Editing Process

The editing process follows these steps:

1. Open the original MP3 file.
2. Validate the ID3 header.
3. Read the existing tag size.
4. Search for the requested metadata frame.
5. Read the existing frame size.
6. Replace the selected frame data.
7. Calculate the difference between the old and new frame sizes.
8. Update the total ID3 tag size.
9. Write the modified metadata into `temp.mp3`.
10. Copy the remaining MP3 audio data.
11. Replace the original file with the temporary file.

### Editing Workflow

```text
        Start
          |
          v
    Open MP3 File
          |
          v
   Validate ID3 Header
          |
          v
    Read Frame Data
          |
          v
  Find Requested Frame
          |
          v
   Replace Frame Data
          |
          v
 Update Frame and Tag Sizes
          |
          v
    Write temp.mp3
          |
          v
 Copy Remaining Audio Data
          |
          v
 Replace Original MP3 File
          |
          v
         End
```

## 12. Error Handling

The application should handle common errors such as:

- MP3 file not found.
- Unable to open the file.
- Invalid ID3 header.
- Unsupported ID3 version.
- Requested metadata frame not found.
- Memory allocation failure.
- Error while reading or writing the file.
- Error while replacing the original file.

## 13. Limitations

- The editor supports only ID3v2.3 files.
- The editor modifies existing metadata frames; it does not create missing frames.
- The editing operation depends on the availability of the requested frame.
- The project does not modify the actual MP3 audio content.
- The editor uses a temporary file named `temp.mp3`; avoid simultaneous editing operations that could conflict with this filename.
- Keep a backup of important MP3 files before editing.

## 14. Future Enhancements

- Support for ID3v2.4.
- Ability to add missing metadata frames.
- Support for album artwork.
- Improved character encoding support.
- Better error reporting.
- A graphical user interface.
- Support for batch editing multiple MP3 files.

## 15. Conclusion

The MP3 Tag Reader and Editor project demonstrates practical implementation of C programming concepts such as file handling, structures, pointers, dynamic memory allocation, bitwise operations, and binary file processing.

It provides functionality to read and modify ID3v2.3 metadata without changing the actual MP3 audio data.

The project helps develop a better understanding of file formats, metadata structures, and low-level file manipulation using C.

