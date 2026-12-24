# Sistem Presensi Kelas (Smart Attendance)

Program berbasis CLI yang ditulis dalam bahasa C untuk mencatat kehadiran mahasiswa, mengelola data kelas (CRUD), dan menghitung status kelayakan ujian berdasarkan batas minimal kehadiran **80%**.

## Daftar Isi

- [Struktur Direktori](#struktur-direktori)
- [Prasyarat](#prasyarat)
- [Cara Menjalankan](#cara-menjalankan)
- [Alur Program](#alur-program)
- [Konfigurasi Default](#konfigurasi-default)
- [Ringkasan Modul dan Fungsi](#ringkasan-modul-dan-fungsi)
- [Catatan](#catatan)

## Struktur Direktori

```text
.
├── include/
│   ├── config.h       # Konstanta program dan definisi struct Mahasiswa
│   ├── utils.h        # Deklarasi fungsi utilitas input dan jeda layar
│   ├── presensi.h     # Deklarasi logika data dan perhitungan presensi
│   └── menu.h         # Deklarasi antarmuka menu mahasiswa dan dosen
├── src/
│   ├── main.c         # Entry point dan loop menu utama
│   ├── utils.c        # Implementasi bacaInteger, bacaString, tungguEnter
│   ├── presensi.c     # Implementasi pencarian NIM, hapus data, persentase, kelayakan
│   └── menu.c         # Implementasi mode mahasiswa, login dosen, dan CRUD
└── Makefile           # Skrip kompilasi opsional untuk make
```

## Prasyarat

- Compiler C (`gcc`)
- `make` (opsional, jika ingin mengompilasi menggunakan Makefile)

## Cara Menjalankan

### 1. Kompilasi Manual (GCC)

Jalankan perintah berikut dari folder root proyek:

```bash
gcc -Wall -Wextra -Iinclude src/main.c src/utils.c src/presensi.c src/menu.c -o attendance; clear; .\attendance.exe
```

### 2. Kompilasi dengan Make (Opsional)

Jika `make` sudah terpasang di sistem:

```bash
make
```

Untuk menghapus file hasil kompilasi:

```bash
make clean
```

### 3. Eksekusi Program

**Windows (PowerShell / CMD):**

```powershell
.\attendance.exe
```

**Linux / macOS / WSL:**

```bash
./attendance
```

## Alur Program

Saat dijalankan, program otomatis memuat **3 data sampel awal** dan menampilkan 3 pilihan menu utama.

### 1. Absen Mahasiswa (Simulasi Tap Kartu RFID)

Pengguna memasukkan NIM (atau mengetik `0` untuk batal). Jika NIM terdaftar dan kehadiran belum mencapai batas total pertemuan, jumlah hadir bertambah 1 dan program menampilkan persentase kehadiran terbaru.

### 2. Login Dosen

Program meminta password dosen (default: `dosen123`) dengan batas maksimal **3 kali percobaan**. Setelah login berhasil, tersedia submenu **Panel Dosen**:

| Menu | Fungsi |
| --- | --- |
| Kelola Data Mahasiswa (CRUD) | Menambah mahasiswa baru, melihat seluruh daftar mahasiswa, mengubah nama atau jumlah kehadiran, dan menghapus data mahasiswa berdasarkan NIM |
| Lihat Rekap & Kelayakan Ujian | Menampilkan tabel kehadiran, persentase, status kelayakan (`LAYAK` / `TIDAK LAYAK`), dan ringkasan jumlah mahasiswa |
| Atur Total Pertemuan | Mengubah jumlah total pertemuan aktif (tidak boleh lebih kecil dari jumlah kehadiran tertinggi yang sudah tercatat) |
| Logout | Kembali ke menu utama |

### 3. Keluar Program

Menghentikan eksekusi program.

> Setiap selesai menjalankan suatu proses, program akan berhenti sejenak dan menunggu pengguna menekan **Enter** sebelum kembali ke menu.

## Konfigurasi Default

Nilai bawaan dapat diubah langsung pada file `include/config.h` sebelum kompilasi ulang.

| Konstanta | Nilai Default | Keterangan |
| --- | --- | --- |
| `MAX_MAHASISWA` | `100` | Kapasitas maksimal mahasiswa |
| `MAX_NIM` | `20` | Panjang maksimal karakter NIM |
| `MAX_NAMA` | `64` | Panjang maksimal karakter nama |
| `MIN_PERSEN_UJIAN` | `80` | Syarat minimal kehadiran ujian (%) |
| `DEFAULT_PERTEMUAN` | `16` | Jumlah total pertemuan awal |
| `MAX_PERCOBAAN_LOGIN` | `3` | Batas salah password pada login dosen |
| `PASSWORD_DOSEN` | `"dosen123"` | Password default untuk akses Panel Dosen |

## Ringkasan Modul dan Fungsi

| Modul | Tanggung Jawab | Fungsi |
| --- | --- | --- |
| `utils.c` | Menangani input terminal secara aman menggunakan `fgets` untuk mencegah masalah buffer, serta jeda layar | `bacaInteger`, `bacaString`, `tungguEnter` |
| `presensi.c` | Menangani logika inti tanpa bergantung pada tampilan menu. Kelayakan ujian dihitung dengan aritmatika integer untuk menghindari kesalahan presisi *floating-point* | `inisialisasiDataAwal`, `cariMahasiswaByNIM`, `hapusMahasiswaByIndex`, `hitungPersentase`, `cekKelayakanUjian` |
| `menu.c` | Mengatur seluruh interaksi pengguna pada mode mahasiswa, autentikasi dosen, submenu CRUD, rekapitulasi tabel, dan pengaturan pertemuan | - |

## Catatan

Penyimpanan data saat ini bersifat **sementara di memori (RAM)**. Semua perubahan data akan kembali ke data sampel awal ketika program ditutup dan dijalankan ulang.