Lab Two: Concurrency Essentials
==============================

Module: Concurrent and Distributed Systems
Student: Jia Xinyu (C00304524)
Repository: https://github.com/JIaFelica/Concurrent-Development-1

1. Project Licence

------------------

MIT License. The code is provided "as is", without warranty of any kind.

2. Authors

----------

- Dr. Joseph Kehoe : original course templates
- Jia Xinyu (C00304524) : completed the examples and this README
3. How to Install and Run

-------------------------

Go 1.26 or later. Each file is a standalone program, run one at a time:

    go run mutex.go
    go run atomic.go
    go run signalling.go
    go run semaphore.go
    go run sem-ex.go

go.mod and go.sum hold the one third-party dependency used by
sem-ex.go: golang.org/x/sync/semaphore.

4. Required Libraries and Platform Issues

-----------------------------------------

Standard library: fmt, sync, sync/atomic, context, time.
One external module: golang.org/x/sync.

The examples run on Windows, Linux and macOS. `range len(...)` and
`range <integer>` need Go 1.26 or newer.

5. TO DO / Known Issues

-----------------------

Completed:
 [x] mutex-protected shared counter
 [x] atomic counter
 [x] channel-based signalling between two goroutines
 [x] channel semaphore limiting concurrent goroutines
 [x] weighted semaphore from golang.org/x/sync

Remaining limitations:

- Each file defines its own main(); they cannot be compiled together.
- semaphore.go closes the channel after wg.Wait(); the example is short
  lived so this is acceptable.
- Counters are printed at the end; no intermediate statistics.
6. List of Files and What They Contain

--------------------------------------

mutex.go        - 10 goroutines increment a shared int64 under a mutex.
atomic.go       - same counter using atomic.Int64 instead of a lock.
signalling.go   - two goroutines synchronise through a bool channel.
semaphore.go    - buffered channel used as a semaphore, max 4 goroutines
                  run at the same time.
sem-ex.go       - weighted semaphore from x/sync, one goroutine per
                  Collatz step count.
go.mod / go.sum - module definition and pinned dependency.
LICENSE         - MIT licence text.

7. Any Other Relevant Information

---------------------------------

These examples show the basic synchronisation building blocks used in
later labs:

- A mutex gives mutual exclusion: only one goroutine touches the shared
  counter at a time.
- atomic operations avoid the lock entirely for a single counter.
- Channels can act as signals or as a counting semaphore.

Expected results: mutex.go and atomic.go both print 10000; semaphore.go
never runs more than 4 tasks at once; sem-ex.go prints a 64-element
array of Collatz step counts.
