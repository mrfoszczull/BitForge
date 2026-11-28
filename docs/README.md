# BitForge API Reference

**Version:** 2.0.0  
**Documentation:** Public API Reference

Welcome to the **BitForge 2.0.0 API Reference** — the technical documentation for the public BitForge API.

This documentation provides an overview of the available modules, their responsibilities, API conventions, data handling models, and supported file format parsers.

> **Documentation structure**
>
> - Module documentation is generated automatically from Doxygen comments in `include/bitforge/`.
> - This index is maintained manually.
> - Module pages can be regenerated using `make docs`.

---

## Table of Contents

1. [Modules](#modules)
   - [Core Modules](#core-modules)
   - [Format Parsers](#format-parsers)
2. [API Conventions](#api-conventions)
   - [Bit Indexing and Endianness](#bit-indexing-and-endianness)
   - [Buffer and Slice Model](#buffer-and-slice-model)
   - [File I/O Model](#file-io-model)
   - [Error Handling](#error-handling)
3. [Regenerating Documentation](#regenerating-documentation)
4. [Additional Resources](#additional-resources)

---

# Modules

BitForge is organized into two main module groups:

- **Core Modules** — fundamental bit manipulation, stream processing, memory management, parsing, and file I/O functionality.
- **Format Parsers** — specialized modules for reading and interpreting common binary file formats.

## Core Modules

The following modules provide the foundational functionality of the BitForge library.

| Module | Header | Description |
|:---|:---|:---|
| [bitops](bitops.md) | `bitforge/bitops.h` | Single-bit and bit-range operations on 8-bit values, including get, set, clear, toggle, swap, reverse, rotate, population count, and power-of-two checks. |
| [stream](stream.md) | `bitforge/stream.h` | Sequential MSB-first reading of arbitrary bit counts across byte boundaries, including bit skipping and byte alignment. |
| [pattern](pattern.md) | `bitforge/pattern.h` | Bit-level pattern matching and searching in streams, with custom masks and wildcard support. |
| [buffer](buffer.md) | `bitforge/buffer.h` | Non-owning memory views and caller-provided buffers with bounded reading, slicing, writing, appending, clearing, filling, comparing, and copying operations. |
| [io](io.md) | `bitforge/io.h` | Binary file operations, including opening, closing, reading, writing, seeking, retrieving the current position, and querying file size. |
| [parser](parser.md) | `bitforge/parser.h` | Endian-aware integer and IEEE 754 floating-point parsing, string handling, bitfields, signature and size validation, and diagnostics over `bf_stream_t`. |
| [status](status.md) | `bitforge/status.h` | Status codes (`bf_status`) returned by BitForge functions. |

## Format Parsers

BitForge provides dedicated parsers for several widely used binary file formats.

| Format | Module | Header | Description |
|:---|:---|:---|:---|
| **PNG** | [png](formats_png.md) | `bitforge/formats/png.h` | PNG 8-byte signature validation, `IHDR` parsing, chunk stream reading, and ISO 3309 / IEEE 802.3 CRC-32 calculation and verification. |
| **BMP** | [bmp](formats_bmp.md) | `bitforge/formats/bmp.h` | BMP `"BM"` signature validation, 14-byte file header, DIB `BITMAPINFOHEADER`, 4-byte aligned row stride calculation, and zero-copy pixel slice views. |
| **WAV** | [wav](formats_wav.md) | `bitforge/formats/wav.h` | RIFF/WAVE header parsing, word-aligned RIFF subchunk reading, `fmt ` decoding, and zero-copy `"data"` sample slice views. |
| **ELF** | [elf](formats_elf.md) | `bitforge/formats/elf.h` | ELF32/ELF64 identification and headers (little-endian and big-endian), program and section headers, extended indices, symbols, dynamic entries, relocations, and slices. |
| **PE** | [pe](formats_pe.md) | `bitforge/formats/pe.h` | MZ/DOS header, `PE\0\0` signature and COFF header, PE32/PE32+ optional headers, data directories, section headers, RVA-to-file offset translation, and slices. |

---

# API Conventions

This section describes the conventions and design principles shared across the BitForge API.

Understanding these rules is important when working with binary data, memory buffers, streams, and file resources.

## Bit Indexing and Endianness

Bit ordering and byte ordering depend on the module being used.

BitForge intentionally distinguishes between bit-level operations, sequential stream processing, and multi-byte data interpretation.

| Module / Scope | Convention | Description |
|:---|:---|:---|
| `bitops.h` | **LSB-first (8-bit)** | Bit index `0` represents the least significant bit (`0x01`), while bit index `7` represents the most significant bit (`0x80`). |
| `stream.h`, `pattern.h` | **MSB-first** | Bits are read and matched from the most significant to the least significant bit across byte boundaries. |
| `parser.h` | **Explicit endianness** | Multi-byte integer, floating-point, and expectation helpers explicitly specify `BF_ENDIAN_LITTLE` or `BF_ENDIAN_BIG`. |
| `buffer.h`, `io.h` | **Byte-oriented** | Operations work with bytes and byte offsets rather than individual bits. |
| `formats/*` | **Format-defined** | Byte ordering follows the relevant file format specification (e.g. big-endian PNG chunks and CRC values, little-endian BMP/WAV/PE fields, and `EI_DATA` in ELF). |

**Important:** MSB-first bit processing and little-endian byte interpretation are separate concepts. The ordering used by one module should not be assumed to apply to another.

## Buffer and Slice Model

BitForge uses a lightweight memory model designed to avoid unnecessary allocations and copying.

### Memory Ownership

- `bf_buffer_t` represents a writable buffer backed by memory provided by the caller.
- `bf_view_t` provides read-only access to a specified byte range.
- Buffer operations do not allocate or free memory.
- Memory allocation and lifetime management remain the responsibility of the caller.

### Zero-Copy Slices

Format parsers operating over `bf_stream_t` may expose zero-copy slice or view structures, including:

- `bf_png_chunk_t`
- `bf_bmp_pixels_t`
- `bf_wav_chunk_t`
- `bf_wav_data_t`
- `bf_elf_slice_t`
- `bf_pe_slice_t`

These structures expose `data` pointers that refer directly to the underlying stream buffer.

**Memory lifetime requirements:**

1. The backing buffer must remain allocated while a slice is being used.
2. The backing buffer must not be modified while the slice is expected to represent its original data.
3. A slice must not outlive the memory it references.

This approach minimizes memory overhead and avoids unnecessary data copying when inspecting binary file structures.

## File I/O Model

The I/O module provides binary file operations through the `bf_file_t` structure.

File resources are managed explicitly by the caller.

### File Lifecycle

A typical file lifecycle consists of the following steps:

1. **Initialize** the file object.
2. **Open** the file using the appropriate access mode.
3. **Read or write** binary data.
4. **Close** the file to release the associated resource.

Example initialization:

```c
bf_file_t file = {0};
```

Use the following functions to manage file resources:

| Function | Purpose |
|:---|:---|
| `bf_io_open()` | Opens a file using the requested access mode. |
| `bf_io_close()` | Closes an opened file and releases its resources. |
| `bf_io_is_open()` | Checks whether a file object currently holds an open file handle. |

### Supported File Modes

| Mode | Description |
|:---|:---|
| `BF_FILE_READ` | Opens an existing file for reading. |
| `BF_FILE_WRITE` | Opens a file for writing, creating it if necessary or truncating it if it already exists. |
| `BF_FILE_APPEND` | Opens a file for appending, creating it if necessary. |
| `BF_FILE_READ_WRITE` | Opens an existing file for both reading and writing without truncating it. |

### Read and Write Operations

Read and write operations report the number of bytes processed through output parameters.

End-of-file behavior follows these rules:

- `BF_OK` may be returned when a read operation successfully processes some bytes before reaching the end of the file.
- `BF_EOF` indicates that no bytes could be read because the end of the file was reached.

### File Positioning

File positioning uses **absolute byte offsets** relative to the beginning of the file.

This makes file navigation predictable when inspecting binary structures at known offsets.

## Error Handling

BitForge uses explicit status codes to communicate the result of API operations.

Functions returning `bf_status` report success or failure through a defined set of status values.

### Status Codes

| Status | Meaning |
|:---|:---|
| `BF_OK` | Operation completed successfully. |
| `BF_EINVAL` | Invalid argument or parameter. |
| `BF_EOF` | End of file or stream reached. |
| `BF_EFORMAT` | Invalid or unsupported data format. |
| `BF_EOVERFLOW` | Arithmetic or size overflow detected. |
| `BF_ENOTFOUND` | Requested element or resource not found. |
| `BF_EUNSUPPORTED` | Requested operation or feature is unsupported. |
| `BF_EIO` | Input/output operation failed. |
| `BF_ENOMEM` | Memory allocation failed. |

### Recommended Usage

Always check the returned status before accessing output parameters or relying on the result of an operation.

Example:

```c
bf_status status = bf_some_operation(/* arguments */);

if (status != BF_OK) {
    /* Handle the error */
    return status;
}

/* Safely use the output values */
```

For the complete list of status codes and their meanings, see [status](status.md).

---

# Regenerating Documentation

BitForge API documentation is generated using **Doxygen** and **Moxygen**.

To regenerate the module documentation, run the following command from the project root:

```bash
make docs
```

This command:

1. Runs Doxygen to extract API documentation from source comments.
2. Uses Moxygen to generate Markdown documentation.
3. Writes the generated module pages into the documentation directory.

> **Note:** The main API index is maintained manually. Regenerating the documentation updates the module pages but does not automatically maintain this index.

---

# Additional Resources

The following resources provide further information about the project, contribution process, and security practices.

| Resource | Description |
|:---|:---|
| [Project README](../README.md) | Project overview, features, and getting started instructions. |
| [Contributing Guidelines](CONTRIBUTING.md) | Guidelines for contributing to BitForge. |
| [Security Policy](SECURITY.md) | Information about reporting security vulnerabilities. |

---

<sub>BitForge 2.0.0 · API Reference</sub>
