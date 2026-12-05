FROM debian:bookworm-slim

RUN apt-get update && apt-get install -y g++

WORKDIR /app
COPY . .

RUN g++ -std=c++20 -O2 main.cpp -pthread -o api_gateway

EXPOSE 8080
CMD ["/app/api_gateway"]
