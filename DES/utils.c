#include "des.h"

// Ham chuyen 8 byte thanh khoi 64 bit
uint64_t bytes_to_uint64(uint8_t input[8]){
    uint64_t result = 0;
    for (int i = 0; i < 8; i++){
        result = (result << 8) | input[i]; }
    return result; }

// Ham chuyen khoi 64 bit thanh 8 byte
void uint64_to_bytes(uint64_t input, uint8_t output[8]){
    for (int i = 0; i < 8; i++){
        output[i] = (input >> (56 - 8 * i)) & 0xFF; }
}
