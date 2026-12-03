CC=g++
CFLAGS=-std=c++11 -pthread

helloThreads: helloThreads.cpp Semaphore.cpp Semaphore.h
	$(CC) $(CFLAGS) helloThreads.cpp Semaphore.cpp -o helloThreads

mutualEx: mutualEx.cpp Semaphore.cpp Semaphore.h
	$(CC) $(CFLAGS) mutualEx.cpp Semaphore.cpp -o mutualEx

clean:
	rm -f helloThreads mutualEx helloThreads.exe mutualEx.exe *.o
