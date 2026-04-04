#include <netinet/ip_icmp.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <time.h>
#include <sys/select.h>
#include <string.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <netdb.h>

#include "../include/ping.h"

int ping(const char* ip, const unsigned long timeout_ms, unsigned long* time)
{
    int fd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (fd == -1)
    {
        perror("socket");
        printf("Run with sudo!\n");
        return -1;
    }

    struct sockaddr_in dest;
    fillSockaddrIn(&dest, ip);

    icmpHeader icmp;
    icmp.type = ICMP_ECHO;
    icmp.code = 0;
    icmp.checksum = 0;
    icmp.id = htons(getpid() & 0xFFFF);
    icmp.sequence = htons(1);

    char buffer[64];
    memset(buffer, 0, sizeof(buffer));

    memcpy(buffer, &icmp, sizeof(icmp));
    icmp.checksum = checkSum((unsigned short*)buffer, sizeof(icmp));
    memcpy(buffer, &icmp, sizeof(icmp));

    struct timeval start_time, end_time;
    gettimeofday(&start_time, NULL);

    ssize_t sent = sendto(fd, buffer, sizeof(icmp), 0, (struct sockaddr*)&dest, sizeof(dest));
    if (sent == -1)
    {
        perror("sendto");
        close(fd);
        return -1;
    }

    int rtt = reply(fd, timeout_ms);
    gettimeofday(&end_time, NULL);

    close(fd);

    if (rtt >= 0)
    {
        double elapsed = (end_time.tv_sec - start_time.tv_sec) * 1000.0 +
                         (end_time.tv_usec - start_time.tv_usec) / 1000.0;

        if (time)
            *time = (unsigned long)elapsed;

        //printf("Ping to %s: RTT = %.0f ms\n", ip, elapsed);
        return (int)elapsed;
    }
    else
    {
        return -1;
    }
}

int reply(int fd, unsigned long timeout_ms)
{
    fd_set readfds;
    struct timeval tv;

    FD_ZERO(&readfds);
    FD_SET(fd, &readfds);

    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;

    int ret = select(fd + 1, &readfds, NULL, NULL, &tv);
    if (ret > 0)
    {
        char recvBuffer[1024];
        struct sockaddr_in replyAddr;
        socklen_t addrlen = sizeof(replyAddr);
        ssize_t len = recvfrom(fd, recvBuffer, sizeof(recvBuffer), 0, 
                               (struct sockaddr*)&replyAddr, &addrlen);
        
        if (len > 0)
        {
            struct iphdr *ip_header = (struct iphdr *)recvBuffer;
            int ip_header_len = ip_header->ihl * 4;
            
            struct icmphdr *icmp_reply = (struct icmphdr *)(recvBuffer + ip_header_len);
            
            if (icmp_reply->type == ICMP_ECHOREPLY && 
                icmp_reply->un.echo.id == htons(getpid() & 0xFFFF))
            {
                return 0;
            }
            else if (icmp_reply->type == ICMP_DEST_UNREACH)
            {
                printf("Destination unreachable\n");
                return -1;
            }
            else if (icmp_reply->type == ICMP_TIME_EXCEEDED)
            {
                printf("Time exceeded\n");
                return -1;
            }
            else
            {
                return -1;
            }
        }
        else
        {
            perror("recvfrom");
            return -1;
        }
    }
    else
    {
        return -1; // Timeout or select error
    }
}

static unsigned short checkSum(unsigned short *addr, int len)
{
    unsigned short *buffer = addr;
    unsigned int sum = 0;

    for (sum = 0; len > 1; len -= 2)
    {
        sum += *buffer++;
    }

    if (len == 1)
    {
        sum += *(unsigned char*)buffer;
    }

    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);

    unsigned short result = ~sum;
    return result;
}

void fillSockaddrIn(struct sockaddr_in *addr, const char *ip)
{
    memset(addr, 0, sizeof(*addr));
    addr->sin_family = AF_INET;

    int inetPtoned = inet_pton(AF_INET, ip, &addr->sin_addr);
    if (inetPtoned <= 0)
    {
        char *newIp = getIpByDomain(ip);
        if (newIp == NULL)
        {
            printf("Failed to resolve domain: %s\n", ip);
            exit(-1);
        }
        inet_pton(AF_INET, newIp, &addr->sin_addr);
        printf("ping sending to %s (%s)\n", ip, newIp);
    }
    else if (inetPtoned == -1)
    {
        puts("ip isn't correct!");
        exit(-1);
    }
    else
    {
        printf("ping sending to %s\n", ip);
    }
}

char* getIpByDomain(const char* domain)
{
    static char ip[INET_ADDRSTRLEN];
    struct addrinfo hints, *res;
    int status;
    
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;  // IPv4
    hints.ai_socktype = SOCK_RAW;
    
    status = getaddrinfo(domain, NULL, &hints, &res);
    if (status != 0)
    {
        fprintf(stderr, "getaddrinfo error: %s\n", gai_strerror(status));
        return NULL;
    }
    
    struct sockaddr_in *ipv4 = (struct sockaddr_in *)res->ai_addr;
    inet_ntop(AF_INET, &(ipv4->sin_addr), ip, INET_ADDRSTRLEN);
    
    freeaddrinfo(res);
    return ip;
}
