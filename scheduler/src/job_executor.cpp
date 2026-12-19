#include "job_executor.hpp"
#include "job.hpp"
#include "job_types.hpp"

#include <algorithm>
#include <chrono>
#include <functional>
#include <stdexcept>
#include <thread>
#include <vector>
#include <zlib.h>

namespace ThreadFoundry {
  namespace {
    using Json = nlohmann::json;
    using Matrix = std::vector<std::vector<double>>;

    std::string reverseText(std::string text) {
      // Reverse each UTF-8 sequence first so the final reversal preserves it.
      for (auto begin = text.begin(); begin != text.end();) {
        auto end = begin + 1;
        while (end != text.end() && (*end & 0xc0) == 0x80) ++end;
        std::reverse(begin, end);
        begin = end;
      }
      std::reverse(text.begin(), text.end());
      return text;
    }

    std::string compressText(const std::string& text) {
      uLongf size = compressBound(text.size());
      std::vector<Bytef> bytes(size);
      if (compress(bytes.data(), &size, reinterpret_cast<const Bytef*>(text.data()),
                   text.size()) != Z_OK) {
        throw std::runtime_error("Compression failed");
      }
      constexpr char hex[] = "0123456789abcdef";
      std::string output;
      output.reserve(size * 2);
      for (size_t i = 0; i < size; ++i) {
        output += hex[bytes[i] >> 4];
        output += hex[bytes[i] & 15];
      }
      return output;
    }

    Matrix readMatrix(const Json& input) {
      if (!input.is_array() || input.empty() || input.size() > 512 ||
          input.front().empty() || input.front().size() > 512) {
        throw std::invalid_argument("Matrix dimensions must be between 1 and 512");
      }
      for (const auto& row : input) {
        if (!row.is_array() || row.size() != input.front().size()) {
          throw std::invalid_argument("Matrix rows must have equal lengths");
        }
      }
      return input.get<Matrix>();
    }

    Matrix multiply(const Matrix& a, const Matrix& b) {
      if (a.front().size() != b.size()) {
        throw std::invalid_argument("Incompatible matrix dimensions");
      }
      Matrix result(a.size(), std::vector<double>(b.front().size()));
      for (size_t i = 0; i < a.size(); ++i)
        for (size_t k = 0; k < b.size(); ++k)
          for (size_t j = 0; j < b[k].size(); ++j)
            result[i][j] += a[i][k] * b[k][j];
      return result;
    }
  }

  JobResult JobExecutor::run(const Job& job) const {
    const auto request = Json::parse(job.getPayloadJson());
    const auto& data = request.at("data");
    switch (job.getType()) {
      case JobType::REVERSE_STRING:
        return {true, reverseText(data.get<std::string>())};
      case JobType::HASH:
        return {true, std::to_string(std::hash<std::string>{}(data.get<std::string>()))};
      case JobType::COMPRESS:
        return {true, compressText(data.get<std::string>())};
      case JobType::SORT: {
        auto numbers = data.get<std::vector<double>>();
        std::sort(numbers.begin(), numbers.end());
        return {true, Json(numbers).dump()};
      }
      case JobType::SIMULATE_DELAY: {
        if (!data.is_number_integer() || data < 0 || data > 60000) {
          throw std::invalid_argument("Delay must be 0 to 60000 milliseconds");
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(data.get<int>()));
        return {true, "Delay completed"};
      }
      case JobType::MATRIX_MULTIPLICATION:
        return {true, Json(multiply(readMatrix(data.at("a")), readMatrix(data.at("b")))).dump()};
      default:
        throw std::invalid_argument("Unsupported job type");
    }
  }
}
