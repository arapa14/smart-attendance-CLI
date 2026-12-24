#include <stdio.h>
#include <string.h>
#include "menu.h"
#include "presensi.h"
#include "utils.h"

/* ======================== MODE MAHASISWA (SIMULASI IOT) ======================== */

void menuAbsenMahasiswa(Mahasiswa daftar[], int jumlahMahasiswa, int totalPertemuan) {
    char nimInput[MAX_NIM];

    printf("\n--- MODE PRESENSI MAHASISWA (SIMULASI SENSOR RFID) ---\n");
    if (jumlahMahasiswa == 0) {
        printf("[!] Belum ada data mahasiswa terdaftar di sistem.\n");
        tungguEnter();
        return;
    }

    bacaString("Tempelkan Kartu / Masukkan NIM (ketik 0 untuk batal): ", nimInput, sizeof(nimInput));
    if (strcmp(nimInput, "0") == 0) {
        return;
    }

    int idx = cariMahasiswaByNIM(daftar, jumlahMahasiswa, nimInput);
    if (idx == -1) {
        printf("[GAGAL] ID/NIM '%s' tidak dikenali oleh sistem.\n", nimInput);
        tungguEnter();
        return;
    }

    if (daftar[idx].jumlahHadir >= totalPertemuan) {
        printf("[INFO] Kehadiran %s sudah mencapai batas maksimal (%d/%d pertemuan).\n",
               daftar[idx].nama, daftar[idx].jumlahHadir, totalPertemuan);
        tungguEnter();
        return;
    }

    daftar[idx].jumlahHadir++;
    double persen = hitungPersentase(daftar[idx].jumlahHadir, totalPertemuan);

    printf("\n[SUKSES] Presensi berhasil dicatat!\n");
    printf("Nama               : %s\n", daftar[idx].nama);
    printf("NIM                : %s\n", daftar[idx].nim);
    printf("Total Kehadiran    : %d / %d pertemuan (%.2f%%)\n",
           daftar[idx].jumlahHadir, totalPertemuan, persen);
    tungguEnter();
}

/* ======================== MODE DOSEN: CRUD MAHASISWA ======================== */

static void tambahMahasiswa(Mahasiswa daftar[], int *jumlahMahasiswa) {
    printf("\n--- TAMBAH DATA MAHASISWA ---\n");
    if (*jumlahMahasiswa >= MAX_MAHASISWA) {
        printf("[!] Kapasitas kelas sudah penuh (maksimal %d mahasiswa).\n", MAX_MAHASISWA);
        tungguEnter();
        return;
    }

    Mahasiswa baru;
    bacaString("Masukkan NIM / ID Kartu : ", baru.nim, sizeof(baru.nim));

    if (cariMahasiswaByNIM(daftar, *jumlahMahasiswa, baru.nim) != -1) {
        printf("[!] NIM '%s' sudah terdaftar di sistem.\n", baru.nim);
        tungguEnter();
        return;
    }

    bacaString("Masukkan Nama Lengkap   : ", baru.nama, sizeof(baru.nama));
    baru.jumlahHadir = 0;

    daftar[*jumlahMahasiswa] = baru;
    (*jumlahMahasiswa)++;

    printf("[SUKSES] Mahasiswa %s (%s) berhasil ditambahkan.\n", baru.nama, baru.nim);
    tungguEnter();
}

static void lihatDaftarMahasiswa(const Mahasiswa daftar[], int jumlahMahasiswa) {
    printf("\n--- DAFTAR MAHASISWA TERDAFTAR (%d / %d) ---\n", jumlahMahasiswa, MAX_MAHASISWA);
    if (jumlahMahasiswa == 0) {
        printf("Belum ada data mahasiswa yang tercatat.\n");
        tungguEnter();
        return;
    }

    printf("%-4s | %-15s | %-28s | %-8s\n", "No", "NIM", "Nama Mahasiswa", "Hadir");
    printf("-----------------------------------------------------------------\n");
    for (int i = 0; i < jumlahMahasiswa; i++) {
        printf("%-4d | %-15s | %-28.28s | %d\n",
               i + 1, daftar[i].nim, daftar[i].nama, daftar[i].jumlahHadir);
    }
    tungguEnter();
}

static void ubahMahasiswa(Mahasiswa daftar[], int jumlahMahasiswa, int totalPertemuan) {
    printf("\n--- UBAH DATA MAHASISWA ---\n");
    if (jumlahMahasiswa == 0) {
        printf("[!] Belum ada data mahasiswa.\n");
        tungguEnter();
        return;
    }

    char nimTarget[MAX_NIM];
    bacaString("Masukkan NIM mahasiswa yang akan diubah (0 untuk batal): ", nimTarget, sizeof(nimTarget));
    if (strcmp(nimTarget, "0") == 0) {
        return;
    }

    int idx = cariMahasiswaByNIM(daftar, jumlahMahasiswa, nimTarget);
    if (idx == -1) {
        printf("[!] NIM '%s' tidak ditemukan.\n", nimTarget);
        tungguEnter();
        return;
    }

    printf("\nData saat ini:\n");
    printf("NIM   : %s\n", daftar[idx].nim);
    printf("Nama  : %s\n", daftar[idx].nama);
    printf("Hadir : %d / %d\n\n", daftar[idx].jumlahHadir, totalPertemuan);

    printf("1. Ubah Nama\n");
    printf("2. Ubah Jumlah Kehadiran\n");
    printf("0. Batal\n");
    int opsi = bacaInteger("Pilih data yang diubah: ");

    if (opsi == 1) {
        bacaString("Masukkan Nama Baru: ", daftar[idx].nama, sizeof(daftar[idx].nama));
        printf("[SUKSES] Nama mahasiswa berhasil diperbarui.\n");
    } else if (opsi == 2) {
        int hadirBaru = bacaInteger("Masukkan Jumlah Kehadiran Baru: ");
        if (hadirBaru < 0 || hadirBaru > totalPertemuan) {
            printf("[!] Gagal: Kehadiran harus antara 0 sampai %d.\n", totalPertemuan);
        } else {
            daftar[idx].jumlahHadir = hadirBaru;
            printf("[SUKSES] Jumlah kehadiran berhasil diperbarui.\n");
        }
    } else if (opsi == 0) {
        return;
    } else {
        printf("[!] Pilihan tidak valid.\n");
    }

    tungguEnter();
}

static void hapusMahasiswa(Mahasiswa daftar[], int *jumlahMahasiswa) {
    printf("\n--- HAPUS DATA MAHASISWA ---\n");
    if (*jumlahMahasiswa == 0) {
        printf("[!] Belum ada data mahasiswa.\n");
        tungguEnter();
        return;
    }

    char nimTarget[MAX_NIM];
    bacaString("Masukkan NIM mahasiswa yang akan dihapus (0 untuk batal): ", nimTarget, sizeof(nimTarget));
    if (strcmp(nimTarget, "0") == 0) {
        return;
    }

    int idx = cariMahasiswaByNIM(daftar, *jumlahMahasiswa, nimTarget);
    if (idx == -1) {
        printf("[!] NIM '%s' tidak ditemukan.\n", nimTarget);
        tungguEnter();
        return;
    }

    printf("Yakin ingin menghapus %s (%s)?\n", daftar[idx].nama, daftar[idx].nim);
    char konfirmasi[8];
    bacaString("Ketik 'y' untuk ya, lainnya untuk batal: ", konfirmasi, sizeof(konfirmasi));

    if (strcmp(konfirmasi, "y") == 0 || strcmp(konfirmasi, "Y") == 0) {
        hapusMahasiswaByIndex(daftar, jumlahMahasiswa, idx);
        printf("[SUKSES] Data mahasiswa berhasil dihapus.\n");
    } else {
        printf("[INFO] Penghapusan dibatalkan.\n");
    }

    tungguEnter();
}

static void menuKelolaMahasiswa(Mahasiswa daftar[], int *jumlahMahasiswa, int totalPertemuan) {
    int pilihan;

    do {
        printf("\n=== KELOLA DATA MAHASISWA (CRUD) ===\n");
        printf("1. Tambah Mahasiswa\n");
        printf("2. Lihat Daftar Mahasiswa\n");
        printf("3. Ubah Data Mahasiswa\n");
        printf("4. Hapus Mahasiswa\n");
        printf("0. Kembali ke Panel Dosen\n");

        pilihan = bacaInteger("Pilih menu: ");

        switch (pilihan) {
            case 1:
                tambahMahasiswa(daftar, jumlahMahasiswa);
                break;
            case 2:
                lihatDaftarMahasiswa(daftar, *jumlahMahasiswa);
                break;
            case 3:
                ubahMahasiswa(daftar, *jumlahMahasiswa, totalPertemuan);
                break;
            case 4:
                hapusMahasiswa(daftar, jumlahMahasiswa);
                break;
            case 0:
                break;
            default:
                printf("[!] Pilihan tidak tersedia.\n");
                tungguEnter();
                break;
        }
    } while (pilihan != 0);
}

/* ======================== MODE DOSEN: LAINNYA ======================== */

int autentikasiDosen(void) {
    char passwordInput[64];

    printf("\n--- LOGIN DOSEN ---\n");
    for (int percobaan = 1; percobaan <= MAX_PERCOBAAN_LOGIN; percobaan++) {
        bacaString("Masukkan Password Dosen: ", passwordInput, sizeof(passwordInput));
        if (strcmp(passwordInput, PASSWORD_DOSEN) == 0) {
            printf("[SUKSES] Login berhasil.\n");
            tungguEnter();
            return 1;
        }
        printf("[!] Password salah (%d/%d).\n", percobaan, MAX_PERCOBAAN_LOGIN);
    }

    printf("[DITOLAK] Terlalu banyak percobaan gagal. Kembali ke menu utama.\n");
    tungguEnter();
    return 0;
}

static void lihatRekapDanKelayakan(const Mahasiswa daftar[], int jumlahMahasiswa, int totalPertemuan) {
    printf("\n================================================================================\n");
    printf("   REKAPITULASI PRESENSI & STATUS KELAYAKAN UJIAN (SYARAT MINIMAL %d%%)\n", MIN_PERSEN_UJIAN);
    printf("   Total Pertemuan Aktif: %d Pertemuan\n", totalPertemuan);
    printf("================================================================================\n");

    if (jumlahMahasiswa == 0) {
        printf("Belum ada data mahasiswa yang tercatat.\n");
        tungguEnter();
        return;
    }

    printf("%-4s | %-12s | %-24s | %-7s | %-8s | %-12s\n",
           "No", "NIM", "Nama Mahasiswa", "Hadir", "Persen", "Status Ujian");
    printf("--------------------------------------------------------------------------------\n");

    int totalLayak = 0;
    int totalTidakLayak = 0;

    for (int i = 0; i < jumlahMahasiswa; i++) {
        double persen = hitungPersentase(daftar[i].jumlahHadir, totalPertemuan);
        int layak = cekKelayakanUjian(daftar[i].jumlahHadir, totalPertemuan);

        if (layak) {
            totalLayak++;
        } else {
            totalTidakLayak++;
        }

        printf("%-4d | %-12s | %-24.24s | %2d / %-2d | %6.2f%%  | %-12s\n",
               i + 1,
               daftar[i].nim,
               daftar[i].nama,
               daftar[i].jumlahHadir,
               totalPertemuan,
               persen,
               layak ? "LAYAK" : "TIDAK LAYAK");
    }

    printf("--------------------------------------------------------------------------------\n");
    printf("Ringkasan -> Layak Ujian: %d mahasiswa | Tidak Layak: %d mahasiswa\n",
           totalLayak, totalTidakLayak);
    printf("================================================================================\n");
    tungguEnter();
}

static void aturTotalPertemuan(const Mahasiswa daftar[], int jumlahMahasiswa, int *totalPertemuan) {
    int maxHadirSaatIni = 1;
    for (int i = 0; i < jumlahMahasiswa; i++) {
        if (daftar[i].jumlahHadir > maxHadirSaatIni) {
            maxHadirSaatIni = daftar[i].jumlahHadir;
        }
    }

    printf("\n--- PENGATURAN TOTAL PERTEMUAN ---\n");
    printf("Total pertemuan saat ini: %d\n", *totalPertemuan);

    int pertemuanBaru = bacaInteger("Masukkan jumlah total pertemuan baru: ");
    if (pertemuanBaru < maxHadirSaatIni) {
        printf("[!] Gagal: Total pertemuan tidak boleh kurang dari kehadiran tertinggi (%d).\n",
               maxHadirSaatIni);
        tungguEnter();
        return;
    }

    *totalPertemuan = pertemuanBaru;
    printf("[SUKSES] Total pertemuan diperbarui menjadi %d.\n", *totalPertemuan);
    tungguEnter();
}

void menuDosen(Mahasiswa daftar[], int *jumlahMahasiswa, int *totalPertemuan) {
    int pilihan;

    do {
        printf("\n=== PANEL DOSEN ===\n");
        printf("1. Kelola Data Mahasiswa (CRUD)\n");
        printf("2. Lihat Rekap & Kelayakan Ujian (Min. %d%%)\n", MIN_PERSEN_UJIAN);
        printf("3. Atur Total Pertemuan (Saat ini: %d)\n", *totalPertemuan);
        printf("0. Logout\n");

        pilihan = bacaInteger("Pilih menu: ");

        switch (pilihan) {
            case 1:
                menuKelolaMahasiswa(daftar, jumlahMahasiswa, *totalPertemuan);
                break;
            case 2:
                lihatRekapDanKelayakan(daftar, *jumlahMahasiswa, *totalPertemuan);
                break;
            case 3:
                aturTotalPertemuan(daftar, *jumlahMahasiswa, totalPertemuan);
                break;
            case 0:
                printf("Logout berhasil. Kembali ke menu utama.\n");
                tungguEnter();
                break;
            default:
                printf("[!] Pilihan tidak tersedia.\n");
                tungguEnter();
                break;
        }
    } while (pilihan != 0);
}