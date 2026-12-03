Lab One: The Basics
===================

Module: Concurrent and Distributed Systems
Student: Jia Xinyu (C00304524)
Repository: https://github.com/JIaFelica/Concurrent-Development-1

1. Project Licence
------------------
MIT License for the completed code. The Semaphore class and the thread
templates are derivatives of the course templates by Dr. Joseph Kehoe.

2. Authors
----------
- Dr. Joseph Kehoe : original thread and semaphore templates
- Jia Xinyu (C00304524) : completed the semaphore synchronisation,
  fixed the thread launch and the platform sleep, and wrote this README

3. How to Install and Run
-------------------------
A C++11 compiler is required. No installation step is needed.

Windows (MinGW):

    g++ -std=c++11 helloThreads.cpp Semaphore.cpp -o helloThreads.exe
    .\helloThreads.exe

    g++ -std=c++11 mutualEx.cpp Semaphore.cpp -o mutualEx.exe
    .\mutualEx.exe

Linux / WSL: add -pthread to both commands:

    g++ -std=c++11 -pthread helloThreads.cpp Semaphore.cpp -o helloThreads
    ./helloThreads

    g++ -std=c++11 -pthread mutualEx.cpp Semaphore.cpp -o mutualEx
    ./mutualEx

4. Required Libraries and Platform Issues
-----------------------------------------
Standard C++11 libraries: iostream, memory, thread, vector, chrono,
mutex, condition_variable. On Linux pthread is required for std::thread.

The template used the POSIX <unistd.h> sleep(). It was replaced with
std::this_thread::sleep_for, so the code builds on Windows, Linux and
macOS.

5. TO DO / Known Issues
-----------------------
Completed:
 [x] Semaphore ordering in helloThreads: taskOne signals after it
     prints, taskTwo waits before it prints
 [x] Thread launch matches the task names
 [x] Mutual exclusion in mutualEx.cpp: a binary semaphore guards every
     shared increment
 [x] POSIX sleep replaced with a cross-platform sleep_for

Remaining limitations:
 - mutualEx.cpp takes and releases the semaphore for every single
   increment. One Wait/Signal around the whole loop would be faster,
   but the result is the same here.
 - helloThreads uses a fixed 5-second delay for demonstration.

6. List of Files and What They Contain
--------------------------------------
helloThreads.cpp - Two threads ordered by a semaphore. taskOne prints
                   first and signals; taskTwo waits then prints second.
mutualEx.cpp     - 100 threads each increment a shared counter 1000
                   times. A binary semaphore guarantees mutual exclusion.
Semaphore.h      - Semaphore class declaration: Wait, timed Wait, Signal.
Semaphore.cpp    - Semaphore implementation on std::mutex and
                   std::condition_variable.
LICENSE          - MIT licence text.
Makefile         - Working build file for both programs (on a system
                   that has make), kept at the project root beside the
                   source files.
Makefiles/Makefile1 - First progressive teacher template (helloThreads only),
                   archived in the Makefiles subfolder.
Makefiles/Makefile2 - Teacher template with an object-file rule.
Makefiles/Makefile3 - Teacher template with an optional debug flag.

7. Any Other Relevant Information
---------------------------------
helloThreads demonstrates thread synchronisation. The semaphore starts
at 0, so taskTwo blocks on Wait until taskOne calls Signal.

mutualEx.cpp demonstrates mutual exclusion. Without the semaphore the
100 threads interleave their increments and the final count falls short
of 100000. With the binary semaphore the counter reaches 100000.

Observed results:

    Launched from the main
    I must print first
    This will appear second

    Launched from the main
    100000
