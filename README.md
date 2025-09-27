# KVStore

**KVStore** is a Redis-inspired, in-memory key-value store written in
modern C++.\
It uses the **Redis Serialization Protocol (RESP)**, so you can interact
with it using `redis-cli` or any Redis client library.

------------------------------------------------------------------------

## Features

-   In-memory key-value store (no persistence)
-   RESP-compatible protocol
-   Supports basic commands:
    -   `PING`
    -   `SET key value`
    -   `GET key`
    -   `DEL key`
    -   `SHUTDOWN`
-   Multi-threaded server (one thread per client)
-   **Graceful shutdown** via:
    -   `Ctrl+C` (`SIGINT`) locally
    -   `docker stop` in container
    -   `SHUTDOWN` command remotely
-   Packaged with Docker

------------------------------------------------------------------------

## Quick Start

### Run with Docker

Build the image:

``` bash
docker build -t kvstore .
```

Run the container:

``` bash
docker run -p 6379:6379 kvstore
```

The server starts and listens on port **6379**.

------------------------------------------------------------------------

## Usage

### Using `redis-cli`

You can connect with the Redis CLI (installed via
`apt install redis-tools`):

``` bash
redis-cli -p 6379
```

Examples:

``` bash
127.0.0.1:6379> PING
PONG
127.0.0.1:6379> SET foo bar
OK
127.0.0.1:6379> GET foo
"bar"
127.0.0.1:6379> DEL foo
(integer) 1
127.0.0.1:6379> GET foo
(nil)
127.0.0.1:6379> SHUTDOWN
OK
```

After `SHUTDOWN`, the server exits gracefully.

------------------------------------------------------------------------

## Configuration

-   **Port:** Default = `6379`.\
    To map to another host port:

    ``` bash
    docker run -p 12345:6379 kvstore
    ```

-   **Persistence:** None (all data is lost when container stops).

------------------------------------------------------------------------

## Development

Build and run outside Docker:

``` bash
mkdir build && cd build
cmake ..
make
./kvstore
```

------------------------------------------------------------------------

## Architecture and Source Files

The project is organized in a modular OOP structure with headers in
`include/` and implementations in `src/`:

-   **`include/KeyValueStore.hpp` / `src/KeyValueStore.cpp`**\
    Implements a thread-safe in-memory key-value store using a
    `std::unordered_map` with a mutex.

-   **`include/RESP.hpp` / `src/RESP.cpp`**\
    Implements the Redis Serialization Protocol (RESP) parser and
    response generators (Simple Strings, Errors, Integers, Bulk Strings,
    Arrays, Nil).

-   **`include/Server.hpp` / `src/Server.cpp`**\
    Implements the TCP server. Manages client connections in separate
    threads, command parsing, and communication using RESP. Supports
    graceful shutdown via `SIGINT`, `SIGTERM`, or `SHUTDOWN` command.

-   **`src/main.cpp`**\
    Entry point. Initializes the server on port 6379 and starts the
    event loop.

-   **`CMakeLists.txt`**\
    Configures the build using CMake with C++17.

-   **`Dockerfile`**\
    Multi-stage build: compiles in a builder container, then copies the
    binary to a lightweight runtime image.

------------------------------------------------------------------------

## Approach

The project started as a simple line-based key-value server.\
It evolved into a **RESP-compatible server** so that standard Redis
tools (`redis-cli`, libraries) can be used seamlessly.\
We added: - **Multi-threading** to support multiple clients.\
- **Graceful shutdown** with both signals and a `SHUTDOWN` command.\
- **Dockerization** for easy deployment.

This architecture keeps the implementation simple but extendable if you
want to add more Redis-like features (e.g., lists, pub/sub,
persistence).

------------------------------------------------------------------------

## License

[MIT](./LICENSE) © 2025 Bruno Maio