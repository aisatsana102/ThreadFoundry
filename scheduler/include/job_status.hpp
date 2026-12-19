#ifndef THREADFOUNDRY_JOB_STATUS_HPP
#define THREADFOUNDRY_JOB_STATUS_HPP

#include <string>
#include <map>
#include <stdexcept>
namespace ThreadFoundry {
  enum class JobStatus {
    QUEUED,
    RUNNING,
    COMPLETED,
    FAILED
  };

  inline std::string jobStatusToString(JobStatus status) {
    switch (status) {
      case JobStatus::QUEUED: return "Queued";
      case JobStatus::RUNNING: return "Running";
      case JobStatus::COMPLETED: return "Completed";
      case JobStatus::FAILED: return "Failed";
      default: return "Undefined";
    }
  } 

  inline JobStatus stringToJobStatus(const std::string& statusStr) {
    static const std::map<std::string, JobStatus> statusMap = {
      { "Queued", JobStatus::QUEUED },
      { "Running", JobStatus::RUNNING },
      { "Completed", JobStatus::COMPLETED },
      { "Failed", JobStatus::FAILED }
    };

    auto iterator = statusMap.find(statusStr);
    if (iterator != statusMap.end()) {
      return iterator->second;
    } else {
      throw std::invalid_argument("Invalid status string.");
    }
  }
}

#endif
