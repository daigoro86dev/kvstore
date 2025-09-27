FROM ubuntu:22.04

# Install build tools
RUN apt-get update && \
    apt-get install -y cmake g++ make && \
    rm -rf /var/lib/apt/lists/*

# Copy source into container
WORKDIR /app
COPY . .

# Build
RUN mkdir build && cd build && cmake .. && cmake --build .

# Expose default port
EXPOSE 6379

# Default entrypoint
CMD ["./build/kvstore"]