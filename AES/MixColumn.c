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
// Ham tron cot
void MixColumn_function(uint8_t state[16]){
    uint8_t a0, a1, a2, a3;
    for (int i = 0; i < 16; i += 4){
        a0 = state[i];
        a1 = state[i + 1];
        a2 = state[i + 2];
        a3 = state[i + 3];
        state[i] = multiply(a0, 0x02) ^ multiply(a1, 0x03) ^ a2 ^ a3;
        state[i + 1] = a0 ^ multiply(a1, 0x02) ^ multiply(a2, 0x03) ^ a3;
        state[i + 2] = a0 ^ a1 ^ multiply(a2, 0x02) ^ multiply(a3, 0x03);
        state[i + 3] = multiply(a0, 0x03) ^ a1 ^ a2 ^ multiply(a3, 0x02); }
}
// Ham tron cot nghich dao
void Inv_MixColumn_function(uint8_t state[16]){
    uint8_t a0, a1, a2, a3;
    for (int i = 0; i < 16; i += 4){
        a0 = state[i];
        a1 = state[i + 1];
        a2 = state[i + 2];
        a3 = state[i + 3];
        state[i] = multiply(a0, 0x0E) ^ multiply(a1, 0x0B) ^ multiply(a2, 0x0D) ^ multiply(a3, 0x09);
        state[i + 1] = multiply(a0, 0x09) ^ multiply(a1, 0x0E) ^ multiply(a2, 0x0B) ^ multiply(a3, 0x0D);
        state[i + 2] = multiply(a0, 0x0D) ^ multiply(a1, 0x09) ^ multiply(a2, 0x0E) ^ multiply(a3, 0x0B);
        state[i + 3] = multiply(a0, 0x0B) ^ multiply(a1, 0x0D) ^ multiply(a2, 0x09) ^ multiply(a3, 0x0E); }
}