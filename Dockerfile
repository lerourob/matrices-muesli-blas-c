FROM debian:trixie-slim

ENV DEBIAN_FRONTEND noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends curl

RUN apt-get install -y \
    gdb \
    build-essential \
    make \
    astyle  \
    indent \
    valgrind \
    clang \
    clang-tidy \
    clangd \
    git

CMD ["/bin/bash"]