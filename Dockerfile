# oldest current ubuntu lts for glib compatibility
FROM ubuntu:20.04

# avoid popups
ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    g++ cmake make \
    libfltk1.3-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .

# using custom Makefile
RUN make linux
