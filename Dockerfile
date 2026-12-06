# 20.04 for older glib compaitbility
FROM ubuntu:20.04

# avoid popups
ENV DEBIAN_FRONTEND=noninteractive

# from https://github.com/fltk/fltk/blob/master/README.Unix.txt
# + wget for fecthing repo
RUN apt-get update && apt-get install -y    \
g++                                         \
make                                        \
cmake                                       \
libx11-dev                                  \
libglu1-mesa-dev                            \
libxft-dev                                  \
libxcursor-dev                              \
wget                                        \
&& rm -rf /var/lib/apt/lists/*

WORKDIR /opt

RUN wget https://github.com/fltk/fltk/archive/refs/tags/release-1.4.5.tar.gz -O fltk.tar.gz && \
    tar -xzf fltk.tar.gz

# build from source
RUN cd fltk-release-1.4.5 &&            \
    cmake -B build                      \
          -DCMAKE_BUILD_TYPE=Release    \
          -DFLTK_BUILD_TEST=OFF         \
          -DFLTK_BUILD_EXAMPLES=OFF &&  \
    cmake --build build -j$(nproc) &&   \
    cmake --install build

WORKDIR /app
COPY . .

RUN make linux
