# [1] Lab Task

> Standard Library and POSIX extensions in C program

## [~] Objective

**1) Fundamental difference between C header file and shared library:**
Header file (.h) only contains declarations; function prototypes, macros, typedefs and struct definitions. It tells the compiler that a function like `printf()` exists and how to call it, but it has no machine code. It lives in `/usr/include/` and is used to compile time, when then preprocessor copies it into the source code.
A shared library (.so) contains the actual compiled machine code of the functions. It lives in `/lib/x86_64-linux-gnu/` (e.g: `libc.so.6`) and is loaded into memory at runtime by the dynamic linker.

|          | Header File                      | Shared Library           |
| -------- | -------------------------------- | ------------------------ |
| Contains | declarations, prototypes, macros | compiled machine code    |
| Location | `/usr/include`                   | `/lib/x86_64-linux-gnu/` |
| Used at  | compile time                     | runtime                  |

**2) Static and Dynamic linking:**
Linking means connecting names like `printf()` to the real code and addresses of those functions.

Static linking: at compile time the linker (`ld`) copies the needed machine code from the `.a` archive files directly into the executable.

- The binary is self-contained and does not need any `.so` file to run.
- To update a library, every program has to be recompiled.

Dynamic linking: the executable only stores references to shared libraries. The dynamic linker (`/lib64/ld-linux-x86-64.so.2`) loads the `.so` files when the program runs.

- If a required `.so` is missing, the program will not start.
- This is the default on Linux.

**3) ELF Header:**
Executable and Linkable Format is the binary format of executables on Linux. The ELF header is the first part of the file and holds the global information about it:

- Magic: `7c 45 4c 46 (.ELF)`, which shows it is a valid ELF file.
- Class; ELF64 means 64-bit
- Data: endianness (little endian)
- Type: EXEC (static) or DYN (dynamically linked)
- Machine: the CPU it is built for (`x86-64`). An ARM binary will not run on `x86-64`.
- Entry point address: where execution starts

---

### [?] Two Part C Standard Library

| Contains                              | Location         |
| ------------------------------------- | ---------------- |
| Declarations, prototypes, macros      | `/usr/included/` |
| Precompiled object code (archive)     | `/usr/lib/`      |
| Precompiled position-independent code | `/lib/`          |

---

### [?] Standard Library Files

**Physical Location:**

```bash
ls /usr/include/
ls /usr/include/stdio.h /usr/include/unistd.h
grep "printf" /usr/include/stdio.h | head -2
grep "getpid" /usr/include/unistd.h | head -2
```

**Static Linking:**

```bash
gcc -static procinfo.c -o infostatic
ls -lh infostatic
```

**Dynamic Linking:**

```bash
gcc procinfo.c -o infodynamic
ls -lh infodynamic
```

---

### [?] Three Views of an Executable

**ELF Header:**

```bash
readelf -h infodynamic
```

**Program Headers:**

```bash
readelf -l infodynamic
```

**Dynamic Section:**

```bash
readelf -d infodynamic
```

---

### [?] Command Reference

| Term                | Look For      | What It Tells                                                                     |
| ------------------- | ------------- | --------------------------------------------------------------------------------- |
| `readelf -h <file>` | Type, Machine | 'is this valid executable, that maches CPU architecture?'                         |
| `readelf -l <file>` | INTERP        | 'which dynamic linker must run first to handle shared libraries?'                 |
| `readelf -l <file>` | GNU_STACK     | 'is this stack secure or dangerously executable?'                                 |
| `readelf -l <file>` | LOAD (flags)  | 'which memory region are code, read-only data, or read-write data?'               |
| `readelf -d <file>` | NEEDED        | 'what external shared libraries must be mapped into memory before main() starts?' |

---

## [~] Project Structure

```
Lab1/
│── procinfo.c      │── ./infodynamic ./infostatic
└── README.md
```
