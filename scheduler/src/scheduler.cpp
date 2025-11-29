#include "scheduler.hpp"
#include "job_queue.hpp"
#include "thread_pool.hpp"
#include "registry.hpp"

#include <nlohmann/json.hpp>

namespace ThreadGulag {

  Scheduler::Scheduler(int workerCount) {
    if (workerCount <= 0) {
      workerCount = std::thread::hardware_concurrency();
      if (workerCount == 0) {
        workerCount = 4;
      }
    }

    queue_ = std::make_unique<JobQueue>();
    registry_ = std::make_unique<Registry>();
    pool_ = std::make_unique<ThreadPool>(workerCount, *queue_, *registry_);

    pool_->start();
  }

  Scheduler::~Scheduler() {
    pool_->stop();
  }

  int Scheduler::submitJob(const std::string& payloadJson) {
    json payload = json::parse(payloadJson);

    int id = generateJobId();
    
    std::string typeStr = payload["type"];
    jobType type = jobTypeFromSting(typeStr);

    Job job(id, type);

    registry_->registerJob(id, JobStatus::(QUEUED));
    
    queue_->push(std::move(job));

    return id;
  }

  std::string getJobStatus(int jobId) const {
    JobStatus status = registry_->getJobStatus(jobId);
    return jobStatusToString(status);
  }

  JobResult Scheduler::getJobResult(int jobId) const {
    return registry_->getResult(jobId);
  }

  int Scheduler::generateJobId() {
    return nextId_.fetch_add(1);
  }
}
