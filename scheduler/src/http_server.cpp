#include "http_server.hpp"
#include "scheduler.hpp"

#include <httplib.h>

namespace ThreadGulag {
  class HttpServer {
    /**
    *  @brief Creates a new HttpServer object.
    *  @param port 
    *  @param scheduler
    */
    HttpServer::HttpServer(int port, Scheduler& scheduler) 
                : port_(port), scheduler_(scheduler) {
      serverImpl_ = new httplib::Server();

      setupRoutes();
    }

    /**
     * @brief HttpServer decontstructor.
    */
    HttpServer::~HttpServer() {
      stop();

      delete static_cast<httplib::Server*>(serverImpl_);
      serverImpl_ = nullptr;
    }

    /**
     * @brief Starts the HTTP server.
    */
    void HttpServer::start() {
      auto server = static_cast<httpLib::Server*>(serverImpl_);

      server->listen("0.0.0.0", port);
    }

    /**
     * @brief Stops the HTTP Server.
    */
    void HttpServer::stop() {
      auto server = static_cast<httpLib::Server*>(serverImpl_);

      server->stop();
    }

    void HttpServer::setupRoutes() {
      auto server = static_cast<httpLib::Server*>(serverImpl_);

      // TODO: Add routing for POST /submit, GET /status/<id>, GET /result/<id>
    }
  };
}
