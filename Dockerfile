FROM gcc:12.2.0 AS builder

WORKDIR /build

COPY . .

RUN make

FROM alpine:3.18

RUN apk add --no-cache libstdc++

WORKDIR /app

COPY --from=builder /build/lab7 .

RUN chmod +x lab7

CMD ["./lab7"]