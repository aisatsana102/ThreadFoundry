#include "job_result.hpp"

namespace ThreadFoundry {
  JobResult::JobResult(bool success, const std::string& output) : success_(success), output_(output) { }

  bool JobResult::isSuccess() const {
    return success_;
  }

  const std::string& JobResult::getOutput() const {
    return output_;
  }

  void JobResult::setSuccess(bool success) {
    success_ = success;
  }

  void JobResult::setOutput(const std::string& output) {
    output_ = output;
  }
  
  nlohmann::json JobResult::toJson() const {
    return {
      {"success", success_},
      {"output", output_}
    };
  }
}
