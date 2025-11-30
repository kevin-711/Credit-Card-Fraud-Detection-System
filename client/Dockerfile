FROM debian:stable-slim

RUN apt-get update && apt-get install -y \
    build-essential \
    iproute2 \
    iputils-ping

COPY client.c /
COPY Makefile /
COPY src/ /src/
COPY start.sh /

RUN chmod +x /start.sh
RUN make

CMD ["/start.sh"]
