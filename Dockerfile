# ===============================
# Stage 1: Build
# ===============================
FROM ubuntu:22.04 AS builder

# Install build dependencies (no nlohmann-json3-dev needed)
RUN apt-get update && apt-get install -y \
    cmake \
    g++ \
    make \
    git \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy source code
COPY . .

# Build project (FetchContent will download nlohmann/json automatically)
RUN mkdir build && cd build && cmake .. && cmake --build .

# ===============================
# Stage 2: Runtime
# ===============================
FROM ubuntu:22.04

# Copy the compiled binary only
COPY --from=builder /app/build/json-cli /usr/local/bin/json-cli

# Default entrypoint so container runs like a CLI tool
ENTRYPOINT ["json-cli"]