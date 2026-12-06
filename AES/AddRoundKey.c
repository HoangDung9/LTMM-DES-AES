#include "aes.h"

// Ham cong khoa vong
void AddRoundKey_function(uint8_t state[16], uint8_t key[16]){
    for (int i = 0; i < 16; i++){
        state[i] = state[i] ^ key[i]; }
}
