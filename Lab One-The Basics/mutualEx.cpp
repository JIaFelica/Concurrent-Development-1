#include "Semaphore.h"
#include <iostream>
#include <memory>
#include <thread>
#include <vector>


static const int num_threads = 100;
int sharedVariable = 0;


/*! \fn updateTask
    \brief An Implementation of Mutual Exclusion using Semaphores
*/
void updateTask(std::shared_ptr<Semaphore> firstSem, int numUpdates) {

  for (int i = 0; i < numUpdates; i++) {
    // UPDATE SHARED VARIABLE HERE!
    firstSem->Wait();
    sharedVariable++;
    firstSem->Signal();
  }

}


int main(void) {
  std::vector<std::thread> vt(num_threads);
  std::shared_ptr<Semaphore> aSemaphore(std::make_shared<Semaphore>(1));

  /*! Launch the threads  */
  int i = 0;
  for (std::thread& t : vt) {
    t = std::thread(updateTask, aSemaphore, 1000);
  }
  std::cout << "Launched from the main" << std::endl;

  /*! Join the threads with the main thread */
  for (auto& v : vt) {
    v.join();
  }
  std::cout << sharedVariable << std::endl;
  return 0;
}
