// config.h: Menjadi single source of truth untuk konstanta

#ifndef CONFIG_H
#define CONFIG_H

#define MAX_MAHASISWA       100
#define MAX_NIM             20
#define MAX_NAMA            64
#define MIN_PERSEN_UJIAN    80
#define DEFAULT_PERTEMUAN   16
#define MAX_PERCOBAAN_LOGIN 3
#define PASSWORD_DOSEN      "dosen123"

typedef struct {
    char nim[MAX_NIM];
    char nama[MAX_NAMA];
    int jumlahHadir;
} Mahasiswa;

#endif