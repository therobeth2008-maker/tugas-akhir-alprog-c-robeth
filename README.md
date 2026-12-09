# BillTrack | Sistem Manajemen Tagihan Mahasiswa Kos Berbasis Bahasa C

**Nama:** Ahmad Robeth Jundan Furqoni\
**Kelas:** MKB 1 A\
**Mata Kuliah:** Algoritma dan Pemrograman C (Tugas Akhir Individu)

---

## 1. Ringkasan Masalah, Calon Pengguna, Solusi, dan Batasan

**Masalah**
Mahasiswa kost sering lupa jadwal pembayaran tagihan bulanan dan kurang menyiapkan uang yang dibutuhkan setiap bulannya. Akibatnya pembayaran berisiko terlambat dan keuangan menjadi tidak teratur, terutama menjelang akhir bulan. Saat ini pengelolaan tagihan hanya mengandalkan ingatan dan pengecekan manual, tanpa sistem khusus untuk mencatat tagihan, memantau jatuh tempo, dan mengetahui status pembayaran.

**Calon pengguna**
Mahasiswa kos yang memiliki tagihan rutin bulanan (misalnya uang kos, listrik, internet) dan ingin mengatur keuangan dengan lebih baik.

**Solusi**
BillTrack adalah program berbasis konsol (C) untuk mencatat tagihan, menampilkan daftar tagihan beserta status pembayarannya, mengurutkan tagihan berdasarkan jatuh tempo terdekat, mencari tagihan berdasarkan nama, dan merekap total tagihan (lunas dan belum lunas) sehingga pengguna dapat memprioritaskan pembayaran dan memperhitungkan keuangan hingga satu bulan ke depan.

**Batasan masalah**
Program tidak mencatat pengeluaran harian yang kecil-kecil, seperti jajan cilok atau batagor.\
Program hanya menyimpan data selama program masih berjalan.\

---

## 2. Daftar Fitur dan Pemetaan Konsep

> Nama file kode utama: `main.c`

| No | Fitur (Menu) | Fungsi | Penjelasan | Konsep |
|----|--------------|--------|------------|--------|
| 1 | Tambah Tagihan | `tambahTagihan()` | Menambah tagihan baru (nama, nominal, jatuh tempo) dengan validasi nominal > 0 dan kapasitas | Fungsi, array of struct |
| 2 | Tampilkan Tagihan | `tampilkanTagihan()` | Menampilkan seluruh tagihan beserta status dan tanggal bayar | Fungsi, array of struct |
| 3 | Ubah Status Tagihan | `ubahStatus()` | Menandai tagihan lunas dan mencatat tanggal pembayaran | Fungsi, array of struct |
| 4 | Cari Tagihan | `cariTagihan()` | Mencari tagihan berdasarkan nama | Fungsi, **searching (linear search)** |
| 5 | Urutkan Tagihan | `urutkanTagihan()` | Mengurutkan tagihan berdasarkan tanggal jatuh tempo (tahun, bulan, hari) | Fungsi, **sorting (bubble sort)** |
| 6 | Rekap Tagihan | `rekapTagihan()` | Menghitung jumlah dan total tagihan lunas serta belum lunas | Fungsi, array of struct |
| 7 | Hapus Tagihan | `hapusTagihan()` | Menghapus tagihan terpilih (dengan konfirmasi Y/N) | Fungsi, array of struct |
| 8 | Keluar | `main()` | Mengakhiri program | Perulangan `do-while`, `switch` |

Fungsi pendukung: `tampilMenu()` (menampilkan menu utama, dipanggil dari `main()`).

### Pemetaan konsep ke lokasi kode

| Konsep | Lokasi di kode |
|--------|----------------|
| **Fungsi** | Seluruh fitur dipisah menjadi fungsi: `tampilMenu()`, `tambahTagihan()`, `tampilkanTagihan()`, `ubahStatus()`, `cariTagihan()`, `urutkanTagihan()`, `rekapTagihan()`, `hapusTagihan()`; semuanya dipanggil dari `main()` |
| **Array of struct** | `struct Tagihan` dan `daftarTagihan[MAX_TAGIHAN]` (bagian atas file), dengan `jumlahTagihan` sebagai penghitung data |
| **Sorting** | `urutkanTagihan()` memakai **bubble sort** pada `daftarTagihan`, dibandingkan menurut tahun, bulan, lalu hari jatuh tempo (hasil `sscanf` dari format `DD-MM-YYYY`) |
| **Searching** | `cariTagihan()` memakai **linear search** dengan `strcmp()`, berhenti saat tagihan pertama ditemukan |

### Rancangan data (`struct Tagihan`)

| Atribut | Tipe | Fungsi | Aturan |
|---------|------|--------|--------|
| `nama` | `char[50]` | Nama tagihan | Maksimal 49 karakter |
| `nominal` | `int` | Jumlah uang yang harus dibayar | Harus lebih dari 0 |
| `jatuhTempo` | `char[11]` | Tanggal jatuh tempo | Format `DD-MM-YYYY` |
| `status` | `int` | Status pembayaran | `0` = belum lunas, `1` = lunas |
| `tanggalBayar` | `char[11]` | Tanggal pelunasan | Format `DD-MM-YYYY`, kosong jika belum bayar |

### Alasan pemilihan algoritma

- **Bubble sort** dipilih karena kapasitas data kecil (maks. 20 tagihan, sekitar 190 perbandingan), kodenya sederhana, dan mudah dipahami. Selection sort dan insertion sort tidak dipilih karena tidak memberi keuntungan nyata pada data sekecil ini.
- **Linear search** dipilih karena tidak membutuhkan data terurut berdasarkan nama (data diurutkan berdasarkan jatuh tempo). Binary search tidak dipilih karena data tidak terurut menurut nama.

---

## 3. Kompilasi, Cara Menjalankan, dan Contoh Penggunaan

**Lingkungan pengujian**
- Compiler: gcc.exe (Rev3, Built by MSYS2 project) 16.2.0
- Sistem operasi: Windows 11
- Editor/IDE: VS Code

**Perintah kompilasi**
```bash
gcc main.c -o main.exe
```

**Cara menjalankan**
```bash
saya menggunakan ekstensi code runner yang sudah ada di VS code, sehingga saya tinggal menggunakan shotcut ctrl+alt+n
```

**Contoh penggunaan**

```
======== BILLTRACK ========
1. Tambah Tagihan
2. Tampilkan Tagihan
3. Ubah Status Tagihan
4. Cari Tagihan
5. Urutkan Tagihan
6. Rekap Tagihan saya
7. Hapus Tagihan
8. keluar
===========================
Pilih menu: 1

===== TAMBAH TAGIHAN =====
Nama Tagihan: Listrik
Nominal: 150000
Tanggal jatuh tempo (DD-MM-YYYY): 20-12-2026

Tagihan berhasil ditambahkan!
```

```
Pilih menu: 3

===== DAFTAR TAGIHAN =====

Tagihan ke-1
Nama        : listrik
Nominal     : Rp150000
Jatuh Tempo : 20-12-2026
Status  : BELUM LUNAS!

Masukan nomor tagihan yang sudah dibayar: 1
Masukan tanggal pembayaran(DD-MM-YYYY): 18-12-2026

Status pembayaran berhasil diperbarui!
```

```
Pilih menu: 6

===== REKAP TAGIHAN BILLTRACK =====
Jumlah seluruh tagihan  : 2
Tagihan sudah lunas     : 1
Tagihan belum lunas     : 1

Total seluruh tagihan : Rp650000
Total sudah dibayar     : Rp150000
Total belum bayar       : Rp500000
```

---

## 4. Tautan Berkas Repositori

| Berkas | Tautan |
|--------|--------|
| Usulan | [usulan-masalah.pdf](docs/usulan-masalah.pdf) |
| Rancangan | [rancangan.pdf](docs/rancangan.pdf) |
| Laporan | [laporan.pdf](docs/laporan.pdf) |
| Pengujian | [pengujian.pdf](docs/pengujian.pdf) |
| Catatan proses | [catatan-proses.pdf](docs/catatan-proses.pdf) |
| Pernyataan penggunaan AI | [penggunaan-ai.pdf](docs/penggunaan-ai.pdf) |

## 5. Video Presentasi

[link youtube](https://youtu.be/EmeoOg7iHzs?si=LHzgoUrGTtQX_Ghj)\
[link drive](https://drive.google.com/drive/folders/1LB-d_ckLGkE5CoeMlK19Jw_X28Di0HNv?usp=drive_link)


---

## 6. Keterbatasan Program

- Kapasitas maksimal **20 tagihan** (`MAX_TAGIHAN`).
- Data hanya disimpan di memori, sehingga **hilang saat program ditutup** (belum ada penyimpanan ke file).
- Format tanggal `DD-MM-YYYY` belum divalidasi; input yang salah format dapat membuat urutan jatuh tempo tidak akurat.
- Pencarian berdasarkan nama bersifat **persis dan membedakan huruf besar/kecil**, dan hanya menampilkan tagihan pertama yang cocok.
- Pengurutan mengubah urutan data pada daftar tagihan (nomor tagihan dapat berubah setelah diurutkan).
- Input non-angka pada pilihan nomor tagihan (menu 3 dan 7) belum ditangani sepenuhnya.
- Rekap belum dikelompokkan per bulan, dan pengeluaran harian kecil tidak dicatat.

## 7. Sumber Pustaka / Kode yang Digunakan

- Pustaka standar C: `<stdio.h>` dan `<string.h>`.
- Kode ditulis sendiri untuk tugas ini.
- [Bubble Sort, GeeksforGeeks](https://www.geeksforgeeks.org/bubble-sort-algorithm/)
- [Linear Search, GeeksforGeeks](https://www.geeksforgeeks.org/linear-search)
- [strcmp, cppreference](https://en.cppreference.com/w/c/string/byte/strcmp)
- ChatGPT untuk diskusi mengenai program yang saya buat (meliputi kode, algoritma yang dipakai dll)
- claude untuk membuat template file-file dan template read.me (isinya ditulis sendiri)
