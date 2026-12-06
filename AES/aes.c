#include "aes.h"

// Ham ma hoa AES-128
void aes_encrypt(uint8_t plaintext[16], uint8_t key[16], uint8_t ciphertext[16]){
    uint8_t state[16];
    uint8_t k[11][16];

    for (int i = 0; i < 16; i++){
        state[i] = plaintext[i]; }

    gen_subkey(key, k);
    AddRoundKey_function(state, k[0]);
    // 9 vong ma hoa
    for (int round = 1; round <= 9; round++){
        ByteSub_function(state);
        ShiftRow_function(state);
        MixColumn_function(state);
        AddRoundKey_function(state, k[round]); }

    // Vong ma hoa cuoi cung
    ByteSub_function(state);
    ShiftRow_function(state);
    AddRoundKey_function(state, k[10]);
    for (int i = 0; i < 16; i++){
        ciphertext[i] = state[i]; }
}

// Ham giai ma AES-128
void aes_decrypt(uint8_t ciphertext[16], uint8_t key[16], uint8_t plaintext[16]){
    uint8_t state[16];
    uint8_t k[11][16];

    for (int i = 0; i < 16; i++){
        state[i] = ciphertext[i]; }
    // Sinh khoa con
    gen_subkey(key, k);

    AddRoundKey_function(state, k[10]);
    // 9 vong giai ma
    for (int round = 9; round >= 1; round--){
        Inv_ShiftRow_function(state);
        Inv_ByteSub_function(state);
        AddRoundKey_function(state, k[round]);
        Inv_MixColumn_function(state); }

    // Vong giai ma cuoi cung
    Inv_ShiftRow_function(state);
    Inv_ByteSub_function(state);
    AddRoundKey_function(state, k[0]);
    
    for (int i = 0; i < 16; i++){
        plaintext[i] = state[i]; }
}