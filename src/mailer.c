#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <netinet/in.h>
#include <sys/socket.h>

int main(void)
{
    char ip_addr[] = "127.0.0.1";

    struct sockaddr_in net_info;
    memset(&net_info, 0, sizeof(net_info));

    net_info.sin_family = AF_INET;
    net_info.sin_port   = htons(24554);
    inet_pton(AF_INET, ip_addr, &net_info.sin_addr);

    int res;
    res = socket(AF_INET, SOCK_STREAM, 0);
    if (res < 0) {
        return EXIT_FAILURE;
    }

    connect(res, (struct sockaddr *)&net_info, sizeof(net_info));

    return EXIT_SUCCESS;
}