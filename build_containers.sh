#!/bin/sh

DOCKER_USER="kkevin711"
CLIENT_IMAGE="my-client"
SERVER_IMAGE="my-server"
TAG="latest"

sudo docker build -t $CLIENT_IMAGE ./client
sudo docker build -t $SERVER_IMAGE ./server

sudo docker tag $CLIENT_IMAGE $DOCKER_USER/$CLIENT_IMAGE:$TAG
sudo docker tag $SERVER_IMAGE $DOCKER_USER/$SERVER_IMAGE:$TAG

sudo docker push $DOCKER_USER/$CLIENT_IMAGE:$TAG
sudo docker push $DOCKER_USER/$SERVER_IMAGE:$TAG