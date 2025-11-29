#include "job_result.hpp"

namespace ThreadGulag {
  JobResult::JobResult(bool success, std::string& output) : success_(success), output_(output) { }

  bool JobResult::isSuccess() const {
    return success_;
  }

  const std::string& JobResult::getOutput() const {
    return output_;
  }

  void JobResult::setSuccess(bool success) {
    success_ = success;
  }

  void JobResult::setOutput(std::string& output) {
    output_ = output;
  }
  
  nholmann::json JobResult::toJson() const {
    return {
      {"success", success_},
      {"output", output_}
    };
  }
}
