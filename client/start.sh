#!/bin/sh

ip addr flush dev eth0
ip addr add 192.168.10.11/24 dev eth0
ip link set eth0 up

echo "Client container ready at 192.168.10.11"

sh
