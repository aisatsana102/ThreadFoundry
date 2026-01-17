#ifndef THREADGULAG_JOB_QUEUE_HPP
#define THREADGULAG_JOB_QUEUE_HPP

#include <queue>
#include <mutex>
#include <condition_variable>

namespace ThreadGulag {
  class Job;

  class JobQueue {
    public:
      JobQueue() = default;

      JobQueue(const JobQueue&) = delete;
      JobQueue& operator=(const JobQueue&) = delete;

      void push(Job&& job);

      Job pop();

      bool empty() const;

      void notifyAll();
    private:
      std::queue<Job> queue_;

      mutable std::mutex mutex_;
      std::condition_variable condVar_;
  };
}


#endif
