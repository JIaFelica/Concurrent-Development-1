/*
Author: Xinyu Jia (C00304524)
License: MIT
*/

package main

import (
	"fmt"
	"sync"
)

func fib(N int) int {
	if N < 2 {
		return 1
	}
	return fib(N-1) + fib(N-2)
}

func parFib(N int) int {
	if N < 2 {
		return 1
	}

	var wg sync.WaitGroup
	var A, B int
	wg.Add(2)

	go func(n int, ans *int) {
		defer wg.Done()
		*ans = parFib(n - 1)
	}(N, &A)

	go func(n int, ans *int) {
		defer wg.Done()
		*ans = parFib(n - 2)
	}(N, &B)

	wg.Wait()
	return A + B
}

func main() {
	for i := 0; i < 10; i++ {
		n := i * 5
		seq := fib(n)
		par := parFib(n)
		fmt.Println(seq, "---", par)
	}
}
