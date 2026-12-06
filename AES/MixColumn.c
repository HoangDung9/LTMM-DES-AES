#include "aes.h"

// Ham nhan trong GF(2^8)
uint8_t multiply(uint8_t a, uint8_t b){
    uint8_t result = 0;
    for (int i = 0; i < 8; i++){
        if (b & 1){
            result = result ^ a; }
        if (a & 0x80){
            a = (a << 1) ^ 0x1B; }
        else{
            a = a << 1; }
        b = b >> 1;}
    return result;
}
