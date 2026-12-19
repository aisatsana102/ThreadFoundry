#include "job.hpp"
#include "job_status.hpp"
#include "job_types.hpp"

namespace ThreadFoundry {
  Job::Job(int id, JobType jobType, std::string& payloadJson) : jobId_(id), jobType_(jobType), jobStatus_(JobStatus::QUEUED), payloadJson_(payloadJson) { }

  int Job::getId() const {
    return jobId_;
  }

  JobType Job::getType() const {
    return jobType_;
  }

  JobStatus Job::getStatus() const {
    return jobStatus_;
  }

  void Job::setStatus(JobStatus status) {
    jobStatus_ = status;
  }
  
  const std::string &Job::getPayloadJson() const {
    return payloadJson_;
  }
}
