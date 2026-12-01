#ifndef DES_H
#define DES_H
#include <stdio.h>
#include <stdint.h>

uint64_t IP_function(uint64_t plaintext);
uint64_t IP_inverse_function(uint64_t input);

// Ham vong F
uint32_t P_function(uint32_t input);
uint64_t E_function(uint32_t input);
uint32_t f_function(uint32_t R, uint64_t ki);

// Ham sinh khoa con
uint64_t PC1_function(uint64_t key);
uint64_t PC2_function(uint64_t input);
uint64_t left_shift(uint64_t input, int s);
void gen_subkey(uint64_t key, uint64_t k[16]);

// Ham thuc hien 16 vong Feistel
uint64_t round_16(uint64_t input, uint64_t k[16]);

// Ham ma hoa va giai ma DES
uint64_t des_encrypt(uint64_t plaintext, uint64_t key);
uint64_t des_decrypt(uint64_t ciphertext, uint64_t key);

// Ham chuyen doi du lieu
uint64_t bytes_to_uint64(uint8_t input[8]);
void uint64_to_bytes(uint64_t input, uint8_t output[8]);

// Ham ma hoa va giai ma CBC
size_t des_cbc_encrypt(uint8_t input[], size_t length,
                       uint64_t key, uint64_t IV,
                       uint8_t output[]);

size_t des_cbc_decrypt(uint8_t input[], size_t length,
                       uint64_t key, uint64_t IV,
                       uint8_t output[]);

// Ham ma hoa va giai ma CTR
void des_ctr_encrypt(uint8_t input[], size_t length,
                     uint64_t key, uint64_t counter,
                     uint8_t output[]);

void des_ctr_decrypt(uint8_t input[], size_t length,
                     uint64_t key, uint64_t counter,
                     uint8_t output[]);
#endif