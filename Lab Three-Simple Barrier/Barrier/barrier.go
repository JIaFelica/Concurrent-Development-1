/*
Author: Xinyu Jia (C00304524)
License: MIT
*/

package main

import (
	"fmt"
	"sync"
	"time"
)

// totalRoutines is the number of goroutines that must arrive at the barrier
// before any of them may continue to Part B.
const totalRoutines = 10

// count tracks how many goroutines have reached the barrier.
var count int

// mu protects count; cond wakes all waiting goroutines once the barrier opens.
var mu sync.Mutex
var cond = sync.NewCond(&mu)

// doStuff runs Part A, waits at the barrier, then runs Part B.
func doStuff(goNum int, wg *sync.WaitGroup) bool {
	// Part A: work every goroutine completes before the barrier.
	time.Sleep(1 * time.Second)
	fmt.Printf("Part A %d\n", goNum)

	// Arrive at the barrier: lock the shared arrival count.
	mu.Lock()
	count++
	if count == totalRoutines {
		// Last goroutine to arrive opens the barrier for everyone.
		cond.Broadcast()
	} else {
		// Not everyone has arrived yet; wait until the broadcast wakes us.
		cond.Wait()
	}
	mu.Unlock()

	// Part B: runs only after every goroutine has arrived.
	fmt.Printf("Part B %d\n", goNum)
	wg.Done()
	return true
}

func main() {
	var wg sync.WaitGroup
	wg.Add(totalRoutines)
	for i := 0; i < totalRoutines; i++ {
		go doStuff(i, &wg)
	}
	wg.Wait()
}
