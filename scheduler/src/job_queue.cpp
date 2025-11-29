#include "job_queue.hpp"
#include "job.hpp"
#include "job_status.hpp"
#include "job_type.hpp"

namespace ThreadGulag {
  void JobQueue::push(Job&& job) {
    std::lock_guard<std::mutex> lock(mutex_);
    queue_.push(job);
  }

  Job JobQueue::pop() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!queue_.empty()) {
      return queue_.pop();
    }
  }

  bool JobQueue::empty() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return queue_.empty();
  }
}
