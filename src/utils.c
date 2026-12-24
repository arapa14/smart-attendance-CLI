#include <stdio.h>
#include <string.h>
#include "utils.h"

/* membaca input bilangan bulat (int) 
dari pengguna secara aman, lengkap dengan validasi 
agar program tidak eror atau terjebak infinite loop 
jika pengguna salah mengetik huruf/simbol */
int bacaInteger(const char *prompt) {
    char buffer[64];
    int nilai;

    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return -1;
        }
        if (sscanf(buffer, "%d", &nilai) == 1) {
            return nilai;
        }
        printf("[!] Input tidak valid. Harap masukkan angka. \n");
    }
} 

/* membaca input teks (string) dari pengguna secara aman, 
memastikan teks tidak kosong, membuang karakter Enter (\n), 
dan membersihkan sisa karakter jika pengguna mengetik 
melebihi kapasitas buffer. */
void bacaString(const char *prompt, char *tujuan, size_t ukuran) {
    while (1) {
        printf("%s", prompt);
        if (fgets(tujuan, (int)ukuran, stdin) == NULL) {
            tujuan[0] = '\0';
            return;
        }

        size_t panjang = strlen(tujuan);
        if (panjang > 0 && tujuan[panjang - 1] == '\n') {
            tujuan[panjang - 1] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // Bersihkan sisa karakter di buffer
            }
        }

        if (strlen(tujuan) > 0) {
            return;
        }

        printf("[!] Input tidak boleh kosong. \n");
    }
}

// menjeda program sementara (pause) sampai pengguna menekan tombol Enter
void tungguEnter(void) {
    char buffer[16];
    printf("\nTekan [Enter] untuk melanjutkan...");
    fgets(buffer, sizeof(buffer), stdin);
}