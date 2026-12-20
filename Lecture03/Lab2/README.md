# [2] Lab Task
> Auditing via Hardware Disassembly

## [~] Objective

Evaluate the structural composition and isolation boundaries separating the Text segment (`.rodata`, `.text`) from the Initial Data segment (`.data`) on system architectures and disassembling compiled application subroutines into machine opcodes to track hardware instruction pointers.

---

### [?] Laboratory Procedures

**Building Executable:**
```bash
gcc -g demo.c -o testdemo
gdb ./testdemo
```

**Setting Breakpoints and Runtime:**
```bash
(gdb) break 17
Breakpoint 1 at 0x8a0: file demo.c, line 18.
(gdb) run
Starting program: OS-Program/LectureThree/Lab2/testdemo
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/usr/lib/libthread_db.so.1".
~ addresses: ~
data (global initialized): 0xaaaaaaac0038
text string (rodata): 0xaaaaaaaa08d8
text code (function): 0xaaaaaaaa0824
~ executing text segment block ~
Breakpoint 1, main () at demo.c:18
18	  printf("~ ready for segment inspection ~\n");
(gdb) 
```

**Mapping Static Text and Data Sections:**
```bash
(gdb) info files
Symbols from "OS-Program/LectureThree/Lab2/testdemo".
Native process:
	Using the running image of child process 33460.
	While running this, GDB does not access memory from...
Local exec file:
	'OS-Program/LectureThree/Lab2/testdemo', file type elf64-littleaarch64.
	Entry point: 0xaaaaaaaa0700
	0x0000aaaaaaaa02a8 - 0x0000aaaaaaaa02cc is .note.gnu.build-id
	0x0000aaaaaaaa02cc - 0x0000aaaaaaaa02e7 is .interp
	0x0000aaaaaaaa02e8 - 0x0000aaaaaaaa0304 is .gnu.hash
	0x0000aaaaaaaa0308 - 0x0000aaaaaaaa0410 is .dynsym
	0x0000aaaaaaaa0410 - 0x0000aaaaaaaa04a9 is .dynstr
	0x0000aaaaaaaa04aa - 0x0000aaaaaaaa04c0 is .gnu.version
	0x0000aaaaaaaa04c0 - 0x0000aaaaaaaa04f0 is .gnu.version_r
	0x0000aaaaaaaa04f0 - 0x0000aaaaaaaa05c8 is .rela.dyn
	0x0000aaaaaaaa05c8 - 0x0000aaaaaaaa0640 is .rela.plt
	0x0000aaaaaaaa0640 - 0x0000aaaaaaaa065c is .init
	0x0000aaaaaaaa0660 - 0x0000aaaaaaaa06d0 is .plt
	0x0000aaaaaaaa0700 - 0x0000aaaaaaaa08b8 is .text
	0x0000aaaaaaaa08b8 - 0x0000aaaaaaaa08d0 is .fini
	0x0000aaaaaaaa08d0 - 0x0000aaaaaaaa09a1 is .rodata
	0x0000aaaaaaaa09a4 - 0x0000aaaaaaaa09e8 is .eh_frame_hdr
	0x0000aaaaaaaa09e8 - 0x0000aaaaaaaa0ab4 is .eh_frame
	0x0000aaaaaaaa0ab8 - 0x0000aaaaaaaa0aee is .sframe
	0x0000aaaaaaaa0af0 - 0x0000aaaaaaaa0b10 is .note.ABI-tag
	0x0000aaaaaaabfdc8 - 0x0000aaaaaaabfdd0 is .init_array
	0x0000aaaaaaabfdd0 - 0x0000aaaaaaabfdd8 is .fini_array
	0x0000aaaaaaabfdd8 - 0x0000aaaaaaabffb8 is .dynamic
	0x0000aaaaaaabffb8 - 0x0000aaaaaaabffe8 is .got
	0x0000aaaaaaabffe8 - 0x0000aaaaaaac0028 is .got.plt
	0x0000aaaaaaac0028 - 0x0000aaaaaaac0048 is .data
	0x0000aaaaaaac0048 - 0x0000aaaaaaac0050 is .bss
	0x0000fffff7fbe200 - 0x0000fffff7fbe224 is .note.gnu.build-id in /lib/ld-linux-aarch64.so.1
	0x0000fffff7fbe228 - 0x0000fffff7fbe400 is .gnu.hash in /lib/ld-linux-aarch64.so.1
	0x0000fffff7fbe400 - 0x0000fffff7fbe7c0 is .dynsym in /lib/ld-linux-aarch64.so.1
	0x0000fffff7fbe7c0 - 0x0000fffff7fbea6a is .dynstr in /lib/ld-linux-aarch64.so.1
```

**Auditing Initialized Data Memory:**
```bash
(gdb) print &data_global_var
$1 = (int *) 0xaaaaaaac0038 <data_global_var>
(gdb) x/wx &data_global_var
0xaaaaaaac0038 <data_global_var>:	0x12345678
(gdb) print text_string_literal
$2 = 0xaaaaaaaa08d8 " Text_Segment"
(gdb) x/s text_string_literal
0xaaaaaaaa08d8:	" Text_Segment"
(gdb) print &text_string_literal
$3 = (const char **) 0xaaaaaaac0040 <text_string_literal>
```

> Note: perform workspace demobilization (`continue` & `quit`), after reviewing the output of the examine command.

---

### [?] Verification Questions

**1) Task B:**
a. Architectures: ARM 64-bit (AArch64). The `info files` output says `elf-64-littleaarch64` and loads `/lib/ld-linux-aarch64.so.1`.
b. Address of the initialized global variable: `data_global_var` is at `0xaaaaaaac0038`.
c. Data vs Text code: `0xaaaaaaac0038` and `check_execution: 0xaaaaaaaa0824`
d. Why a different line?: The breakpoint was set at line 17, but GDB reported line 18. Line 17 is only the comment, which has no machine code. 
GDB cannot stop on it, so it moves the breakpoint to the next line that has real code, which is the `printf()` on line 18.

**2) Task C:**
a. `elf64-littleaarch64`: Here, `elf64` means a 64-bit ELF file, so addresses and pointers are 64-bit (8 bytes). `little` means little-endian byte order (the least significant byte is stored at the lowest address). `aarch64` means the ARM 64-bit CPU.
b. .text range: `0x0000aaaaaaaa0700 - 0x0000aaaaaaaa08b8`. `check_execution` is at `0xaaaaaaaa0824`, and `0x700 <= 0x824 < 0x8b8`, so yes, it fits.
c. .rodata range: `0x0000aaaaaaaa08d0 - 0x0000aaaaaaaa09a1`. The string pointer is `0xaaaaaaaa08d8` and `0x8d0 <= 0x8d8 < 0x9a1`, so yes, it fall inside `.rodata`.
d. .data range: `0x0000aaaaaaac0028 - 0x0000aaaaaaac0048`. `data_global_var` is at `0xaaaaaaac0038`, so yes, it fits.
e. .data vs .bss: `.data` is `0xaaaaaaac0028 - 0xaaaaaaac0048` and `.bss` is `0xaaaaaaac0048 - 0xaaaaaaac0050`. `.data` is lower and `.bss` starts right where `.data` ends.

**3) Tack D:**
a. `x/wx &data_global_var` printed `0x12345678`. The `x` command reads 1 word (4 bytes) and shows it as a hex number.
b. `print text_string_literal` shows `0xaaaaaaaa08d8`, which is inside `.rodata`, This is where the string text is stored.
c. `print &text_string_litearl` shows `0xaaaaaaac0040`, which is inside `.data`. This means the pointer variable itself is in `.data` (read-write), but the string it points to is in `.rodata` (read-only).

---

### [?] Post-Lab Reasoning

**1) Little-Endian or Big-Endian?**
My system is little endian. `info files` says the file type is `elf64-little`aarch64. In memory the least significant byte `0x78` is stored at the lowest address, so the bytes appear as `78 56 34 12`. This is the reverse of how `0x12345678` was written in the code.

**2) Why separate .text and .rodata if both are read-only?**
Both cannot be written to, but they are used differently:
a. Permissions: `.text` is mapped `r-w` and `.rodata` is mapped `r--`. The OS can only set permissions per page (4 KB), so code and constants need separate pages. This way, constant data can never be executed, which helps stop code injection.
b. I-Cache vs D-Cache: the CPU fetches instructions through the instruction cache (I-Cache) and reads constants through the data cache (D-Cache). Keeping code together and data together gives better locality and avoids mixing them in the same cache lines.
c. Paging access profile: code pages are fetched and executed, while rodata pages are only read. Code pages can also be shared between processes running the same program.

---

## [~] Project Structure

```
Lab2/
│── demo.c      │── ./testdemo
└── README.md
```
