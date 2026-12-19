#ifndef THREADGULAG_JOB_EXECUTOR_HPP
#define THREADGULAG_JOB_EXECUTOR_HPP

#include "job_result.hpp"

namespace ThreadGulag {
  class Job;

  class JobExecutor {
    public:
      JobResult run(const Job& job) const;
  };
}

#endif
