# Cerver++

A lightweight, high-performance HTTP server written in modern C++17.

## Features

- **Multi-threaded**: Configurable thread pool for handling concurrent connections
- **Cross-platform**: Supports Windows and POSIX systems
- **Routing**: Express-style routing with parameter support
- **Lightweight**: Minimal dependencies, small memory footprint
- **Modern C++**: Built with C++17 features

## Project Structure

```
cerver++/
├── server/           # Entry point
│   └── main.cpp
├── core/             # Core server implementation
│   ├── server.hpp
│   └── server.cpp
├── network/          # Network layer
│   ├── socket.hpp
│   ├── socket.cpp
│   ├── connection_handler.hpp
│   └── connection_handler.cpp
├── http/             # HTTP protocol handling
│   ├── http_request.hpp
│   ├── http_response.hpp
│   ├── http_parser.hpp
│   └── http_parser.cpp
├── routing/          # Request routing
│   ├── router.hpp
│   └── router.cpp
├── threading/        # Thread pool
│   ├── thread_pool.hpp
│   └── thread_pool.cpp
├── utils/            # Utilities
│   ├── logger.hpp
│   ├── logger.cpp
│   └── config.hpp
├── www/              # Static files directory
├── tests/            # Test files
├── CMakeLists.txt    # Build configuration
└── README.md
```

## Building

### Prerequisites

- CMake 3.16 or higher
- C++17 compatible compiler (GCC 8+, Clang 7+, MSVC 2019+)

### Build Instructions

```bash
# Create build directory
mkdir build && cd build

# Configure
cmake ..

# Build
cmake --build .

# Or on Windows with MSVC
cmake --build . --config Release
```

### Build Options

- `-DBUILD_TESTS=ON` - Enable building tests

## Usage

### Basic Server

```cpp
#include "core/server.hpp"

int main() {
    Config config;
    config.port = 8080;
    config.threadPoolSize = 4;

    Server server(config);

    server.getRouter().get("/", [](const HttpRequest& req) {
        return HttpResponse::ok("<h1>Hello, World!</h1>", "text/html");
    });

    server.getRouter().get("/api/users/:id", [](const HttpRequest& req) {
        return HttpResponse::ok("{\"user\": \"example\"}", "application/json");
    });

    server.start();

    // Keep running...
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return 0;
}
```

### Configuration

Create a `config.ini` file:

```ini
host=0.0.0.0
port=8080
thread_pool_size=4
www_root=./www
log_file=server.log
enable_logging=true
max_connections=1000
request_timeout=30000
max_request_size=1048576
```

Load configuration:

```cpp
Config config;
config.loadFromFile("config.ini");
```

### Routing

```cpp
// Simple routes
router.get("/", handler);
router.post("/api/data", handler);
router.put("/api/data/:id", handler);
router.del("/api/data/:id", handler);

// Route with parameters
router.get("/users/:id", [](const HttpRequest& req) {
    // Access parameter via request
    return HttpResponse::ok("User profile");
});

// Custom 404 handler
router.setNotFoundHandler([](const HttpRequest& req) {
    return HttpResponse::notFound("Page not found");
});
```

### Response Helpers

```cpp
HttpResponse::ok("Success", "text/plain");
HttpResponse::notFound("Not found");
HttpResponse::badRequest("Invalid input");
HttpResponse::internalError("Server error");
HttpResponse::redirect("/new-location");
```

### Logging

```cpp
Logger::getInstance().setLogLevel(LogLevel::DEBUG);
Logger::getInstance().setLogFile("server.log");

Logger::getInstance().info("Server started");
Logger::getInstance().error("Something went wrong");
```

## License

MIT License

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.
