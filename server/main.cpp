#include "../core/server.hpp"
#include "../utils/logger.hpp"
#include "../utils/config.hpp"

#include <iostream>
#include <csignal>

std::atomic<bool> running{true};

void signalHandler(int signal)
{
    Logger::getInstance().info("Received signal " + std::to_string(signal) + ", shutting down...");
    running = false;
}

int main(int argc, char *argv[])
{
    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    Logger::getInstance().info("Starting Cerver++ HTTP Server");

    try
    {
        Config config;
        config.port = 8080;
        config.host = "0.0.0.0";
        config.threadPoolSize = 4;
        config.wwwRoot = "./www";

        Server server(config);

        // Setup routes
        server.getRouter().get("/", [](const HttpRequest &req)
                               {
            HttpResponse res;
            res.setStatus(200, "OK");
            res.setHeader("Content-Type", "text/html");
            res.setBody("<h1>Welcome to Cerver++</h1>");
            return res; });

        server.getRouter().get("/health", [](const HttpRequest &req)
                               {
            HttpResponse res;
            res.setStatus(200, "OK");
            res.setHeader("Content-Type", "application/json");
            res.setBody("{\"status\": \"healthy\"}");
            return res; });

        server.start();

        while (running)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        server.stop();
    }
    catch (const std::exception &e)
    {
        Logger::getInstance().error("Fatal error: " + std::string(e.what()));
        return 1;
    }

    Logger::getInstance().info("Server shutdown complete");
    return 0;
}
