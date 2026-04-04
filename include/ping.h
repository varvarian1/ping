#include <stdint.h>

typedef struct __attribute__((packed)) icmpHeader
{
    uint8_t type;
    uint8_t code;
    uint16_t checksum;
    uint16_t id;
    uint16_t sequence;
} icmpHeader;

int ping(const char* ip, const unsigned long timeout_ms, unsigned long* time);
int reply(int fd, unsigned long timeout);

static unsigned short checkSum(unsigned short *addr, int count);

void fillSockaddrIn(struct sockaddr_in *addr, const char *ip);
char* getIpByDomain(const char* domain);
