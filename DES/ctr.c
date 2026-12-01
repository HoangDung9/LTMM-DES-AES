#include "des.h"

// Ham ma hoa CTR
void des_ctr_encrypt(uint8_t input[], size_t length,
                     uint64_t key, uint64_t counter,
                     uint8_t output[]){
    uint64_t keystream;
    uint8_t block[8];
    for (size_t i = 0; i < length; ){
        keystream = des_encrypt(counter, key);
        uint64_to_bytes(keystream, block);

        size_t j = 0;
        while (j < 8 && i < length){
            output[i] = input[i] ^ block[j];
            i++;
            j++; }

        counter++;
    }
}
// Ham giai ma CTR
void des_ctr_decrypt(uint8_t input[], size_t length,
                     uint64_t key, uint64_t counter,
                     uint8_t output[]){
    uint64_t keystream;
    uint8_t block[8];
    for (size_t i = 0; i < length; ){
        keystream = des_encrypt(counter, key);
        uint64_to_bytes(keystream, block);
        size_t j = 0;
        while (j < 8 && i < length){
            output[i] = input[i] ^ block[j];
            i++;
            j++; }

        counter++;
    }
}