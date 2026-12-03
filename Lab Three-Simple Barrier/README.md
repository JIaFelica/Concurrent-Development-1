Lab Three: Simple Barrier
=========================

Module: Concurrent and Distributed Systems
Student: Jia Xinyu (C00304524)
Repository: https://github.com/JIaFelica/Concurrent-Development-1

1. Project Licence
------------------
MIT License for the Go code. The C++ Semaphore class and rendezvous
template are derivatives of the course templates by Dr. Joseph Kehoe.

2. Authors
----------
- Dr. Joseph Kehoe : original barrier and semaphore templates
- Jia Xinyu (C00304524) : completed the implementations and this README

3. How to Install and Run
-------------------------
Go 1.22 or later. Each Go file is a standalone program:

    go run Barrier/barrier.go
    go run Rendezvous/rendezvous.go
    go run fibParallel.go

C++ version (g++ with pthread), from the Rendezvous folder:

    cd Rendezvous
    g++ rendezvous.cpp Semaphore.cpp -o rendezvous -std=c++11 -pthread
    ./rendezvous

4. Required Libraries and Platform Issues
-----------------------------------------
Go: fmt, sync, math/rand/v2, time (standard library only).
C++: C++11, pthread. The code uses std::thread, std::mutex and
std::condition_variable, no POSIX-only headers, so it builds on Windows,
Linux and macOS with a C++11 compiler.

5. TO DO / Known Issues
-----------------------
Completed:
 [x] Go barrier with a mutex and condition variable
 [x] Go rendezvous with a condition variable
 [x] Sequential vs parallel Fibonacci comparison
 [x] C++ rendezvous barrier with two semaphores
 [x] Print mutex to keep console output lines separate

Remaining limitations:
 - The barriers are one-shot: the arrival count is not reset for a second
   round. The reusable barrier is in Lab Four.
 - parFib spawns a goroutine for every recursive call, so large N forks
   a very large number of goroutines.
 - Random sleep times differ between runs, so the Part A order varies.

6. List of Files and What They Contain
--------------------------------------
Barrier/barrier.go    - 10 goroutines. Each runs Part A, increments the
                        count under the mutex, and waits on the condition
                        variable. The last goroutine broadcasts and
                        everyone continues to Part B.
Barrier/README.md     - Run instructions and details for the Barrier task.
Barrier/LICENCE       - MIT licence for the Barrier code.
Rendezvous/rendezvous.go  - 5 goroutines finish Part A, wait at the
                            condition variable, then run Part B.
Rendezvous/rendezvous.cpp - C++ rendezvous barrier. One mutex semaphore
                            protects the arrival count; one barrier semaphore
                            releases all threads once the count reaches
                            threadCount.
Rendezvous/Semaphore.cpp  - Semaphore::Wait() (P operation) and Signal()
                            (V operation) built on std::mutex and
                            std::condition_variable.
Rendezvous/Semaphore.h    - Semaphore class declaration, including the
                            templated timed Wait member function.
Rendezvous/Makefile1      - Build script for the C++ version.
Rendezvous/README.md      - Run instructions and details for the Rendezvous task.
Rendezvous/LICENCE        - MIT licence for the Rendezvous code.
fibParallel.go        - Compares sequential fib(N) with a parallel parFib(N)
                        that spawns two goroutines for N-1 and N-2. Prints
                        both results for N = 0, 5, ..., 45.
.gitignore            - Excludes the compiled binary and object files.

7. Any Other Relevant Information
---------------------------------
A barrier or rendezvous makes a group wait until every one has arrived
before any continues. The Go versions use a condition variable; the C++
version uses two semaphores.

Observed behaviour:
 - barrier.go: all Part A lines appear before any Part B line.
 - rendezvous.go: all Part A lines before any Part B line, then
   "All threads finished".
 - fibParallel.go: sequential and parallel results match for every N.
 - rendezvous.cpp: five "first" lines, then five "second" lines.
