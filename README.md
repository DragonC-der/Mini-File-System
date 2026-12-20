# Mini File System

A Unix-style file system implemented from scratch in **C++17**, featuring block-level storage, inode-based metadata, bitmap allocation, hierarchical directories, and persistent file operations.

It includes two ways to interact with the filesystem:

- A native C++ command-line interface.
- An interactive browser-based terminal powered by WebAssembly.

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue?logo=cplusplus)
![WebAssembly](https://img.shields.io/badge/WebAssembly-enabled-654FF0?logo=webassembly)
![Emscripten](https://img.shields.io/badge/Emscripten-supported-ffffff?logo=emscripten)
![License](https://img.shields.io/badge/license-MIT-lightgrey)

---

## 🚀 Live Browser Demo

[![Live Demo](https://img.shields.io/badge/Live%20Demo-Try%20in%20Browser-8ca77b?style=for-the-badge)](https://dragonc-der.github.io/Mini-File-System/)

**[Open Mini File System – Interactive Browser Demo](https://dragonc-der.github.io/Mini-File-System/)**

Explore the filesystem directly in your browser without installing a compiler or setting up a local environment.

The browser demo provides:

- Interactive terminal powered by xterm.js.
- C++ filesystem compiled into WebAssembly using Emscripten.
- Directory creation, navigation, and file operations.
- File content management and metadata inspection.
- Dynamic working-directory prompt.
- Reset functionality to initialize a fresh filesystem.
- Terminal-style interface with command output.

The browser interface communicates with the actual C++ filesystem implementation through a lightweight WebAssembly adapter. It does not use a separate JavaScript filesystem implementation.

**Note:** The native version stores data persistently in `disk.img`. The browser version uses an in-memory virtual filesystem, so changes are maintained during the current page session but are not permanent across page reloads.

---

## Overview

The goal of this project is to understand what happens underneath high-level file operations such as `open`, `read`, `write`, and `mkdir`.

Instead of using the host operating system's normal directory structure for the filesystem itself, the project stores its own metadata and file contents inside a **10 MB virtual disk image** (`disk.img`).

The filesystem can be closed and mounted again without losing its state.

The design is inspired by classic Unix-style filesystem concepts while remaining intentionally small enough to understand and experiment with.

---

## Features

### Core Filesystem

- Persistent virtual disk backed by a single `.img` file.
- Superblock containing filesystem layout information.
- Inode table for files and directories.
- Separate inode and block bitmaps for allocation tracking.
- 12 direct block pointers and 1 single-indirect pointer per inode.
- Hierarchical directories represented by directory-entry records (`name → inode number`).
- File creation, overwrite, append, reading, and deletion.
- Directory creation, removal, navigation, and listing.
- Recursive directory-size calculation used by `ls` and `stat`.
- Disk usage reporting through `df`.
- Interactive shell-like command-line interface.

### Browser-Based Interface

- Interactive browser terminal using xterm.js.
- WebAssembly compilation using Emscripten.
- Direct integration with the C++ filesystem core.
- Dynamic current-directory prompt.
- In-browser filesystem operations without a backend server.
- In-session virtual disk state.
- Reset functionality to initialize a fresh filesystem.

### Implementation

- Modular C++17 implementation.
- Block-level disk read/write operations.
- Inode and data-block allocation management.
- Direct and single-indirect block addressing.
- Metadata serialization and deserialization.
- Error handling for invalid filesystem operations.

---

## File-System Layout

The virtual disk is divided into metadata and data regions:

```text
+-----------------------+
| Superblock            |
+-----------------------+
| Inode bitmap          |
+-----------------------+
| Block bitmap          |
+-----------------------+
| Inode table           |
+-----------------------+
| Data blocks           |
| - file contents       |
| - directory entries   |
| - indirect pointers   |
+-----------------------+
```

The current configuration is:

| Property | Value |
|---|---:|
| Virtual disk size | 10 MB |
| Block size | 512 bytes |
| Total blocks | 20,480 |
| Maximum inodes | 1,024 |
| Direct pointers per inode | 12 |
| Pointers in one indirect block | 128 |
| Maximum file data size | About 71.5 KB |

---

## Inodes and Direct/Indirect Blocks

Each file or directory is represented by an inode.

The inode stores metadata such as file type, size, and block pointers. The filename is stored in its parent directory entry rather than inside the inode.

```cpp
struct Inode {
    int mode;
    int size;
    int direct[12];
    int indirect;
    int used;
};
```

The filesystem uses:

- **Direct pointers:** Point directly to data blocks.
- **Single-indirect pointer:** Points to a block containing additional data-block addresses.

For larger files, the indirect pointer allows the filesystem to address more data than the direct pointers alone.

This is a simplified design: there is currently no double-indirect addressing, which is why the maximum file size is limited.

---

## Directory Representation

Directories use the same underlying block mechanism as files, but their data is interpreted as directory entries.

```text
name -> inode number
```

Each directory also contains `.` and `..` entries.

Commands such as `ls`, `cd`, `mkdir`, and `rmdir` operate on these entries and their associated inodes.

---

## Directory Size

Directory size displayed by `ls` and `stat` is the **logical total size of files contained in the directory recursively**.

For example:

```text
/docs
  notes.txt       100 bytes
  /code
    main.cpp      250 bytes
```

The displayed size of `/docs` is:

```text
100 + 250 = 350 bytes
```

This is separate from the number of blocks physically allocated to the directory inode itself. `stat` reports allocated blocks independently.

---

## Getting Started – Native Version

### Requirements

- C++17-compatible compiler (`g++` or `clang++`).
- `make`.

### Build

Clone the repository:

```bash
git clone https://github.com/DragonC-der/Mini-File-System.git
cd Mini-File-System
```

Compile using Make:

```bash
make
```

Alternatively, use the provided build script:

```bash
./build.sh
```

### Run

```bash
./minifs
```

If no disk image exists, the program formats a new one. If an existing image is supplied, it mounts that filesystem.

You can also specify a custom disk image:

```bash
./minifs mydisk.img
```

The native version maintains filesystem data in the disk image across process restarts.

---

## Running the Browser Demo Locally

The browser version uses Emscripten to compile the C++ filesystem into WebAssembly.

### Requirements

- Emscripten SDK.
- Python 3.
- A modern web browser.

### 1. Activate Emscripten

If Emscripten is installed under `~/emsdk`:

```bash
cd ~/emsdk
source ./emsdk_env.sh
```

### 2. Build the WebAssembly Module

Return to the repository root:

```bash
cd ~/Mini-File-System
chmod +x web-demo/build.sh
./web-demo/build.sh
```

The build script compiles the filesystem implementation and generates:

```text
web-demo/
├── minifs.js
└── minifs.wasm
```

### 3. Start the Local Web Server

```bash
cd web-demo
python3 -m http.server 8000
```

Open the following URL in your browser:

```text
http://localhost:8000
```

The browser terminal is now ready to use.

**Note:** A local HTTP server is required because browsers generally restrict loading WebAssembly files directly through the `file://` protocol.

---

## Command Reference

The filesystem supports the following commands.

| Command | Description |
|---|---|
| `mkdir <name>` | Create a directory |
| `rmdir <name>` | Remove an empty directory |
| `cd <name>` | Enter a directory |
| `cd ..` | Move to the parent directory |
| `pwd` | Print the current path |
| `ls` | List entries and their logical sizes |
| `tree` | Display the directory tree |
| `touch <name>` | Create an empty file |
| `write <name> <text>` | Create or overwrite a file |
| `append <name> <text>` | Append to an existing file |
| `cat <name>` | Print file contents |
| `rm <name>` | Remove a file |
| `stat <name>` | Display inode and size/block metadata |
| `df` | Display filesystem disk usage |

Additional browser terminal commands:

| Command | Description |
|---|---|
| `help` | Display available commands |
| `clear` | Clear the terminal output |
| `reset` | Reinitialize the virtual filesystem |

The native CLI also supports `exit` to terminate the program.

---

## Example

```text
minifs:/$ mkdir projects

minifs:/$ cd projects

minifs:/projects$ mkdir code

minifs:/projects$ write notes.txt Hello, file system!

minifs:/projects$ cd code

minifs:/projects/code$ write main.cpp int main() {}

minifs:/projects/code$ cd ..

minifs:/projects$ ls

d      13  code/
-      19  notes.txt

minifs:/projects$ stat code

Name:   code
Inode:  3
Type:   directory
Size:   13 bytes
Blocks: 1 (512 bytes)
```

The native version persists this state in the disk image, so closing and reopening the program preserves the filesystem contents.

---

## Architecture

The project follows a modular architecture that separates the command-line interface, filesystem operations, metadata management, directory handling, file data operations, and low-level disk I/O.

### Native Architecture

```text
                  +----------------+
                  |    main.cpp    |
                  |   CLI / REPL   |
                  +--------+-------+
                           |
                  +--------v-------+
                  |   fs_ops.cpp   |
                  | User operations|
                  +--------+-------+
                           |
          +----------------+----------------+
          |                |                |
   +------v------+  +------v------+  +------v------+
   | fs_dir.cpp  |  | fs_data.cpp |  | fs_core.cpp |
   | Directories |  | File data   |  | Metadata /  |
   | & entries   |  | read/write  |  | allocation  |
   +------+------+  +------+------+  +------+------+
          |                |                |
          +----------------+----------------+
                           |
                    +------v------+
                    |  disk.cpp   |
                    |  Block I/O  |
                    +------+------+
                           |
                     disk.img file
```

### Browser Architecture

```text
+-----------------------------+
|         index.html          |
|     xterm.js Terminal       |
+--------------+--------------+
               |
               v
+-----------------------------+
|        browser.cpp          |
|   Command Adapter (C++)     |
+--------------+--------------+
               |
               v
+-----------------------------+
|     C++ Filesystem Core     |
|                             |
| fs_ops.cpp / fs_dir.cpp     |
| fs_data.cpp / fs_core.cpp   |
| disk.cpp                    |
+--------------+--------------+
               |
               v
+-----------------------------+
|   Emscripten Virtual Disk   |
|          MEMFS              |
+-----------------------------+
```

The browser adapter exposes selected filesystem operations to JavaScript through Emscripten. The underlying filesystem logic remains in C++.

---

## Project Structure

```text
Mini-File-System/
│
├── include/
│   └── fs.h                  # Data structures and FileSystem declarations
│
├── src/
│   ├── disk.cpp              # Raw block-level disk I/O
│   ├── fs_core.cpp           # Format/mount, bitmaps, inode allocation
│   ├── fs_dir.cpp            # Directory entry operations
│   ├── fs_data.cpp           # File data read/write and block management
│   ├── fs_ops.cpp            # User-facing filesystem operations
│   └── main.cpp              # Interactive native CLI
│
├── web-demo/
│   ├── index.html            # Browser terminal interface
│   ├── browser.cpp           # C++ to JavaScript command adapter
│   ├── build.sh              # WebAssembly build script
│   ├── minifs.js             # Generated JavaScript glue
│   └── minifs.wasm           # Compiled WebAssembly module
│
├── Makefile
├── build.sh
└── README.md
```

`minifs.js` and `minifs.wasm` are generated build artifacts required to serve the browser demo.

---

## Deployment

The browser demo is hosted using **GitHub Pages**.

**Live URL:** [https://dragonc-der.github.io/Mini-File-System/](https://dragonc-der.github.io/Mini-File-System/)

Deployment details:

- Static frontend hosted through GitHub Pages.
- C++ filesystem compiled into WebAssembly.
- Automated deployment using GitHub Actions.
- No backend server required for filesystem operations.
- Browser execution through the user's local WebAssembly runtime.

The deployment workflow publishes the contents of `web-demo/` when changes are pushed to the configured deployment branch.

---

## Limitations

This project is intentionally small and educational. The following features are not implemented:

- No journaling or crash-recovery mechanism.
- No concurrency control or multi-user support.
- No file permissions or ownership model.
- No timestamps.
- No symbolic links.
- No double- or triple-indirect block addressing.
- Directory growth is limited by the current directory data-block implementation.

A crash in the middle of an update can therefore leave on-disk metadata inconsistent.

The browser demo additionally uses an in-memory virtual disk, so its filesystem state is not persistent across page reloads.

---

## Possible Extensions

- Add journaling or a write-ahead log.
- Add double-indirect block pointers.
- Add file permissions and timestamps.
- Add symbolic links.
- Add automated tests for mount/format, allocation, file operations, and recovery scenarios.
- Add integrity-check and filesystem consistency utilities.
- Extend browser-side filesystem persistence.
- Add more interactive filesystem inspection tools.

---

## What This Project Demonstrates

This project is primarily an exploration of **operating-system and filesystem fundamentals**:

- Block-based storage.
- Inodes and inode allocation.
- Bitmap-based free-space management.
- Hierarchical directory structures.
- Direct and indirect block addressing.
- Disk abstraction and block-level I/O.
- Metadata serialization and deserialization.
- Filesystem mounting and persistence.
- File and directory operations.
- C++ modular design.
- WebAssembly compilation and browser integration.

It is not intended to be a production filesystem. The implementation is deliberately compact and focused on understanding the underlying mechanisms.

---

## License

This project is licensed under the MIT License.