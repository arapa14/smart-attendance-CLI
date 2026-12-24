#include <string.h>
#include "presensi.h"

// mengisi data awal (dummy/sample data) ke dalam array daftar mahasiswa
void inisialisasiDataAwal(Mahasiswa daftar[], int *jumlahMahasiswa) {
    Mahasiswa sampel[] = {
        {"1519626001", "Araechpaet.R.Gading", 14},
        {"1519626002", "Aulya Fattaru M", 13},
        {"1519626003", "Nailah Khumaira P", 12},
    };

    int totalSampel = (int)(sizeof(sampel) / sizeof(sampel[0]));
    for (int i = 0; i < totalSampel && *jumlahMahasiswa < MAX_MAHASISWA; i++) {
        daftar[*jumlahMahasiswa] = sampel[i];
        (*jumlahMahasiswa)++;
    }
}

// mencari data mahasiswa berdasarkan NIM
int cariMahasiswaByNIM(const Mahasiswa daftar[], int jumlahMahasiswa, const char *nim) {
    for (int i = 0; i < jumlahMahasiswa; i++) {
        if (strcmp(daftar[i].nim, nim) == 0) {
            return i;
        }
    }
    return -1;
}

// menghapus data mahasiswa berdasarkan NIM
void hapusMahasiswaByIndex(Mahasiswa daftar[], int *jumlahMahasiswa, int idx) {
    if (idx < 0 || idx >= *jumlahMahasiswa) {
        return;
    }
    for (int i = idx; i < *jumlahMahasiswa - 1; i++) {
        daftar[i] = daftar[i + 1];
    }
    (*jumlahMahasiswa)--;
}

// menghitung persentase kehadiran mahasiswa
double hitungPersentase(int jumlahHadir, int totalPertemuan) {
    if (totalPertemuan <= 0) {
        return 0.0;
    }
    return ((double)jumlahHadir / (double)totalPertemuan) * 100.0;
}

// mengecek apakah kehadiran mahasiswa memenuhi syarat minimal untuk ikut ujian
int cekKelayakanUjian(int jumlahHadir, int totalPertemuan) {
    if (totalPertemuan <= 0) {
        return 0;
    }
    return (jumlahHadir * 100) >= (totalPertemuan * MIN_PERSEN_UJIAN);
}