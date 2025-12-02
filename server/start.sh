#!/bin/sh

ip addr flush dev eth0
ip addr add 192.168.10.10/24 dev eth0
ip link set eth0 up

echo "Server running on 192.168.10.10"\

./server 8080

sh
