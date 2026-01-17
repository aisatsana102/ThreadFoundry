#include "job_queue.hpp"
#include "job.hpp"
#include "job_status.hpp"
#include "job_types.hpp"

#include <stdexcept>

namespace ThreadGulag {
  void JobQueue::push(Job&& job) {
    { 
      std::lock_guard<std::mutex> lock(mutex_);
      queue_.push(job); 
    }
    condVar_.notify_one();
  }

  Job JobQueue::pop() {
    std::unique_lock<std::mutex> lock(mutex_);


    condVar_.wait(lock, [&] {
      return !queue_.empty();
    });


    Job job = queue_.front();
    queue_.pop();
    return job;
  }

  bool JobQueue::empty() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return queue_.empty();
  }
  
  void JobQueue::notifyAll() {
    condVar_.notify_all();
  }
}
