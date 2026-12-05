FROM debian:bookworm-slim

RUN apt-get update && apt-get install -y g++

WORKDIR /app
COPY . .

RUN g++ -std=c++20 -O2 main.cpp -pthread -o file_storing_service

EXPOSE 8081
CMD ["/app/file_storing_service"]
