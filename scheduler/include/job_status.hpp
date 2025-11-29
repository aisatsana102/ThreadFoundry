#ifndef THREADGULAG_JOB_STATUS_HPP
#define THREADGULAG_JOB_STATUS_HPP

namespace ThreadGulag {
  enum class JobStatus {
    QUEUED,
    RUNNING,
    COMPLETED,
    FAILED
  };
}

#endif
