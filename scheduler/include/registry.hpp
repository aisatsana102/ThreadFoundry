#ifndef THREADFOUNDRY_REGISTRY_HPP
#define THREADFOUNDRY_REGISTRY_HPP

#include <unordered_map>
#include <mutex>

#include "job_status.hpp"
#include "job_result.hpp"

namespace ThreadFoundry {
  class Job;

  class Registry {
    public:
      Registry() = default;

      void registerJob(int jobId, JobStatus initialStatus);
      
      void updateStatus(int jobId, JobStatus newStatus);

      void storeResult(int jobId, const JobResult& result);

      JobStatus getStatus(int jobId) const;

      JobResult getResult(int jobId) const;

      bool exists(int jobId) const;

    private:
      std::unordered_map<int, JobStatus> statusMap_;

      std::unordered_map<int, JobResult> resultMap_;

      mutable std::mutex mutex_;
  };
}


#endif
