# [1] Lab Task

> Analysis of POSIX Threads

## [~] Objective & Execution

**1) Basic Thread Creation without Synchronization:**

```bash
gcc scenario1.c -o one -pthread
```

```bash
./one

main tread is running
```

- Only the main thread printed. `thread 1 is running` did not appear.
- `pthread_create()` does not wait. It returns immediately, so `main()` carried on and reached `return 0;` right right.
- When `main()` returns, the whole process ends and every thread inside it is killed, even if it has not run yet.
- I ran it several times. The thread line sometimes appear if the thread get CPU time before the process exits, so the result is not guaranteed.

**2) Synchronized Lifecycle Using Thread Join:**

```bash
gcc scenratio2.c -o two -pthread
```

```bash
./two

main thread is running
thread one is running
```

- Now both lined are printed every time.
- `pthread_join(thread1, NULL)` make the main thread wait until `thread1` finishes, so the process cannot end early.
- Join also cleans up the finished threads resources. If I never join (and the thread is not detached), the threads resources stay allocated until the process exits (a leak).
- `main thread is running` is printed first because main continues right after `pthreads_create()`, while the new thread takes a moment to start.

**3) Concurrent Execution Interleaving:**

```bash
gcc scenario3.c -o three -pthread
```

```bash
time ./three

main thread is running (iteration 1)
thread one is running (iteration 1)
main thread is running (iteration 2)
thread one is running (iteration 2)
main thread is running (iteration 3)
thread one is running (iteration 3)
main thread is running (iteration 4)
thread one is running (iteration 4)
main thread is running (iteration 5)
thread one is running (iteration 5)

real    0m5.004s
user    0m0.002s
sys     0m0.002s
```

- The output of the two threads is mixed (interleaved), so both loops run at the same time.
- Each loop sleeps for 1 second per iteration, 5 iterations. If they ran one after the other it would take about 10 seconds, but total time is about 5 seconds. This proves they ran concurrently.
- While a thread is in `sleep()` it is blocked, so the OS lets the other thread run.
- Within the same second, which line prints first can change from run to run, because the scheduler decides.

**4) Passing Pointer Arguments to a Thread:**

```bash
gcc scenario4.c -o four -pthread
```

```bash
./four

value is 10
```

- A thread function can only take a `void *`, so `&value` was passed and `(int *)arg` to cast it back inside the thread.
- The thread read the correct value (10) because threads share the same process memory. The address from mains stack is valid inside the thread.
- This is only safe because `main()` waits with `pthread_join()`. If `main()` returned first, `value` would be gone and the thread would read invalid memory.

**5) Sequential Computational Invocations:**

```bash
gcc scenario5.c -o five -pthread
```

```bash
time ./five

value is 100000010
value is 100000100
sequential: value=100000010, value1=100000100

real    0m0.123s
user    0m0.121s
sys     0m0.001s
```

- The function ran twice, one call after the other, one a single thread.
- Each call adds 1 to its variable 100,000,000 times: `10 + 10^8 = 100000010` and `100 + 10^8 = 100000100`.
- `real` time is about the same as `user` time because one core did all the work.

**6) Parallelized Processing with Threads:**

```bash
gcc scenratio6.c -o six -pthread
```

```bash
time ./six

value is 100000100
value is 100000010
parallel: value=100000100, value1=100000010

real    0m0.219s
user    0m0.430s
sys     0m0.001s
```

- The final values are exactly the same as in `scenario5.c`, so the answer is correct.
- There is no race condition here because each thread works on its own variable (`value` and `value1`). If both threads incremented the same variable, the result would be wrong without a mutex.
- The other of the two `value is ...` lines can change between runs.
- `real` time dropped to about half of the sequential time because the two threads ran on two cores at the same time.

---

### [?] Performance Comparison

Fill in your own numbers from `time ./five` and `time ./six`:

| Metric          | Sequential | Parallel |
| --------------- | ---------- | -------- |
| User time       | 0m0.121s   | 0m0.430s |
| System time     | 0m0.001s   | 0m0.001s |
| CPU utilization | ~ 99.2%    | ~ 196.8% |
| Wall-clock time | 0m0.123s   | 0m0.219s |
| Speedup         | 1.0x       | 0.56x    |

**1) Calculation formula:**

- `CPU % = (user + sys) / real * 100`
- `Speedup = sequential real time / parallel real time`

**2) Observation:**

- The parallel version was slower (speedup `0.56x`), unlike the expected `~2x`.
- CPU utilization was `~197%`, so both cores were busy, but user time rose from `0.121s` to `0.430s` for the same amount of work.
- The likely reason is false sharing: `value` and `value1` are stored next to each other in memory, so the two cores keep fighting over the same cache line.
- The runtime is also very short (`~0.12s`), so thread creation overhead was a bigger effect.

---

### [?] Conclusion

This lab demonstrated thread creation with `pthread_create()` and showed that, without `pthread_join()`, the process can exit before the thread runs. Concurrent execution was observed through interleaved output, and an argument was passed safely to a thread by pointer. In the performance comparison, the parallel run used both cores (`196.8%`) but was slower than the sequential run, with a speedup of `0.56x` instead of the expected `2x`. User time also rose from `0.121s` to `0.430s` for the same amount of work. The likely cause is false sharing, where the two variables sit close together in memory and the cores compete for the same cache line, along with thread overhead on a very short run. Parallel execution therefore does not always give a speedup, and the result depends on the workload size and memory layout. Threads that share the same variable would need synchronization such as a mutex.

---

## [~] Project Structure

```
Lab1/
│── scenario1.c      │── ./one
│── scenario2.c      │── ./two
│── scenario3.c      │── ./three
│── scenario4.c      │── ./four
│── scenario5.c      │── ./five
│── scenario6.c      │── ./six
└── README.md
```
