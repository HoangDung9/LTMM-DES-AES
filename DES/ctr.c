#include "des.h"

// Ham ma hoa CBC
size_t des_cbc_encrypt(uint8_t input[], size_t length,
                       uint64_t key, uint64_t IV,
                       uint8_t output[]){
    uint8_t block[8];
    uint64_t previous = IV;
    uint64_t plaintext;
    uint64_t ciphertext;
    // Tinh so byte can dem
    size_t padding = 8 - length % 8;

    if (length > SIZE_MAX - padding){
        return (size_t)-1; }
    size_t total = length + padding;
    for (size_t i = 0; i < total; i += 8){
        for (int j = 0; j < 8; j++){
            if (i + j < length){
                block[j] = input[i + j]; }
            else{
                block[j] = (uint8_t)padding; }
        }
        plaintext = bytes_to_uint64(block);
        plaintext = plaintext ^ previous;
        ciphertext = des_encrypt(plaintext, key);

        uint64_to_bytes(ciphertext, output + i);
        previous = ciphertext;
    }
    return total; }

// Ham giai ma CBC
size_t des_cbc_decrypt(uint8_t input[], size_t length,
                       uint64_t key, uint64_t IV,
                       uint8_t output[]){
    uint64_t previous = IV;
    uint64_t ciphertext;
    uint64_t plaintext;
    if (length == 0 || length % 8 != 0){
        return (size_t)-1; }
    for (size_t i = 0; i < length; i += 8){
        ciphertext = bytes_to_uint64(input + i);
        plaintext = des_decrypt(ciphertext, key);
        plaintext = plaintext ^ previous;
        uint64_to_bytes(plaintext, output + i);
        previous = ciphertext;
    }
    // Kiem tra va loai bo cac byte dem
    uint8_t padding = output[length - 1];
    if (padding == 0 || padding > 8){
        return (size_t)-1; }
    for (int i = 0; i < padding; i++){
        if (output[length - 1 - i] != padding){
            return (size_t)-1; }
    }
    return length - padding; }
