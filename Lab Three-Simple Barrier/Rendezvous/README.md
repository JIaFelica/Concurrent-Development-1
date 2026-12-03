Rendezvous: Go and C++ Thread Rendezvous
=========================================

Module: Concurrent and Distributed Systems
Student: Jia Xinyu (C00304524)
Repository: https://github.com/JIaFelica/Concurrent-Development-1

1. Project Licence
------------------
MIT License for the completed Go code. The C++ Semaphore class and
rendezvous template are derivatives of the course templates by
Dr. Joseph Kehoe. See the LICENCE file in this folder.

2. Authors
----------
- Dr. Joseph Kehoe : original semaphore and rendezvous templates
- Jia Xinyu (C00304524) : completed the implementations and this README

3. How to Install and Run
-------------------------
Go 1.22 or later. From this Rendezvous folder:

    go run rendezvous.go

C++ version (g++ with pthread), from this folder:

    make rendezvous
    ./rendezvous

Or compile directly:

    g++ -std=c++11 -pthread rendezvous.cpp Semaphore.cpp -o rendezvous
    ./rendezvous

4. Required Libraries and Platform Issues
-----------------------------------------
Go: fmt, math/rand/v2, sync, time (standard library only).
C++: C++11, pthread; std::thread, std::mutex, std::condition_variable.
Runs on Windows, Linux and macOS.

5. TO DO / Known Issues
-----------------------
Completed:
 [x] Go rendezvous with a condition variable, 5 goroutines
 [x] C++ rendezvous barrier with two semaphores
 [x] Print mutex to keep console lines separate

Remaining limitations:
 - Both rendezvous points are one-shot; the reusable barrier is Lab Four.
 - Random sleep times differ between runs, so the Part A order varies.

6. List of Files
---------------
rendezvous.go     - 5 goroutines finish Part A, wait on the condition
                    variable, then run Part B, and finally print
                    "All threads finished".
rendezvous.cpp    - C++ rendezvous. A mutex semaphore protects the arrival
                    count; a barrier semaphore releases all five threads
                    once the count reaches threadCount.
Semaphore.cpp     - Semaphore::Wait() (P) and Signal() (V) built on
                    std::mutex and std::condition_variable.
Semaphore.h       - Semaphore class declaration, including the templated
                    timed Wait member function.
Makefile1         - Build script for the C++ rendezvous.
LICENCE           - MIT licence text.

7. Other Information
--------------------
A rendezvous makes a group wait until every thread has finished Part A
before any continues to Part B.

Observed behaviour:
 - rendezvous.go: five Part A lines before any Part B line, then
   "All threads finished".
 - rendezvous.cpp: five "first" lines, then five "second" lines.
