#include "job.hpp"
#include "job_status.hpp"
#include "job_type.hpp"

namespace ThreadGulag {
  Job::Job(int id, JobType jobType) : jobId_(id), jobType_(jobType) {
    
  }

  int Job::getId() const {
    return jobId_;
  }

  JobType Job::getType() const {
    return jobType_;
  }

  JobStatus Job::gebStatus() const {
    return jobStatus_;
  }

  void Job::setStatus(Jobstatus status) {
    jobStatus_ = status;
  }
}
