#ifndef IP_TRACKER_HEADER
#define IP_TRACKER_HEADER

#include <arpa/inet.h>

#define MAX_CONNECTIONS 1000

// Basically just a simnple hashmap
typedef struct {
    char ip[INET_ADDRSTRLEN];
    int numberOfConnections;
} ipInfo;


int findIP(const char *ip);
void increaseConnections(const char *ip);
int getConnections(const char *ip);

#endif