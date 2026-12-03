Lab Four: Reusable Barrier
==========================

Module: Concurrent and Distributed Systems
Student: Jia Xinyu (C00304524)
Repository: https://github.com/JIaFelica/Concurrent-Development-1

1. Project Licence
------------------
MIT License for the barrier ADT version. `barrier2.go` is a derivative
of the GPL-licensed course template by Dr. Joseph Kehoe.

2. Authors
----------
- Dr. Joseph Kehoe : original barrier templates
- Jia Xinyu (C00304524) : completed the implementations and this README

3. How to Install and Run
-------------------------
Go 1.22 or later:

    go run barrier2.go
    go run barrierStruct.go

`barrier2.go` runs 10 goroutines; `barrierStruct.go` runs 5. Both wait
for all goroutines to arrive before releasing them.

4. Required Libraries and Platform Issues
-----------------------------------------
Standard library only: fmt, sync, sync/atomic, math/rand/v2, time.
Runs on Windows, Linux and macOS.

5. TO DO / Known Issues
-----------------------
Completed:
 [x] atomic counter barrier with an unbuffered-channel chain signal
 [x] barrier wrapped in a struct with total, count and channel
 [x] wait() method blocking until all goroutines arrive

Remaining limitations:
 - The arrival count is not reset after the group passes, so one barrier
   instance currently serves one round. A fully reusable barrier would
   reset count after release.
 - Random sleep times differ between runs, so the Part A order varies.

6. List of Files and What They Contain
--------------------------------------
barrier2.go      - 10 goroutines. An atomic counter tracks arrivals;
                   the last goroutine starts an unbuffered-channel chain
                   signal that releases the others one by one.
barrierStruct.go - barrier struct (theChan, theLock, total, count) with a
                   createBarrier(N) constructor and a wait() method.
                   WorkWithRendezvous runs Part A, calls wait(), then
                   Part B.
LICENSE          - MIT licence text for the authored barrier code.

7. Any Other Relevant Information
---------------------------------
Unlike the simple barriers in Lab Three, this folder keeps the barrier
state reusable-style: the channel version hands the signal along a chain,
and the struct version keeps the barrier state in an object that can be
passed around. The mutex protects the arrival count; the channel
releases goroutines once the count reaches the total.
