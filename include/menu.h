// menu.c/h: Menggabungkan alur mode mahasiswa dan mode dosen dalam satu modul antarmuka

#ifndef MENU_H
#define MENU_H

#include "config.h"

void menuAbsenMahasiswa(Mahasiswa daftar[], int jumlahMahasiswa, int totalPertemuan);
int autentikasiDosen(void);
void menuDosen(Mahasiswa daftar[], int *jumlahMahasiswa, int *totalPertemuan);

#endif