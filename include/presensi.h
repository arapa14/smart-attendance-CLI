// presensi.c/h: Khusus business logic murni 

#ifndef PRESENSI_H
#define PRESENSI_H

#include "config.h"

void inisialisasiDataAwal(Mahasiswa daftar[], int *jumlahMahasiswa);
int cariMahasiswaByNIM(const Mahasiswa daftar[], int jumlahMahasiswa, const char *nim);
void hapusMahasiswaByIndex(Mahasiswa daftar[], int *jumlahMahasiswa, int idx);
double hitungPersentase(int jumlahHadir, int totalPertemuan);
int cekKelayakanUjian(int jumlahHadir, int totalPertemuan);

#endif