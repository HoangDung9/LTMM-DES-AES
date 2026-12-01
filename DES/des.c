#include "des.h"

// Ham thuc hien 16 vong Feistel
uint64_t round_16(uint64_t input, uint64_t k[16]){
    uint32_t L = (input >> 32) & 0xFFFFFFFF;
    uint32_t R = input & 0xFFFFFFFF;
    for (int i = 0; i < 16; i++){
        uint32_t tmp = R;
        R = L ^ f_function(R, k[i]);
        L = tmp; }

    return ((uint64_t)R << 32) | L; }

// Ham ma hoa DES
uint64_t des_encrypt(uint64_t plaintext, uint64_t key) {
    uint64_t k[16];
    gen_subkey(key, k);
    uint64_t IP_output = IP_function(plaintext);
    uint64_t round_output = round_16(IP_output, k);
    uint64_t ciphertext = IP_inverse_function(round_output);
    return ciphertext; }

// Ham giai ma DES
uint64_t des_decrypt(uint64_t ciphertext, uint64_t key) {
    uint64_t k[16];
    uint64_t k_inv[16];

    gen_subkey(key, k);
    // Dao nguoc thu tu 16 khoa con
    for (int i = 0; i < 16; i++){
        k_inv[i] = k[15 - i]; }
    uint64_t IP_output = IP_function(ciphertext);
    uint64_t round_output = round_16(IP_output, k_inv);
    uint64_t plaintext = IP_inverse_function(round_output);

    return plaintext;
}