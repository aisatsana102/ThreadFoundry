#ifndef THREADFOUNDRY_JOB_HPP
#define THREADFOUNDRY_JOB_HPP

#include <string>

namespace ThreadFoundry {
  enum class JobType;
  enum class JobStatus;

  class Job {
    public:
      Job(int id, JobType jobType, std::string& payloadJson);

      int getId() const;
      JobType getType() const;
      JobStatus getStatus() const;

      void setStatus(JobStatus status);

      const std::string& getPayloadJson() const;

    private:
      int jobId_;
      JobType jobType_;
      JobStatus jobStatus_;
      std::string payloadJson_;
  };
}


#endif
