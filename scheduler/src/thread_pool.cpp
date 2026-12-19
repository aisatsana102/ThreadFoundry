#include "thread_pool.hpp"
#include "registry.hpp"
#include "job_queue.hpp"
#include "job.hpp"
#include "job_status.hpp"
#include "job_result.hpp"

#include <iostream>
#include <stdexcept>

namespace ThreadFoundry {
  ThreadPool::ThreadPool(size_t workerCount, JobQueue& queue, Registry& registry) 
            : queue_(queue), registry_(registry), running_(false) {
              workers_.reserve(workerCount);
  }

  ThreadPool::~ThreadPool() {
    stop();
  }

  void ThreadPool::start() {
    running_ = true;

    for (size_t i = 0; i < workers_.capacity(); ++i) {
      workers_.emplace_back(&ThreadPool::workerLoop, this);
    }

    std::cout << "[ThreadPool] Started " << workers_.size() << " workers.\n";
  }

  void ThreadPool::stop() {
    if (!running_) { return; }

    running_ = false;

    queue_.close();

    for (auto& thread : workers_) {
      if (thread.joinable()) { thread.join(); }
    }

    workers_.clear();
    std::cout << "[ThreadPool] Stopped all workers.\n";
  }


  void ThreadPool::workerLoop() {
    while (running_) {
      auto job = queue_.pop();
      if (!job) return;

      int jobId = job->getId();

      registry_.updateStatus(jobId, JobStatus::RUNNING);
      
      JobResult result;

      try {
        result = executor_.run(*job);
      } catch (const std::exception& e) {
        
        result.setSuccess(false);
        std::string output = std::string("Job failed. ") + e.what();
        result.setOutput(output);

        registry_.storeResult(jobId, result);
        registry_.updateStatus(jobId, JobStatus::FAILED);
        continue;
      }

      registry_.storeResult(jobId, result);
      registry_.updateStatus(jobId, JobStatus::COMPLETED);
    }
  }
}
