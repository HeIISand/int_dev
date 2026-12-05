FROM debian:bookworm-slim

RUN apt-get update && apt-get install -y g++

WORKDIR /app
COPY . .

RUN g++ -std=c++20 -O2 main.cpp -pthread -o build_service

EXPOSE 8082
CMD ["/app/build_service"]
