FROM debian:stable-slim

RUN apt-get update && apt-get install -y \
    build-essential \
    iproute2 \
    iputils-ping

COPY server.c /
COPY src/ /src/
COPY Makefile /
COPY start.sh /

RUN chmod +x /start.sh
RUN make

CMD ["/start.sh"]
    