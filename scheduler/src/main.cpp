#include <iostream>

#include "http_server.hpp"
#include "thread_pool.hpp"
#include "registry.hpp"
#include "scheduler.hpp"

using namespace ThreadFoundry;

int main() {
  const int c_port = 8080;
  
  Scheduler scheduler = Scheduler(2);
  std::cout << "Starting server..\n";

  HttpServer httpServer = HttpServer(c_port, scheduler);
  httpServer.start();
}
