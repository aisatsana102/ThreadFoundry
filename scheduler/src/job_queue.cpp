#include "job_queue.hpp"
#include "job.hpp"
#include "job_status.hpp"
#include "job_types.hpp"

#include <stdexcept>

namespace ThreadFoundry {
  void JobQueue::push(Job&& job) {
    { 
      std::lock_guard<std::mutex> lock(mutex_);
      queue_.push(std::move(job));
    }
    condVar_.notify_one();
  }

  std::optional<Job> JobQueue::pop() {
    std::unique_lock<std::mutex> lock(mutex_);


    condVar_.wait(lock, [&] {
      return closed_ || !queue_.empty();
    });


    if (closed_) return std::nullopt;
    Job job = std::move(queue_.front());
    queue_.pop();
    return job;
  }

  bool JobQueue::empty() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return queue_.empty();
  }
  
  void JobQueue::close() {
    {
      std::lock_guard<std::mutex> lock(mutex_);
      closed_ = true;
    }
    condVar_.notify_all();
  }
}
