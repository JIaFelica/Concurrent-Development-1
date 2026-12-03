#include "Semaphore.h"
#include <iostream>
#include <memory>
#include <thread>
#include <chrono>

/*! displays a message first*/
void taskOne(std::shared_ptr<Semaphore> theSemaphore, int delay) {
  std::this_thread::sleep_for(std::chrono::seconds(delay));
  std::cout << "I ";
  std::cout << "must ";
  std::cout << "print ";
  std::cout << "first" << std::endl;
  // tell taskTwo to start now
  theSemaphore->Signal();
}

/*! displays a message second*/
void taskTwo(std::shared_ptr<Semaphore> theSemaphore) {
  // wait here until taskOne finishes...
  theSemaphore->Wait();
  std::cout << "This ";
  std::cout << "will ";
  std::cout << "appear ";
  std::cout << "second" << std::endl;
}

int main(void) {
  std::thread threadOne, threadTwo;
  std::shared_ptr<Semaphore> sem(std::make_shared<Semaphore>(0));

  /*! Launch the threads  */
  int taskOneDelay = 5;
  threadOne = std::thread(taskOne, sem, taskOneDelay);
  threadTwo = std::thread(taskTwo, sem);

  std::cout << "Launched from the main" << std::endl;

  /*! Wait for the threads to finish */
  threadOne.join();
  threadTwo.join();
  return 0;
}
