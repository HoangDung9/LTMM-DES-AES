#ifndef AES_H
#define AES_H
#include <stdio.h>
#include <stdint.h>

// Ham bien doi AES
void ByteSub_function(uint8_t state[16]);
void ShiftRow_function(uint8_t state[16]);
void MixColumn_function(uint8_t state[16]);
void AddRoundKey_function(uint8_t state[16], uint8_t key[16]);

// Ham bien doi nghich dao
void Inv_ByteSub_function(uint8_t state[16]);
void Inv_ShiftRow_function(uint8_t state[16]);
void Inv_MixColumn_function(uint8_t state[16]);

// Ham nhan trong GF(2^8)
uint8_t multiply(uint8_t a, uint8_t b);

// Ham sinh khoa con
void RotWord(uint8_t word[4]);
void SubWord(uint8_t word[4]);
void gen_subkey(uint8_t key[16], uint8_t k[11][16]);

// Ham ma hoa va giai ma
void aes_encrypt(uint8_t plaintext[16], uint8_t key[16], uint8_t ciphertext[16]);
void aes_decrypt(uint8_t ciphertext[16], uint8_t key[16], uint8_t plaintext[16]);
#endif