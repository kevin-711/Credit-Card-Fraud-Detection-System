# Credit-Card-Fraud-Detection-System

COMPILATION + RUN INSTRUCTIONS (LOCALLY):
-------------------------------
    --> 1. In ./client and ./server, run: make
    --> 2. In terminal A run: ./server [port #]
    --> 3. In terminal B run: ./client [port #] [action] -local
    
    Note: 
    - "-local" flag is required when running locally, as the client changes its IP during runtime otherwise
    - Valid actions include safe, cardStolen, highFrequency, and random


RUN INSTRUCTIONS (GNS3):
-------------------------------
    --> 1. In the client console run: ./client 8080 [action] [Optional: -disable_random_ip]

    Note: 
    - Required files are automatically compiled, and server is started with port 8080 on load
    - Valid actions include safe, cardStolen, highFrequency, and random
    - "-disable_random_ip" flag can be used to disable changing of client IP. We use 192.168.10.11/24 by default

See setup.pdf on how to setup this project for your own device