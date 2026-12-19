#ifndef THREADGULAG_JOB_RESULT_HPP
#define THREADGULAG_JOB_RESULT_HPP

#include <nlohmann/json.hpp>
#include <string>

namespace ThreadGulag {
  class JobResult {
    public:
      JobResult() = default;
      JobResult(bool success, const std::string& output);

      bool isSuccess() const;
      const std::string& getOutput() const;
      void setSuccess(bool success);
      void setOutput(const std::string& output);
      nlohmann::json toJson() const;

    private:
      bool success_ = false;
      std::string output_;
  };
}

#endif
