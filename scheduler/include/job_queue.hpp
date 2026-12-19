#ifndef THREADGULAG_JOB_QUEUE_HPP
#define THREADGULAG_JOB_QUEUE_HPP

#include "job.hpp"
#include <optional>
#include <queue>
#include <mutex>
#include <condition_variable>

namespace ThreadGulag {

  class JobQueue {
    public:
      JobQueue() = default;

      JobQueue(const JobQueue&) = delete;
      JobQueue& operator=(const JobQueue&) = delete;

      void push(Job&& job);

      std::optional<Job> pop();

      bool empty() const;

      void close();
    private:
      std::queue<Job> queue_;
      bool closed_ = false;

      mutable std::mutex mutex_;
      std::condition_variable condVar_;
  };
}


#endif
