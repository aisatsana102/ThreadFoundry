#ifndef THREADGULAG_HTTP_SERVER_HPP
#define THREADGULAG_HTTP_SERVER_HPP

#include <string>


namespace ThreadGulag {
  class Scheduler;

  class HttpServer {
    public:
      HttpServer(int port, Scheduler& scheduler);

      ~HttpServer();

      HttpServer(const HttpServer&) = delete;
      HttpServer& operator=(const HttpServer&) = delete;

      void start();

      void stop();

    private:
      int port_;
      Scheduler& scheduler_;

      void* serverImpl_ = nullptr;

      void setupRoutes();
  };
}

#endif
