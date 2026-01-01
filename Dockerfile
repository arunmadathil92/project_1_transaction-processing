# Use a lightweight Ubuntu base
FROM clojure:tools-deps-trixie

# Set non-interactive mode for apt
ENV DEBIAN_FRONTEND=noninteractive

# Install dependencies
RUN apt-get update && apt-get install -y \
    leiningen \
    clang \
    clang-tidy \
    cmake \
    ninja-build \
    git \
    graphviz \
    gnuplot

# Set working directory inside the container
WORKDIR /workspace

# By default, run bash
CMD ["/bin/bash"]