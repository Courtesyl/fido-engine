#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mailer.h"

#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>

#define HELLO_DATA_COUNT (sizeof(hello_data) / sizeof(hello_data[0]))

size_t binkp_pack_frame(void *buf, size_t max_len, const char *hello_buf[], size_t count){
    struct binkp_command_frame *frame = buf;
    frame->command_id = 0;

    char *write_ptr = frame->data;
    for(size_t i = 0; i < count; i++){
        size_t len = strlen(hello_buf[i]) + 1;
        memcpy(write_ptr, hello_buf[i], len);
        write_ptr += len;
    }
    uint16_t payload_size = (uint16_t)(write_ptr - (char*)&frame->command_id);
    frame->header.command_byte = 1;
    frame->header.payload = htons(payload_size);

    return(write_ptr - (char*)buf);
}

int binkp_unpack_frame(void *buf, size_t received_len, struct binkp_command_frame **out_frame){
    if(received_len < sizeof(struct binkp_header)){
        return -1;
    }

    uint16_t raw_header = ntohs(*(uint16_t*)buf);
    struct binkp_header *header = (struct binkp_header *)&raw_header;

    size_t expected_len = sizeof(struct binkp_header) + header->payload;
    if(received_len < expected_len){
        return 0;
    }
    *(uint16_t *)buf = raw_header;
    *out_frame = (struct binkp_command_frame *)buf;
    return 1;


}


int main(void)
{
    char ip_addr[] = "127.0.0.1";
    uint8_t tx_packet[512];
    uint8_t rx_packet[512];

    struct sockaddr_in net_info;
    memset(&net_info, 0, sizeof(net_info));

    net_info.sin_family = AF_INET;
    net_info.sin_port   = htons(24554);
    inet_pton(AF_INET, ip_addr, &net_info.sin_addr);

    
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        return EXIT_FAILURE;
    }
    
    int res;
    res = connect(sock, (struct sockaddr *)&net_info, sizeof(net_info));
    if (res < 0) {
        close(sock);
        return EXIT_FAILURE;
    }

    const char *hello_data[] = {
        "SYS:Fidosticks",
        "ZON:2",
        "NET:5020",
        "NODE:100",
        "VER:FidoEngine/0.1 Linux",
    };

    
    size_t tx_packet_size = binkp_pack_frame(tx_packet, sizeof(tx_packet), hello_data, HELLO_DATA_COUNT);
    if(tx_packet_size == 0){
        printf("TX_Packet size too small");
        return EXIT_FAILURE;
    }

    res = send(sock, tx_packet, tx_packet_size, 0);
    if(res < 0){
        printf("Couldnt send");
        close(sock);
        return EXIT_FAILURE;
    }

    size_t total_bytes;
    
    res = recv(sock, rx_packet, sizeof(rx_packet), 0)
    if(res < 0){
        printf("Couldnt recv");
        close(sock);
        return EXIT_FAILURE;
    }

    struct binkp_command_frame *rx_frame;
    if(binkp_unpack_frame(rx_packet, res, &rx_frame) < 0){
        printf("error unpacking frame");
        close(sock);
        return EXIT_FAILURE;
    }


    close(sock);
    return EXIT_SUCCESS;
}

