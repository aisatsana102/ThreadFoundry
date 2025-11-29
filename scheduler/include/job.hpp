#ifndef THREADGULAG_JOB_HPP
#define THREADGULAG_JOB_HPP

#include <string>

namespace ThreadGulag {
  enum class JobType;
  enum class JobStatus;

  class Job {
    public:
      Job(int id, JobType jobType);

      int getId() const;
      JobType getType() const;
      JobStatus getStatus() const;

      void setStatus(JobStatus status);

    private:
      int jobId_;
      JobType jobtype_;
      JobStatus jobStatus_;
  };
}


#endif
