#include "http_server.hpp"
#include "scheduler.hpp"
#include "job_result.hpp"

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <stdexcept>
#include <iostream>

namespace ThreadFoundry {
  
    HttpServer::HttpServer(int port, Scheduler& scheduler) 
                : port_(port), scheduler_(scheduler) {
      serverImpl_ = new httplib::Server();

      setupRoutes();
    }

    HttpServer::~HttpServer() {
      stop();

      delete static_cast<httplib::Server*>(serverImpl_);
      serverImpl_ = nullptr;
    }

    void HttpServer::start() {
      auto server = static_cast<httplib::Server*> (serverImpl_);

      server->listen("127.0.0.1", port_);
    }


    void HttpServer::stop() {
      auto server = static_cast<httplib::Server*>(serverImpl_);

      server->stop();
    }

    void HttpServer::setupRoutes() {
      auto server = static_cast<httplib::Server*>(serverImpl_);


      server->Post("/submit", [&](const httplib::Request& request, httplib::Response& res) {
        try {
          std::cout << "Submitting job\n";
          nlohmann::json payload = nlohmann::json::parse(request.body);

          int jobId = scheduler_.submitJob(payload.dump());

          nlohmann::json response = { { "jobId", jobId } };
          res.set_content(response.dump(), "application/json");

        } catch (const std::exception& e) {
          nlohmann::json err = {
            { "Error", "Invalid JSON payload" },
            { "what", e.what() }
          };
          res.status = 400;
          res.set_content(err.dump(), "application/json");
        }
      });

      server->Get(R"(/status/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
        int jobId = std::stoi(req.matches[1]);

        std::string status = scheduler_.getJobStatus(jobId);

        nlohmann::json response = {
          { "jobId", jobId },
          { "status", status }
        };
        res.set_content(response.dump(), "application/json");
      });

      server->Get(R"(/result/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
        int jobId = std::stoi(req.matches[1]);

        JobResult result = scheduler_.getJobResult(jobId);
        

        nlohmann::json response = {
          { "jobId", jobId },
          { "result", result.getOutput() }
        };
        res.set_content(response.dump(), "application/json");
      });
    }


}
