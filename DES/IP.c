#include "des.h"
#include "des_tables.h"

// Ham hoan vi IP
uint64_t IP_function(uint64_t plaintext){
    uint64_t result = 0;
    for (int i = 0; i < 64; i++){
        uint64_t bit = (plaintext >> (64 - IP[i])) & 1;
        result = (result << 1) | bit; }
    return result;
}

