#pragma once
#include <stdint.h>
#include <stdlib.h>

struct binkp_header {
    uint16_t payload : 15;
    uint16_t command_byte : 1;
}__attribute__((packed));

struct binkp_command_frame {
    struct binkp_header header;
    uint8_t command_id;
    char data[];
    
}__attribute__((packed));