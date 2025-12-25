FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    bc \
    bison \
    flex \
    libssl-dev \
    libelf-dev \
    dwarves \
    pahole \
    rsync \
    git \
    wget \
    curl \
    ca-certificates \
    file \
    ccache \
    pkg-config \
    python3 \
    python3-pip \
    ninja-build \
    libncurses-dev \
    cpio \
    && rm -rf /var/lib/apt/lists/*

# Optional: cross compile toolchain for x86_64 from arm64 host if you want it later
# RUN apt-get update && apt-get install -y --no-install-recommends \
#     gcc-x86-64-linux-gnu \
#     binutils-x86-64-linux-gnu \
#     && rm -rf /var/lib/apt/lists/*

RUN ccache --set-config=cache_dir=/ccache || true

CMD ["/bin/bash"]