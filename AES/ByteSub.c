#include "aes.h"
#include "aes_tables.h"

// Ham thay the byte
void ByteSub_function(uint8_t state[16]){
    for (int i = 0; i < 16; i++){
        state[i] = S_box[state[i]]; }
}
// Ham thay the byte nghich dao
void Inv_ByteSub_function(uint8_t state[16]){
    for (int i = 0; i < 16; i++){
        state[i] = Inv_S_box[state[i]];  }
}
