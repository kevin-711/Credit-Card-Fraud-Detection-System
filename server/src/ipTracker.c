#include "ipTracker.h"
#include <string.h>
#include <stdio.h>

static ipInfo ips[MAX_CONNECTIONS];
static int ipsStored = 0;

int findIP(const char *ip) {
    for (int i = 0; i < ipsStored; i++) {
        if (strcmp(ips[i].ip, ip) == 0)
            return i;
    }
    
    return -1;
}

void increaseConnections(const char *ip) {

    int index = findIP(ip);

    if (index >= 0) {
        ips[index].numberOfConnections++;
        return;
    }

    if (ipsStored < MAX_CONNECTIONS) {
        strncpy(ips[ipsStored].ip, ip, INET_ADDRSTRLEN);
        ips[ipsStored].ip[INET_ADDRSTRLEN - 1] = '\0';
        ips[ipsStored].numberOfConnections = 1;

        ipsStored++;
    } else {
        perror("Too many unique IPs");
    }
}

int getConnections(const char *ip) {
    int index = findIP(ip);

    if (index != -1) {
        return ips[index].numberOfConnections;
    }

    return 0;
}