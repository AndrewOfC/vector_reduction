##
## Container to build&test
## obtain key from from github.com => Settings => Credentials => Personal Access Token
## enable write:packages
##
## ```bash
## docker build -t containername .
## export GHCR_KEY=xxxxx
## echo $GHCR_KEY | docker login ghcr.io -u USERNAME --password-stdin
## docker tag containername  ghcr.io/username(lowercase)/containername
## docker push ghcr.io/username(lowercase)/continername
## ```
##
##  Then enable repo or make container public:
##     github.com => Packages
##
FROM ubuntu:latest
RUN dpkg --add-architecture amd64
RUN echo "Architectures: arm64 amd64" >> /etc/apt/sources.list.d/ubuntu.sources
RUN apt-get update && apt-get upgrade -y
RUN apt-get update --fix-missing
RUN apt-get install -y build-essential git sudo file cmake python3-jinja2 \
      libboost-program-options-dev libboost-timer-dev libgtest-dev \
      libboost-json-dev libtbb-dev \
      gcc-x86-64-linux-gnu g++-x86-64-linux-gnu binutils-x86-64-linux-gnu \
      crossbuild-essential-i386 qemu-user qemu-system-x86 \
      libboost-program-options-dev:amd64 libboost-timer-dev:amd64 libgtest-dev:amd64 \
      libboost-json-dev:amd64 libtbb-dev:amd64


RUN  deluser ubuntu
ARG USER=andrew
RUN  useradd ${USER} -u 1000 -G sudo
RUN  echo ${USER}:password | chpasswd
RUN  echo "${USER} ALL=(ALL) NOPASSWD: ALL" > /etc/sudoers.d/${USER}
RUN  chown root /etc/sudoers.d/${USER}
