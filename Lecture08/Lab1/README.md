# [1] Lab Task

> Memory Alignment, Context Switching, Process State and Table.

## [~] Objective

**1) Memory Alignment and Padding:**

```
int pid               = 4 bytes
char state            = 1 byte
int pc                = 4 bytes
int cpu_registers[4]  = 4 * 4 = 16 bytes
int burst_time        = 4 bytes

Total = 4+1+4+16+4    = 29 bytes
```

But the CPU reads memory in fixed blocks of 4 or 8 bytes, so the compiler does data alignment by adding hidden empty bytes (structure padding). Here `state` takes only 1 byte, so the compiler adds 3 bytes of padding after it. That way `pc` starts on 4-byte boundary and the CPU can fetch it in one go. `cpu_registers` then starts at byte 12, which is already aligned, so it needs no padding.

| Bytes   | Member        |
| ------- | ------------- |
| 0 - 3   | pid           |
| 4       | state         |
| 5 - 7   | padding       |
| 8 - 11  | pc            |
| 12 - 27 | cpu_registers |
| 28 - 31 | burst_time    |

So the real size is `29 + 3 = 32 bytes`. This can be checked with `sizeof(struct PCB)` function.

**2) Context Switching Mechanics:**

- `pc` stores the address of the next instruction the process will execute.
- `cpu_registers` stores the value that were in the CPU registers when the process was stopped.

They are needed so the OS can pause a process and later continue it from the exact same place.

When the OS switches from `PID 101` to `PID 102`:
a. The OS saves the current `pc` and register values of 101 into its PCB entry.
b. 101's `state` changes from `X` to `R`.
c. The OS loads 102's saved `pc (0x5000)` and registers into the CPU.
d. 102's `state` changes from `R` to `X`.
The CPU then continues running `PID 102` from `0x5000`.

**3) Process State Transition:**

When `PID 101` asks for I/O like reading a file, the disk is very slow compared to the CPU. If 101 kept running (`X`), the CPU would just sit idle waiting. So the OS changes 101's `state` from `X` to `W` (waiting) and saves its context.
The scheduler can only pick a process that is Ready (`R`). `PID 103` is `W`, so it cannot run. So the scheduler will choose `PID 102`, and its state becomes `X`.
When the I/O finishes, 101 goes from `W` back to `R`, not directly to `X`.

**4) Process Table Architecture:**

As learned, the size of an array must be defined at creation. This is the problem.
The Linux kernel instead creates a `task_struct` dynamically for each new process and removes it when the process ends. The `task_struct` are connected using a linked list, so adding or removing a process only needs pointer changes.

The output demonstrates a fully populated Process Table.

- `PID 101` is the running state (`X`) with a Program Counter at `0x400`
- `PID 102` is in the ready state (`R`) waiting for the CPU.
- `PID 103` is in the waiting state (`W`) for I/O.

```
~ OS_Kernel_Process_Table ~
PID | State | ProgramCounter | Burst
-------------------------------------
101 |   X   |     0x4000     | 50
102 |   R   |     0x5000     | 30
103 |   W   |     0x6000     | 80
```

---

### [?] Reproducing Steps

```bash
gcc sample.c -o pcb_table
./pcb_table
```

---

## [~] Project Structure

```
Lab1/
│── sample.c      │── ./pcb_table
└── README.md
```
