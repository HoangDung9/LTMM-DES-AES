#include "des.h"
#include <inttypes.h>

// Ham in 64 bit nhi phan
void print_binary64(uint64_t value){
    for (int i = 63; i >= 0; i--) {
        printf("%d", (int)((value >> i) & 1)); }
    printf("\n"); }

uint64_t Nhap_plaintext() {
    uint64_t plaintext = 0;
    printf("Nhap plaintext (hex): ");
    scanf("%" SCNx64, &plaintext);
    return plaintext; }

uint64_t Nhap_key() {
    uint64_t key = 0;
    printf("Nhap key (hex): ");
    scanf("%" SCNx64, &key);
    return key; }

// Ham nhap IV
uint64_t Nhap_IV() {
    uint64_t IV = 0;
    printf("Nhap IV (hex): ");
    scanf("%" SCNx64, &IV);
    return IV; }

// Ham nhap counter
uint64_t Nhap_counter() {
    uint64_t counter = 0;
    printf("Nhap counter (hex): ");
    scanf("%" SCNx64, &counter);
    return counter; }

// Ham nhap chuoi text
size_t Nhap_text(uint8_t text[], size_t capacity){
    size_t length = 0;
    int c;
    int overflow = 0;
    printf("Nhap chuoi text: ");

    while ((c = getchar()) != '\n' && c != EOF){
        if (length < capacity){
            text[length] = (uint8_t)c;
            length++; }
        else{
            overflow = 1; }
    }

    if (overflow){
        return (size_t)-1; }

    return length; }

// Ham in chuoi duoi dang hex
void print_hex(uint8_t input[], size_t length){
    for (size_t i = 0; i < length; i++){
        printf("%02X", (unsigned int)input[i]); }
    printf("\n"); }

// Ham in chuoi text
void print_text(uint8_t input[], size_t length){
    for (size_t i = 0; i < length; i++){
        printf("%c", input[i]); }
    printf("\n"); }

int main() {
    uint64_t plaintext;
    uint64_t key;
    uint64_t k[16];

    plaintext = Nhap_plaintext();
    key = Nhap_key();
    gen_subkey(key, k);
    uint64_t IP_output = IP_function(plaintext);
    printf("IP output binary: ");
    print_binary64(IP_output);
    printf("\n");

    // Di qua 16 vong Feistel
    uint64_t round_output = round_16(IP_output, k);
    printf("Round 16 output binary: ");
    print_binary64(round_output);
    printf("\n");
    uint64_t ciphertext = IP_inverse_function(round_output);
    printf("Ciphertext: %016" PRIX64 "\n", ciphertext);
    printf("Ciphertext in binary: ");
    print_binary64(ciphertext);

    // Giai ma DES
    uint64_t decrypted = des_decrypt(ciphertext, key);
    printf("\nDecrypted: %016" PRIX64 "\n", decrypted);
    printf("Decrypted in binary: ");
    print_binary64(decrypted);

    // Nhap CBC va CTR
    uint8_t text[4096];
    uint8_t CBC_ciphertext[4104];
    uint8_t CBC_decrypted[4104];
    uint8_t CTR_ciphertext[4096];
    uint8_t CTR_decrypted[4096];

    size_t length;
    size_t CBC_length;
    size_t CBC_decrypted_length;
    uint64_t IV;
    uint64_t counter;

    int c;
    while ((c = getchar()) != '\n' && c != EOF){
    }
    length = Nhap_text(text, sizeof(text));

    if (length == (size_t)-1){
        printf("Chuoi text qua dai\n");
        return 1; }

    IV = Nhap_IV();
    counter = Nhap_counter();

    printf("Plaintext: ");
    print_text(text, length);
    printf("Plaintext length: %zu byte\n", length);

    // Ma hoa CBC
    CBC_length = des_cbc_encrypt(text, length, key,
                                 IV, CBC_ciphertext);

    if (CBC_length == (size_t)-1){
        return 1; }

    printf("Ciphertext: ");
    print_hex(CBC_ciphertext, CBC_length);
    printf("Ciphertext length: %zu byte\n", CBC_length);

    // Giai ma CBC
    CBC_decrypted_length = des_cbc_decrypt(CBC_ciphertext,
                           CBC_length, key, IV, CBC_decrypted);

    if (CBC_decrypted_length == (size_t)-1){
        return 1; }

    printf("Decrypted: ");
    print_text(CBC_decrypted, CBC_decrypted_length);
    printf("Decrypted length: %zu byte\n", CBC_decrypted_length);

    // Ma hoa CTR
    des_ctr_encrypt(text, length, key, counter, CTR_ciphertext);
    printf("Ciphertext: ");
    print_hex(CTR_ciphertext, length);
    printf("Ciphertext length: %zu byte\n", length);

    // Giai ma CTR
    des_ctr_decrypt(CTR_ciphertext, length, key,
                    counter, CTR_decrypted);
    printf("Decrypted: ");
    print_text(CTR_decrypted, length);
    printf("Decrypted length: %zu byte\n", length);

    return 0;
}