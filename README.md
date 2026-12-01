<div align="center">BitForge

Precision at the bit level.

A lightweight, portable C17 library for binary data processing, bit manipulation, and low-level file analysis.

""CI" (https://github.com/mrfoszczull/BitForge/actions/workflows/ci.yml/badge.svg)" (https://github.com/mrfoszczull/BitForge/actions/workflows/ci.yml)
""License: MIT" (https://img.shields.io/badge/License-MIT-yellow.svg)" (LICENSE)
""C Standard" (https://img.shields.io/badge/C-C17-blue.svg)" (https://en.wikipedia.org/wiki/C17_(C_standard_revision))

Inspect. Parse. Manipulate. Understand binary data.

</div>---

Overview

BitForge is a lightweight C17 library built for developers working close to the data.

It provides a consistent, low-level API for bit manipulation, binary streams, pattern matching, memory buffers, file I/O, endian-aware parsing, and structured binary format inspection.

From individual bits to complete executable file structures, BitForge aims to make binary data handling predictable, explicit, and efficient.

Supported formats

"PNG" · "BMP" · "WAV" · "ELF" · "PE / PE32+"

Designed around portability, explicit error handling, controlled resource ownership, and minimal runtime overhead.

Features

Core Operations

Module| Capabilities
Bit Manipulation| Set, clear, toggle, and inspect individual bits and bit ranges.
Bitwise Operations| Reverse, rotate, and swap bits in 8-bit values.
Bit Analysis| Count set bits and detect powers of two.
Bit Streams| Sequential MSB-first reading, skipping, and byte alignment.
Pattern Matching| Bit-level searching with custom masks and wildcard support.

Binary Data Handling

Module| Capabilities
Buffers| Read, write, append, clear, fill, copy, and compare caller-owned memory.
Memory Views| Zero-copy, read-only views over existing binary data.
File I/O| Binary file operations, seeking, positioning, and size inspection.
File Access| Read, write, append, and read/write modes.
Parser Utilities| Bounded endian-aware reads for integers, floating-point values, strings, and bitfields.
Format Detection| Identify supported binary formats directly from memory buffers.

Binary Format Parsers

Built-in parsers provide structured access to file metadata, headers, sections, and data regions.

Format| Capabilities
PNG| Signature validation, IHDR, chunks, and CRC-32.
BMP| File and DIB headers, row stride, and pixel views.
WAV| RIFF/WAVE containers, subchunks, format metadata, and data slices.
ELF| ELF32/ELF64, both byte orders, program and section headers, symbols, and relocations.
PE| DOS/MZ, COFF, PE32/PE32+ headers, data directories, sections, and RVA translation.

Design Principles

- Portable — C17-compatible API designed for Linux, Windows, and macOS.
- Lightweight — No external runtime dependencies.
- Memory-conscious — Caller-owned buffers and zero-copy parsing where applicable.
- Predictable — Explicit status codes and resource lifecycle management.
- Safe parsing — Bounded reads, bounds validation, and overflow checks.
- Consistent — Shared API conventions across modules and format parsers.

---

Requirements

Dependency| Requirement
C Compiler| C17 support
CMake| 3.20 or newer
Make| Optional — provided Makefile
cppcheck| Optional — static analysis
ClangFormat| Optional — code formatting
Doxygen| Optional — API documentation
Moxygen| Optional — Markdown documentation

---

Getting Started

Clone

git clone https://github.com/mrfoszczull/BitForge.git
cd BitForge

Build

cmake -S . -B build
cmake --build build

Install

cmake --install build --prefix "$PWD/install"

Installation Layout

Component| Location
Static library| "lib/libbitforge.a"
Public headers| "include/bitforge/"
Format headers| "include/bitforge/formats/"
CMake package| "lib/cmake/BitForge/"

«To install BitForge system-wide, use an appropriate installation prefix for your platform.»

---

CMake Integration

BitForge exports the "BitForge::bitforge" CMake target.

After installation, integrate it into your project with "find_package()".

CMakeLists.txt

cmake_minimum_required(VERSION 3.20)

project(MyApplication LANGUAGES C)

find_package(BitForge 2.0 CONFIG REQUIRED)

add_executable(my_app main.c)

target_link_libraries(my_app PRIVATE BitForge::bitforge)

For a custom installation prefix:

cmake -S . -B build \
    -DCMAKE_PREFIX_PATH="/path/to/bitforge/install"

Header Includes

Include only the modules required by your application:

#include <bitforge/bitops.h>
#include <bitforge/stream.h>
#include <bitforge/pattern.h>
#include <bitforge/buffer.h>
#include <bitforge/io.h>
#include <bitforge/parser.h>
#include <bitforge/format_detect.h>

#include <bitforge/formats/png.h>
#include <bitforge/formats/bmp.h>
#include <bitforge/formats/wav.h>
#include <bitforge/formats/elf.h>
#include <bitforge/formats/pe.h>

---

Documentation

Complete API documentation and module overviews are available in ""docs/"" (docs/README.md).

Core Modules

Module| Header| Documentation
Bit Operations| "bitforge/bitops.h"| "bitops.md" (docs/bitops.md)
Bit Streams| "bitforge/stream.h"| "stream.md" (docs/stream.md)
Pattern Matching| "bitforge/pattern.h"| "pattern.md" (docs/pattern.md)
Binary Buffers| "bitforge/buffer.h"| "buffer.md" (docs/buffer.md)
File I/O| "bitforge/io.h"| "io.md" (docs/io.md)
Parser Utilities| "bitforge/parser.h"| "parser.md" (docs/parser.md)
Format Detection| "bitforge/format_detect.h"| —
Status Codes| "bitforge/status.h"| "status.md" (docs/status.md)

Binary Format Parsers

Format| Header| Documentation
PNG| "bitforge/formats/png.h"| "formats_png.md" (docs/formats_png.md)
BMP| "bitforge/formats/bmp.h"| "formats_bmp.md" (docs/formats_bmp.md)
WAV| "bitforge/formats/wav.h"| "formats_wav.md" (docs/formats_wav.md)
ELF| "bitforge/formats/elf.h"| "formats_elf.md" (docs/formats_elf.md)
PE| "bitforge/formats/pe.h"| "formats_pe.md" (docs/formats_pe.md)

«API Convention: Unless a function's return type specifies otherwise, functions return a "bf_status" value indicating success or failure.»

Regenerating Documentation

make docs

---

Testing & Quality

BitForge includes a test suite covering core functionality, binary I/O, parser utilities, and supported file formats.

Running Tests

Using CTest:

ctest --test-dir build --output-on-failure

Or using the provided Makefile:

make test

The test suite covers:

- Core modules: "bitops", "stream", "pattern", "buffer", "io", "status", and "parser".
- Format detection and parsers: "format_detect", "png", "bmp", "wav", "elf", and "pe".

Static Analysis & Formatting

Run the complete project checks:

make check

Format source files:

make format

Check formatting without modifying files:

make format-check

Sanitizers

AddressSanitizer and UndefinedBehaviorSanitizer can be enabled with "BITFORGE_ENABLE_SANITIZERS".

cmake -S . -B build-sanitize \
    -DCMAKE_BUILD_TYPE=Debug \
    -DBITFORGE_ENABLE_SANITIZERS=ON

cmake --build build-sanitize

ctest --test-dir build-sanitize --output-on-failure

---

Project Status

Current release: "v2.0.0"

Version 2.0.0 expands BitForge with endian-aware parser utilities and built-in binary format parsers.

What's Included

Category| Modules
Core functionality| Bit operations, streams, pattern matching, buffers
Binary I/O| File handling and binary data access
Parser utilities| Endian-aware integers, floats, strings, bitfields, and diagnostics
Format detection| Binary signature and header-based format identification
Media formats| PNG, BMP, WAV
Executable formats| ELF32/ELF64, PE32/PE32+

Memory & Resource Management

BitForge is designed to avoid mandatory dynamic allocation in buffer operations and format parsing.

The library relies on:

- Caller-provided memory buffers.
- Explicit bounds and overflow checks.
- Zero-copy data slices where appropriate.
- Explicit file handle lifecycle management through "bf_file_t".

This gives applications predictable memory behavior and direct control over resource ownership.

---

Contributing

Contributions, bug reports, and feature suggestions are welcome.

Before contributing, review ""CONTRIBUTING.md"" (docs/CONTRIBUTING.md) for development setup, coding guidelines, and the pull request process.

Before Submitting a Pull Request

make format
make check

Bug Reports & Feature Requests

"Open an issue" (https://github.com/mrfoszczull/BitForge/issues).

Please include:

- BitForge version.
- Operating system and architecture.
- Compiler and version.
- A minimal reproducible example, when applicable.

---

Security

If you discover a potential security vulnerability, do not report it through public GitHub issues.

Please submit a private report through GitHub Security Advisories.

See ""SECURITY.md"" (docs/SECURITY.md) for the complete security policy, including reporting requirements and vulnerability handling procedures.

Security fixes are provided for the latest stable release.

---

License

BitForge is distributed under the MIT License.

See ""LICENSE"" (LICENSE) for details.

---

<div align="center">BitForge · Lightweight. Portable. Precise.

Built for developers who work close to the bits.

</div>
