# Use a base image with LTTng pre-installed
FROM ubuntu:20.04

ENV TZ=Europe/Berlin \
    DEBIAN_FRONTEND=noninteractive

# Install dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    g++ \
    lttng-tools \
    liblttng-ust-dev \
    babeltrace \
    && apt-get clean

# Set the working directory
WORKDIR /app

# Copy the project files into the container
COPY . /app

# Build the application
RUN cmake . && make

# Expose the LTTng live port (5342 by default)
EXPOSE 5342

# Run the LTTng session script and the application
#CMD ["bash", "bin/lttng.sh"]
ENTRYPOINT ["./bin/lttng.sh"]