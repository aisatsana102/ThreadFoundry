#include "registry.hpp"

namespace ThreadGulag {
  Registry::Registry() { }

  void Registry::registerJob(int jobId, JobStatus initialStatus) {
    std::lock_guard<std::mutex> lock(mutex_);

    statusMap_.emplace(jobId, initialStatus);
  }

  void Registry::storeResult(int jobId, JobResult& result) {
    std::lock_guard<std::mutex> lock(mutex_);

    resultMap_.emplace(jobId, result);
  }

  void Registry::updateStatus(int jobId, JobStatus newStatus) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto iterator = statusMap_.find(jobId);
    if (iterator != statusMap_.end()) {
      iterator->second = newStatus;
    }
  }
  
  JobStatus Registry::getStatus(int jobId) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto iterator = statusMap_.find(jobId);
    if (iterator != statusMap_.end()) {
      return iterator->second;
    }
    throw std::runtime_error("Job ID not found.");
  }

  JobResult Registry::getResult(int jobId) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto iterator = resultMap_.find(jobId);
    if (iterator != resultMap_.end()) {
      return iterator->second;
    }
    throw std::runtime_error("Job Result not found.");
  }

  bool Registry::exists(int jobid) const {
    std::lock_guard<std::mutex> lock(mutex_);
    return statusMap_.find(jobId) != statusMap_.end();
  }
}
