#include "aes.h"

// Ham in trang thai
static void print_state(uint8_t state[16]){
    for (int i = 0; i < 16; i++){
        printf("%02X", (unsigned int)state[i]); }
    printf("\n");
}
// Ham ma hoa AES-128
void aes_encrypt(uint8_t plaintext[16], uint8_t key[16], uint8_t ciphertext[16]){
    uint8_t state[16];
    uint8_t k[11][16];
    // Sao chep plaintext vao state
    for (int i = 0; i < 16; i++){
        state[i] = plaintext[i];
    }
    // Sinh khoa con
    gen_subkey(key, k);
    // In cac khoa vong
    printf("\nCAC KHOA VONG AES:\n");
    for (int round = 0; round <= 10; round++){
        printf("K[%02d]: ", round);
        print_state(k[round]);
    }

    printf("\nQUA TRINH MA HOA:\n");
    printf("Plaintext: ");
    print_state(state);
    // Cong khoa vong ban dau
    AddRoundKey_function(state, k[0]);
    printf("AddRoundKey 0: ");
    print_state(state);

    // Thuc hien 9 vong ma hoa
    for (int round = 1; round <= 9; round++){
        printf("\nRound %d:\n", round);

        ByteSub_function(state);
        printf("ByteSub:     ");
        print_state(state);
        ShiftRow_function(state);
        printf("ShiftRow:    ");
        print_state(state);
        MixColumn_function(state);
        printf("MixColumn:   ");
        print_state(state);
        AddRoundKey_function(state, k[round]);
        printf("AddRoundKey: ");
        print_state(state); }

    printf("\nRound 10:\n");
    ByteSub_function(state);
    printf("ByteSub:     ");
    print_state(state);
    ShiftRow_function(state);
    printf("ShiftRow:    ");
    print_state(state);
    AddRoundKey_function(state, k[10]);
    printf("AddRoundKey: ");
    print_state(state);

    // Sao chep ket qua vao ciphertext
    for (int i = 0; i < 16; i++){
        ciphertext[i] = state[i];
    }
}
// Ham giai ma AES-128
void aes_decrypt(uint8_t ciphertext[16], uint8_t key[16], uint8_t plaintext[16]){
    uint8_t state[16];
    uint8_t k[11][16];
    // Sao chep ciphertext vao state
    for (int i = 0; i < 16; i++){
        state[i] = ciphertext[i];
    }
    // Sinh khoa con
    gen_subkey(key, k);
    printf("\nQUA TRINH GIAI MA:\n");
    printf("Ciphertext: ");
    print_state(state);
    // Cong khoa vong thu 10
    AddRoundKey_function(state, k[10]);
    printf("AddRoundKey 10: ");
    print_state(state);
    // Thuc hien 9 vong giai ma
    for (int round = 9; round >= 1; round--){
        printf("\nRound %d:\n", round);

        Inv_ShiftRow_function(state);
        printf("Inv_ShiftRow:  ");
        print_state(state);

        Inv_ByteSub_function(state);
        printf("Inv_ByteSub:   ");
        print_state(state);

        AddRoundKey_function(state, k[round]);
        printf("AddRoundKey:   ");
        print_state(state);

        Inv_MixColumn_function(state);
        printf("Inv_MixColumn: ");
        print_state(state);
    }

    // Vong giai ma cuoi cung
    printf("\nRound 0:\n");

    Inv_ShiftRow_function(state);
    printf("Inv_ShiftRow: ");
    print_state(state);

    Inv_ByteSub_function(state);
    printf("Inv_ByteSub:  ");
    print_state(state);

    AddRoundKey_function(state, k[0]);
    printf("AddRoundKey:  ");
    print_state(state);

    // Sao chep ket qua vao plaintext
    for (int i = 0; i < 16; i++){
        plaintext[i] = state[i];
    }
}