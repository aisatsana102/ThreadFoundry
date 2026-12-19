#ifndef THREADFOUNDRY_THREAD_POOL_HPP
#define THREADFOUNDRY_THREAD_POOL_HPP

#include "job_executor.hpp"

#include <vector>
#include <thread>
#include <atomic>

namespace ThreadFoundry {
  class JobQueue;
  class Registry;

  class ThreadPool {
    public:
      explicit ThreadPool(size_t workerCount, JobQueue& queue, Registry& registry);

      ~ThreadPool();

      void start();

      void stop();


      ThreadPool(const ThreadPool&) = delete;
      ThreadPool& operator=(const ThreadPool&) = delete;
    private:
      void workerLoop();

      std::vector<std::thread> workers_;

      JobQueue& queue_;
      Registry& registry_;

      JobExecutor executor_;
      std::atomic<bool> running_{false}; 
  };

}

#endif
