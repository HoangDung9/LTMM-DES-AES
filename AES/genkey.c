#include "aes.h"
#include "aes_tables.h"

// Ham dich vong trai 1 byte
void RotWord(uint8_t word[4]){
    uint8_t temp = word[0];
    word[0] = word[1];
    word[1] = word[2];
    word[2] = word[3];
    word[3] = temp;
}
// Ham thay the tung byte cua word
void SubWord(uint8_t word[4]){
    for (int i = 0; i < 4; i++){
        word[i] = S_box[word[i]]; }
}
// Ham sinh khoa con
void gen_subkey(uint8_t key[16], uint8_t k[11][16]){
    uint8_t temp[4];
    // Khoa vong 0 la khoa ban dau
    for (int i = 0; i < 16; i++){
        k[0][i] = key[i]; }
    for (int round = 1; round <= 10; round++){
        for (int i = 0; i < 4; i++){
            temp[i] = k[round - 1][12 + i]; }
        RotWord(temp);
        SubWord(temp);
        temp[0] = temp[0] ^ Rcon[round - 1];
        for (int i = 0; i < 4; i++){
            k[round][i] = k[round - 1][i] ^ temp[i];
        }
        for (int i = 4; i < 16; i++){
            k[round][i] = k[round - 1][i] ^
                          k[round][i - 4]; }
    }
}
