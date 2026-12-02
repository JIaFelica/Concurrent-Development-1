#include "Semaphore.h"
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

int count = 0;
std::mutex printMutex;

void safePrint(const std::string& text) {
  std::lock_guard<std::mutex> lock(printMutex);
  std::cout << text << std::endl;
}

void task(std::shared_ptr<Semaphore> mutexSem,
          std::shared_ptr<Semaphore> barrierSem,
          int threadCount) {
  safePrint("first");

  mutexSem->Wait();
  count++;
  mutexSem->Signal();

  if (count == threadCount) {
    for (int i = 0; i < threadCount; i++) {
      barrierSem->Signal();
    }
  }
  barrierSem->Wait();

  safePrint("second");
}

int main(void) {
  std::shared_ptr<Semaphore> mutexSem;
  std::shared_ptr<Semaphore> barrierSem;
  int threadCount = 5;

  mutexSem = std::make_shared<Semaphore>(1);
  barrierSem = std::make_shared<Semaphore>(0);

  std::vector<std::thread> threadArray(threadCount);

  for (int i = 0; i < threadArray.size(); i++) {
    threadArray[i] = std::thread(task, mutexSem, barrierSem, threadCount);
  }
  for (int i = 0; i < threadArray.size(); i++) {
    threadArray[i].join();
  }

  return 0;
}
