#ifndef THREADFOUNDRY_JOB_EXECUTOR_HPP
#define THREADFOUNDRY_JOB_EXECUTOR_HPP

#include "job_result.hpp"

namespace ThreadFoundry {
  class Job;

  class JobExecutor {
    public:
      JobResult run(const Job& job) const;
  };
}

#endif
