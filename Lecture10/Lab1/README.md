# [1] Lab Task

> Deadlocks and Mitigation

## [~] Objective & Execution

Create a circular wait deadlock between two threads using two mutexes, observe the stuck threads, and then remove the deadlock by making every thread lock in the same global order.

**Compilation:**

```bash
gcc circular.c -o test1 -pthread
gcc mitigate.c -o test2 -pthread
```

---

### [?] Circular Wait Deadlock

Thread 1 locks `A` then `B`. Thread 2 locks `B` then `A`. `usleep(1000)` between the two locks force a context switch, so each thread holds its first lock before the other asks for it.

**Execution:**

```bash
timeout 8 ./test1

thread 1: locked A, waiting for B...
thread 2: locked B, waiting for A...
```

**Inspection:**

```bash
    PID     TID STAT WCHAN                  COMMAND
  23419   23419 Sl   futex_wait             test1
  23419   23420 Sl   futex_wait             test1
  23419   23421 Sl   futex_wait             test1
```

**Observation:**

- The program printed only the two status lines and then froze. The final `printf()` in `main()` was never reached.
- All three threads were sleeping in `futex_wait`, which is how a blocked mutex lock looks to the kernel. No thread was using the CPU, so the program looked frozen, not busy.
- Over 30 runs the program deadlocked `30 out of 30 times`, so with the delay the hang is reliable.
- The balance were never changed, because the transfers never started.

---

### [?] Lock Ordering Mitigation

Every thread now locks `lock_A` first and then `lock_B`, even when `B` is the source account.

**Execution:**

```bash
time ./test2
thread 1: transferred 100 A -> B
thread 2: transferred 200 B -> A
final -> A: 1100, B: 900

real    0m0.006s
user    0m0.001s
sys     0m0.003s
```

**Observation:**

- The program finished immediately every time with the correct balance: `A = 1000 - 100 + 200 = 110` and `B = 1000 + 100 - 200 = 900`.
- Whichever thread reaches `lock_A` first keeps it. The other thread blocks on `lock_A` while holding nothing, so the winner can take `lock_B`, finish and release both.
- The order of the two messages can change between runs, but the final balances are the same.
- The waiting thread still waits, so some concurrency is lost, but progress is guaranteed.

---

### [?] Discussion Questions

1. Why does removing `usleep(1000)` hide the deadlock without fixing the bug? <br>
   The deadlock needs a specific timing: thread 1 must hold `lock_A` and thread 2 must hold `lock_B` before either asks for its second lock. The `usleep` makes that almost certain, because it puts the thread to sleep right between the two lock calls.
   Without it, the two lock calls each other within microseconds. A thread usually takes both locks in one time slice, finishes, and releases them before the other thread starts. The deadlock only appears if the scheduler switches threads in the tiny gap between the two lock calls.

2. Which Coffman condition is broken in second program? <br>
   Circular wait. With the global order (A before B), a thread holding `lock_B` can never be waiting for `lock_A`, because everyone must take A first. Waits only go in one direction, from lower-ordered locks to higher-ordered ones, so a cycle is impossible. The other three conditions still hold. Breaking just one is enough.

---

### [?] Conclusion

---

## [~] Project Structure

```
Lab1/
│── circular.c      │── ./test1
│── mitigate.c      │── ./test2
└── README.md
```
