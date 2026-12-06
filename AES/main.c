#include "aes.h"
#include <string.h>
#include <ctype.h>

// Ham nhap du lieu 128 bit
int Nhap_hex(uint8_t data[16]){
    char input[128];
    unsigned int value;
    if (fgets(input, sizeof(input), stdin) == NULL){
        return 0; }

    input[strcspn(input, "\r\n")] = '\0';

    if (strlen(input) != 32){
        return 0; }
    // Kiem tra ky tu Hex
    for (int i = 0; i < 32; i++){
        if (!isxdigit((unsigned char)input[i])){
            return 0; }
     }
    // Chuyen 32 ky tu Hex thanh 16 byte
    for (int i = 0; i < 16; i++){
        sscanf(input + 2*i, "%2x", &value);
        data[i] = (uint8_t)value; }
    return 1;
}

void print_hex(uint8_t data[16]){
    for (int i = 0; i < 16; i++){
        printf("%02X", (unsigned int)data[i]); }
    printf("\n");
}

int main(){
    uint8_t plaintext[16];
    uint8_t key[16];
    uint8_t ciphertext[16];
    uint8_t decrypted[16];
    printf("Nhap plaintext : ");
    if (!Nhap_hex(plaintext)){
        printf("Plaintext khong hop le!\n");
        return 1; }

    printf("Nhap key : ");
    if (!Nhap_hex(key)){
        printf("Key khong hop le!\n");
        return 1; }

    // Ma hoa AES
    aes_encrypt(plaintext, key, ciphertext);
    // Giai ma AES
    aes_decrypt(ciphertext, key, decrypted);
    printf("\nKET QUA AES-128:\n");

    printf("Plaintext:  ");
    print_hex(plaintext);

    printf("Key:        ");
    print_hex(key);

    printf("Ciphertext: ");
    print_hex(ciphertext);

    printf("Decrypted:  ");
    print_hex(decrypted);

    return 0;
}