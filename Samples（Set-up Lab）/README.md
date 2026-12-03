Lab One: Go Basics
==================

Module: Concurrent and Distributed Systems
Student: Jia Xinyu (C00304524)
Repository: https://github.com/JIaFelica/Concurrent-Development-1

1. Project Licence
------------------
MIT License. The code is provided "as is", without warranty of any kind.

2. Authors
----------
- Dr. Joseph Kehoe : original sample code template
- Jia Xinyu (C00304524) : completed the fixes, added the author header,
  and wrote this README

3. How to Install and Run
-------------------------
Go 1.22 or later. From the folder containing samples.go:

    go run samples.go

The program asks for a number. Enter any positive number to see its
factorial and Fibonacci number; enter 0 to stop the loop.

4. Required Libraries and Platform Issues
-----------------------------------------
Standard library only: fmt. No third-party packages.

The loop `for i := range len(theArray)` uses the Go 1.22 range-over-
integer form, so Go 1.22 or newer is required. Runs on Windows, Linux
and macOS.

5. TO DO / Known Issues
-----------------------
Completed:
 [x] factorial function with an N <= 0 guard
 [x] recursive Fibonacci function
 [x] applyMap higher-order function over a slice
 [x] closure example adding one to a number
 [x] input reading with error handling

Remaining limitations:
 - Fibonacci is computed with plain recursion, so it slows down for
   large inputs. No memoisation is used.
 - The factorial loop already excludes 0 and 1, so the loop body only
   multiplies the middle range.
 - The program prints one result set per entered number; there are no
   timing measurements.

6. List of Files and What They Contain
--------------------------------------
samples.go - The only source file. It contains:
  factorial(N int64) int64   : iterative factorial. Returns 1 for
                               N <= 0.
  fib(N int) int             : recursive Fibonacci. Base case N < 3
                               returns 1.
  applyMap(theFun, theArray) : applies the passed function to every
                               element of the slice in place.
  main()                     : reads numbers until 0, prints the
                               factorial and Fibonacci result, then
                               runs the closure and map examples.

7. Any Other Relevant Information
---------------------------------
This lab covers basic Go syntax before the concurrency topics:
 - Functions with typed parameters and return values.
 - A closure assigned to a variable: addOne returns N + 1.
 - A higher-order function that takes another function as an argument.
 - Slice creation with make and indexed assignment.

Observed output with input 5 first, then 0:

    Enter a number:5
    the factorial is:  120
    the fibonacci is: 5
    Enter a number:0
    10
    [1 2 3 4]
    [2 3 4 5]

The closure example prints 10 (9 + 1). The map example changes
[1 2 3 4] to [2 3 4 5] by adding one to each element.
