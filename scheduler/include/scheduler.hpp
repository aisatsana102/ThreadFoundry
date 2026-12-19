#ifndef THREADFOUNDRY_SCHEDULER_HPP
#define THREADFOUNDRY_SCHEDULER_HPP

#include <string>
#include <memory>
#include <atomic>

namespace ThreadFoundry {
  class JobQueue;
  class ThreadPool;
  class Registry;

  enum class JobType;
  class JobResult;
}

namespace ThreadFoundry {
  class Scheduler {
    public:
      explicit Scheduler(int workerCount = 0);

      ~Scheduler();

      Scheduler(const Scheduler&) = delete;
      Scheduler& operator=(const Scheduler&) = delete;

      int submitJob(const std::string& payloadJson);

      std::string getJobStatus(int jobId) const;

      JobResult getJobResult(int jobId) const;

    private:
      std::unique_ptr<JobQueue> queue_;
      std::unique_ptr<ThreadPool> pool_;
      std::unique_ptr<Registry> registry_;

      std::atomic<int> nextId_{0};

      int generateJobId();

  };
}

#endif
