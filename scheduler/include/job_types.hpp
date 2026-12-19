#ifndef THREADFOUNDRY_JOB_TYPES_HPP
#define THREADFOUNDRY_JOB_TYPES_HPP

#include <string>
#include <map>
#include <stdexcept>

/*
 * Header that defines the type of jobs the threads workers will do.
*/
namespace ThreadFoundry {
  enum class JobType {
    HASH,
    SORT,
    SIMULATE_DELAY,
    COMPRESS,
    MATRIX_MULTIPLICATION,
    REVERSE_STRING,
    UNKNOWN
  };

  inline JobType stringToJobType(std::string& jobStr) {
    static const std::map<std::string, JobType> jobTypeMap = {
      { "Hash", JobType::HASH },
      { "Sort", JobType::SORT },
      { "Simulate Delay", JobType::SIMULATE_DELAY},
      { "Compress", JobType::COMPRESS },
      { "Matrix Multiplication", JobType::MATRIX_MULTIPLICATION },
      { "Reverse String", JobType::REVERSE_STRING },
      { "Unknown", JobType::UNKNOWN }
    };

    auto iterator = jobTypeMap.find(jobStr);
    if (iterator != jobTypeMap.end()) {
      return iterator->second;
    } else {
      throw std::invalid_argument("Invalid Job String.");
    }
  }
}

#endif
