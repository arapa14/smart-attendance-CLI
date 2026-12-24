#include <stdio.h>
#include "config.h"
#include "menu.h"
#include "presensi.h"
#include "utils.h"

int main(void) {
    Mahasiswa daftarMahasiswa[MAX_MAHASISWA];
    int jumlahMahasiswa = 0;
    int totalPertemuan = DEFAULT_PERTEMUAN;
    int pilihan;

    inisialisasiDataAwal(daftarMahasiswa, &jumlahMahasiswa);

    do {
        printf("\n==============================================\n");
        printf("   SISTEM PRESENSI KELAS (SMART ATTENDANCE)\n");
        printf("==============================================\n");
        printf("1. Absen Mahasiswa (Simulasi Tap Kartu RFID)\n");
        printf("2. Login Dosen\n");
        printf("0. Keluar Program\n");
        printf("----------------------------------------------\n");

        pilihan = bacaInteger("Pilih menu: ");

        switch (pilihan) {
            case 1:
                menuAbsenMahasiswa(daftarMahasiswa, jumlahMahasiswa, totalPertemuan);
                break;
            case 2:
                if (autentikasiDosen()) {
                    menuDosen(daftarMahasiswa, &jumlahMahasiswa, &totalPertemuan);
                }
                break;
            case 0:
                printf("Terima kasih. Program dihentikan.\n");
                break;
            default:
                printf("[!] Pilihan tidak valid. Silakan coba lagi.\n");
                break;
        }
    } while (pilihan != 0);

    return 0;
}