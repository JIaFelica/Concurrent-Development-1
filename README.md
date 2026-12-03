# Concurrent-Development-1

Coursework repository for the Concurrent and Distributed Systems module.

Repository: https://github.com/JIaFelica/Concurrent-Development-1

## Contents

| Folder     | Topic                                                                                   | Language   |
| ---------- | --------------------------------------------------------------------------------------- | ---------- |
| `Samples（Set-up Lab）`       | Go basics: factorial, recursive Fibonacci, higher-order function, closure, slice      | Go         |
| `Lab One-The Basics`          | Thread ordering and mutual exclusion with semaphores                                    | C++        |
| `Lab Two-Essential Lab`       | Concurrency essentials: mutex, atomic counter, channel signalling, channel semaphore, weighted semaphore | Go |
| `Lab Three-Simple Barrier`    | Simple barrier and rendezvous: mutex+condition barrier, Go rendezvous, sequential vs parallel Fibonacci, C++ semaphore barrier | Go and C++ |
| `Lab Four-Reusable Barrier`   | Reusable barrier: atomic counter with unbuffered-channel chain, barrier abstract data type | Go |
| `Lab Five-DiningPhilosophers` | Dining Philosophers problem, solved with a hand-written semaphore and with channels    | C++ and Go |
| `Lab Six- Producer-Consumer`   | Bounded buffer (`SafeBuffer`) and event (`Event`), used by producers and consumers      | C++        |

## Samples (Set-up Lab) in detail

`samples.go` is the introductory Go example before the concurrency topics:

- `factorial(N)`: iterative factorial with a non-positive guard.
- `fib(N)`: recursive Fibonacci.
- `applyMap`: higher-order function that applies a function to every slice element in place.
- A closure (`addOne`) and a slice example round the file off.

Run: `go run samples.go`. Enter a number to see its factorial and Fibonacci number; enter 0 to stop the loop.

## Lab One-The Basics in detail

Two C++ thread examples built on the hand-written `Semaphore` class:

- `helloThreads.cpp`: two threads ordered by a semaphore that starts at 0. `taskOne` prints first and signals; `taskTwo` waits, then prints second.
- `mutualEx.cpp`: 100 threads each increment a shared counter 1000 times. A binary semaphore (initial count 1) guards every increment, so the final count is `100000`.

Build (Windows MinGW):

    g++ -std=c++11 helloThreads.cpp Semaphore.cpp -o helloThreads.exe
    g++ -std=c++11 mutualEx.cpp Semaphore.cpp -o mutualEx.exe

On Linux/WSL add `-pthread`. The teacher's progressive Makefile templates are archived under `Makefiles/`; the working `Makefile` sits at the folder root.

## Lab Two in detail

Five standalone examples of basic synchronisation building blocks:

- `mutex.go`: 10 goroutines increment a shared counter under a mutex; the final count is 10000.
- `atomic.go`: the same counter built on `atomic.Int64` instead of a lock; the final count is 10000.
- `signalling.go`: two goroutines synchronise through a bool channel.
- `semaphore.go`: a buffered channel limits 4 tasks running at the same time.
- `sem-ex.go`: a weighted semaphore from `golang.org/x/sync` over Collatz step counts.

Run each file individually with `go run <file>.go`. `go.mod` and `go.sum` pin the one external module (`golang.org/x/sync`) used by `sem-ex.go`.

## Lab Three in detail

Simple barrier and rendezvous examples, in both Go and C++:

- `barrier.go`: 10 goroutines, mutex + condition variable barrier.
- `rendezvous.go`: 5 goroutines rendezvous through a condition variable.
- `fibParallel.go`: sequential Fibonacci compared with a parallel recursive version; both results match for every N.
- `rendezvous.cpp` with `Semaphore.cpp` / `Semaphore.h`: C++ rendezvous barrier built on two semaphores.

Go: `go run barrier.go` (and the other Go files).
C++: `g++ rendezvous.cpp Semaphore.cpp -o rendezvous -std=c++11 -pthread`.

## Lab Four in detail

Two barrier implementations organised as reusable-style code:

- `barrier2.go`: atomic arrival counter and an unbuffered-channel chain release.
- `barrierStruct.go`: barrier abstract data type (`createBarrier`, `wait()`) wrapped in a struct with a mutex, channel and arrival count.

Run: `go run barrier2.go` and `go run barrierStruct.go`.

## Lab Five in detail

`Lab Five` contains two implementations of the same problem:

- **C++** (`main.cpp` + `Semaphore.h` + `Semaphore.cpp`) uses a hand-written
  `Semaphore` class built on `std::mutex` and `std::condition_variable`.
  Each fork is a binary semaphore.
- **Go** (`dinPhil.go`) uses one buffered channel of capacity 1 per fork,
  which behaves as a binary semaphore.

Both versions prevent the classic deadlock with the odd-even strategy: odd
philosophers pick up the left fork first, even philosophers pick up the right
fork first, which removes the circular-wait condition.

## Lab Six in detail

`Lab Six` implements two synchronisation classes from empty templates:

- `Event` (`Event.h`) - a manually-reset event: `Wait()` blocks while the
  flag is clear, `Signal()` sets it and wakes every waiting thread, and
  `Reset()` clears it again. It is used in `main.cpp` as a start gate that
  releases all worker threads at the same moment.
- `SafeBuffer` (`SafeBuffer.h`) - a bounded buffer of `int` protected by
  three semaphores: one for free slots, one for stored items and one binary
  semaphore for mutual exclusion. `Add()` blocks when the buffer is full and
  `Remove()` blocks when it is empty.

`main.cpp` starts three producers and two consumers on one `SafeBuffer`. The
producers are deliberately faster than the consumers, so the buffer fills
up and the producers are forced to wait; at the end the consumers drain it
back to empty. Every item carries its producer id, so the program compares
the sum of everything produced with the sum of everything consumed and
prints `PASS` or `FAIL`.

## Licence

The repository's own material is released under the MIT License (see
`LICENSE`). Each lab folder also carries the licence of its own source code;
the Lab Five and Lab Six implementations are derivatives of GPL-licensed
templates and therefore remain under the GNU General Public License v3.0.
