Barrier: Go Simple Barrier
==========================

Module: Concurrent and Distributed Systems
Student: Jia Xinyu (C00304524)
Repository: https://github.com/JIaFelica/Concurrent-Development-1

1. Project Licence
------------------
MIT License. See the LICENCE file in this folder.

2. Authors
----------
- Dr. Joseph Kehoe : original barrier template
- Jia Xinyu (C00304524) : completed the implementation, added the code
  comments, and wrote this README

3. How to Install and Run
-------------------------
Go 1.22 or later. From this Barrier folder:

    go run barrier.go

4. Required Libraries and Platform Issues
-----------------------------------------
Standard library only: fmt, sync, time. No third-party packages.
Runs on Windows, Linux and macOS.

5. TO DO / Known Issues
-----------------------
Completed:
 [x] Simple barrier built from a mutex and condition variable
 [x] All 10 goroutines finish Part A before any continues to Part B
 [x] Code commented and uploaded to the Lab git repository

Remaining limitations:
 - The barrier is one-shot: the arrival count is not reset for a second
   round. The reusable barrier is covered in Lab Four.

6. List of Files
----------------
barrier.go - 10 goroutines. Each runs Part A, increments the arrival count
             under the mutex, and waits on the condition variable. The last
             goroutine broadcasts and everyone continues to Part B.
LICENCE    - MIT licence text.

7. Other Information
---------------------
Observed behaviour: all Part A lines appear before any Part B line.
