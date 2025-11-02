FROM ubuntu:20.04

RUN apt-get update && \
    apt-get install -y python3 python3-pip bash && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY . .

RUN chmod +x build.sh && ./build.sh

CMD ["./sokol"]
