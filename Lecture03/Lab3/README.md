# [3] Lab Task

> Mapping Process Runtime Topography

## [~] Objective

Evaluate the physical address boundaries, separating static allocations (`.bss`) from dynamic regions (Heap, Stack) and navigating runtime program contexts using specialized subcommands inside the GNU Debugger (`GDB`).

---

### [?] Laboratory Procedures

**Building Executable:**

```bash
gcc -g mapping.c -o testproc
gdb ./testproc
```

**Setting Breakpoints and Runtime:**

```bash
(gdb) break 17
Breakpoint 1 at 0x9fc: file mapping.c, line 18.
(gdb) run
Starting program: OS-Program/LectureThree/Lab3/testproc
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/usr/lib/libthread_db.so.1".
~ mapping addresses ~
bss (global): 0xaaaaaaac0054
stack (local): 0xffffffffd4fc
heap (dynamic): 0xaaaaaaac1010

Breakpoint 1, main () at mapping.c:18
18   printf("~ ready for GDB inspection ~\n");
```

**Mapping Static BSS Segment Bounds:**

```bash
(gdb) info files
Symbols from "OS-Program/LectureThree/Lab3/testproc".
Native process:
 Using the running image of child process 54204.
 While running this, GDB does not access memory from...
Local exec file:
 'OS-Program/LectureThree/Lab3/testproc', file type elf64-littleaarch64.
 Entry point: 0xaaaaaaaa0840
 0x0000aaaaaaaa02a8 - 0x0000aaaaaaaa02cc is .note.gnu.build-id
 0x0000aaaaaaaa02cc - 0x0000aaaaaaaa02e7 is .interp
 0x0000aaaaaaaa02e8 - 0x0000aaaaaaaa0304 is .gnu.hash
 0x0000aaaaaaaa0308 - 0x0000aaaaaaaa0470 is .dynsym
 0x0000aaaaaaaa0470 - 0x0000aaaaaaaa054e is .dynstr
 0x0000aaaaaaaa054e - 0x0000aaaaaaaa056c is .gnu.version
 0x0000aaaaaaaa0570 - 0x0000aaaaaaaa05c0 is .gnu.version_r
 0x0000aaaaaaaa05c0 - 0x0000aaaaaaaa0698 is .rela.dyn
 0x0000aaaaaaaa0698 - 0x0000aaaaaaaa0758 is .rela.plt
 0x0000aaaaaaaa0758 - 0x0000aaaaaaaa0774 is .init
```

**Extracting OS Kernel Address Tables:**

```bash
(gdb) info proc mappings
process 54204
Mapped address spaces:

Start Addr         End Addr           Size               Offset             Perms File
0x0000aaaaaaaa0000 0x0000aaaaaaaa1000 0x1000             0x0                r-xp  OS-Program/LectureThree/Lab3/testproc
0x0000aaaaaaabf000 0x0000aaaaaaac0000 0x1000             0xf000             r--p  OS-Program/LectureThree/Lab3/testproc
0x0000aaaaaaac0000 0x0000aaaaaaac1000 0x1000             0x10000            rw-p  OS-Program/LectureThree/Lab3/testproc
0x0000aaaaaaac1000 0x0000aaaaaac00000 0x13f000           0x0                rw-p  [heap]
0x0000fffff7dd0000 0x0000fffff7f7f000 0x1af000           0x0                r-xp  /usr/lib/libc.so.6
0x0000fffff7f7f000 0x0000fffff7f8d000 0xe000             0x1af000           ---p  /usr/lib/libc.so.6
0x0000fffff7f8d000 0x0000fffff7f90000 0x3000             0x1bd000           r--p  /usr/lib/libc.so.6
```

**Auditing Local Register States and Low-Level Cells:**

```bash
(gdb) print stack_local_var
$2 = 42
(gdb) print &stack_local_var
$3 = (int *) 0xffffffffd4fc
(gdb) x/4wx $sp
0xffffffffd4f0: 0x00000000 0x00000000 0x00000000 0x0000002a
```

**Examine the Heap Data Pool:**

```bash
(gdb) print heap_ptr
$4 = (int *) 0xaaaaaaac1010
(gdb) x/1wd heap_ptr
0xaaaaaaac1010: 99
```

> Note: perform workspace demobilization (`continue` & `quit`), after reviewing the output of the examine command.

---

### [?] Deliverables

**1) Address Table:**

| Region                                                                                                                                                                                                                                  | Start                            | Stop                 |
| --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------- | -------------------- |
| `.bss`                                                                                                                                                                                                                                  | TODO (from `info files`)         | TODO                 |
| [heap]                                                                                                                                                                                                                                  | `0x0000aaaaaaac1000`             | `0x0000aaaaaac00000` |
| [stack]                                                                                                                                                                                                                                 | TODO (from `info proc mappings`) | TODO                 |
| The variable addresses are `bss_global_var` = `0xaaaaaaac0054`, `heap_ptr` = `0xaaaaaaac1010` (inside [heap]) and `stack_local_var` = `0xffffffffd4fc`. The order from low to high is: text, data, bss, heap, then the stack far above. |

**2) Explaining `x/1wd`:**

| Part | Meaning                        |
| ---- | ------------------------------ |
| `x`  | examine memory                 |
| `1`  | repeat count: show 1 unit      |
| `w`  | unit size: a word (4 bytes)    |
| `d`  | display format: signed decimal |

So `x/1wd heap_ptr` reads 1 word (4 bytes) at the address in `heap_ptr` and shows it as a decimal number. That is why it printed `99`.

---

### [?] Post-Lab Reasoning

**1) Proof that the stack and heap move toward each other:**

- Heap: `heap_ptr` = `0xaaaaaaac1010`, which is a low address.
- Stack: `stack_local_var` = `0xffffffffd4fc`, which is a high address.
- Gap: `0xffffffffd4fc minus(-) 0xaaaaaaac1010` = `0x55555553c4ec`.
  The heap grows upward (addresses increases by `h`) and the stack grows downward (addresses decreases by `s`), so: new gap = `0x55555553c4ec minus(-) h minus(-) s`. The gap gets smaller whenever either one grows, so they move towards each other.

**2) Running the program in two terminals at the same time:**
The addresses may look the same or different. Inside GDB, ASLR is turned off, so the same addresses repeat. When running normally, ASLR randomizes the stack and heap, so they usually differ per run. Either way the two programs do not clash, because each gets its own virtual address space and its own page table. The OS maps the same virtual address in process A and process B to different physical RAM frames. So, `0xaaaaaaac1010` in one terminal is not the same memory as `0xaaaaaaac1010` in the other, which is the isolation between processes.

---

## [~] Project Structure

```
Lab3/
│── mapping.c      │── ./testproc
└── README.md
```
