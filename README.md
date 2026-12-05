# Sistem Manajemen Pakaian

**Nama:** Farel Tristandio Saputro  
**Kelas:** MKB 1B  

## Deskripsi Proyek

### Masalah dan Calon Pengguna
Masalah pengelolaan pakaian sering terjadi di lingkungan mahasiswa yang memiliki jadwal kuliah padat serta ketersediaan pakaian yang terbatas. Ketika aktivitas terlalu padat, pakaian bersih dan kotor mudah tercampur sehingga pengguna kesulitan mengetahui pakaian mana yang masih bersih dan siap digunakan. Selama ini, pemeriksaan dilakukan secara manual satu per satu melalui penglihatan dan penciuman, yang kurang efektif dan memakan waktu.

### Solusi
**Sistem Manajemen Pakaian** adalah program berbasis terminal menggunakan bahasa C untuk membantu pengguna mencatat inventaris baju dan celana sehari-hari. Program secara otomatis menentukan status kebersihan pakaian (`Bersih`, `Kotor`, atau `Dicuci`) berdasarkan batas jumlah pemakaian simulasi (2 kali untuk baju, 3 kali untuk celana), mencatat pemakaian harian, mengelola proses pencucian, menambah/menghapus pakaian, serta menyediakan fitur pencarian dan pengurutan.

### Batasan Program
- Status kebersihan pakaian ditentukan berdasarkan hitungan jumlah pemakaian simulasi, bukan kondisi fisik sebenarnya (seperti noda atau bau).
- Sistem menggunakan siklus hari mingguan (Senin–Minggu), bukan tanggal kalender sebenarnya.
- Data disimpan sementara di memori selama program berjalan dan tidak tersimpan secara permanen setelah program ditutup.

---

## Daftar Fitur dan Pemetaan Konsep

### Fitur Utama
1. **Input Data Awal & Hari Awal:** Memasukkan jumlah baju dan celana, nama/tipe, jumlah pemakaian awal, serta hari awal program dijalankan.
2. **Dashboard Inventaris:** Menampilkan hari aktif dan ringkasan jumlah pakaian berstatus `Bersih`, `Kotor`, dan `Dicuci` untuk kategori baju dan celana.
3. **Lanjutkan Hari & Catat Pemakaian (`[1]`):** Memperbarui hari berikutnya, mencatat baju/celana bersih yang dipakai hari itu, memperbarui status ke `Kotor` jika melewati batas, serta menawarkan opsi langsung mencuci pakaian kotor.
4. **Detail Pencucian (`[2]`):** Memindahkan seluruh pakaian berstatus `Kotor` menjadi `Dicuci`, atau menyelesaikan pencucian sehingga status kembali `Bersih` dan jumlah pemakaian direset menjadi `0`.
5. **Detail Seluruh Pakaian (`[3]`):** Menampilkan daftar lengkap seluruh baju dan celana beserta jumlah pemakaian dan statusnya.
6. **Tambah/Hapus Pakaian (`[4]`):** Menambahkan pakaian baru ke dalam inventaris atau menghapus pakaian yang ada (selama tidak sedang berstatus `Dicuci`).
7. **Searching dan Sorting (`[5]`):** Mencari pakaian berdasarkan nama/tipe dan mengurutkan pakaian berdasarkan jumlah pemakaian.
8. **Keluar Program (`[6]`):** Mengakhiri program.

### Pemetaan Konsep ke Kode (`src/main.c`)

| Konsep | Implementasi | Lokasi Fungsi / Berkas |
| :--- | :--- | :--- |
| **Array of Struct** | `struct data` (`tipe`, `jumlahPemakaian`, `status`) pada array `baju[100]` dan `celana[100]` | `src/main.c` (`struct data`, `main()`) |
| **Fungsi (Modular)** | 20 fungsi dengan tanggung jawab terpisah: input/validasi (`inputJumlah()`, `inputTipe()`, `pencatatanHari()`), tampilan (`dashboard()`, `tampilHari()`, `daftarMenu()`, `tampilDaftar()`, `hitungStatus()`), pemakaian (`lanjutkanHari()`, `catatKategori()`, `catatPemakaian()`), lemari (`tambahPakaian()`, `hapusPakaian()`, `manajemenLemari()`), cuci (`detailPencucian()`), dan cari/urut (`samaNama()`, `linearSearch()`, `bubbleSort()`, `cariUrutkan()`) | `src/main.c` |
| **Searching** | **Linear Search** untuk mencari pakaian berdasarkan `tipe` secara *case-insensitive* tanpa memerlukan data terurut | `src/main.c` (`linearSearch()`, `samaNama()`, `cariUrutkan()`) |
| **Sorting** | **Bubble Sort** untuk mengurutkan pakaian pada kategori terpilih berdasarkan `jumlahPemakaian` secara menaik atau menurun | `src/main.c` (`bubbleSort()`, `cariUrutkan()`) |

---

## Lingkungan Pengujian dan Cara Menjalankan

- **Sistem Operasi:** Windows
- **Compiler:** GCC (MinGW)

### Perintah Kompilasi dan Menjalankan
Masuk ke direktori `src` terlebih dahulu, lalu jalankan perintah berikut:

```bash
cd src
gcc main.c -o main.exe
.\main.exe
```

*(Catatan: File executable `main.exe` tidak diunggah ke repositori.)*

### Contoh Penggunaan

```text
=============================================================

                  SISTEM MANAJEMEN PAKAIAN                   

Jumlah Baju      : 2
Jumlah Celana    : 1

=============================================================

------------------- INPUT DATA BAJU KE-1 --------------------
Tipe Baju        : Kemeja Putih
Jumlah pemakaian : 1

------------------- INPUT DATA BAJU KE-2 --------------------
Tipe Baju        : Kaos Hitam
Jumlah pemakaian : 2

------------------ INPUT DATA CELANA KE-1 -------------------
Nama Celana      : Celana Jeans
Jumlah pemakaian : 0

---------------------- PILIH HARI AWAL ----------------------

[1] Senin        [2] Selasa        [3] Rabu         [4] Kamis
[5] Jumat        [6] Sabtu         [7] Minggu

Pilihan hari: 1

=============================================================

--------------------- DASHBOARD PAKAIAN ---------------------

Hari: Senin

--------------------- STATUS INVENTARIS ---------------------

                   Baju            Celana
Bersih               1                1
Kotor                1                0
Dicuci               0                0

------------------------- MENU UTAMA ------------------------

[1] Lanjutkan Hari
[2] Detail Pencucian
[3] Detail Seluruh Pakaian
[4] Tambah/Hapus Pakaian
[5] Searching dan Sorting
[6] Keluar Program

=============================================================
Pilihan:
```

---

## Tautan Dokumentasi Repositori

- [Usulan Masalah](https://www.google.com/search?q=docs%2Fusulan-masalah.md)
- [Rancangan Program](https://www.google.com/search?q=docs%2Francangan.md)
- [Laporan Akhir](https://www.google.com/search?q=docs%2Flaporan.md)
- [Pengujian Program](https://www.google.com/search?q=docs%2Fpengujian.md)
- [Catatan Proses](https://www.google.com/search?q=docs%2Fcatatan-proses.md)
- [Pernyataan Penggunaan AI](https://www.google.com/search?q=docs%2Fpenggunaan-ai.md)

---

## Video Presentasi

- **Tautan Video (maks. 3 menit):** `[Placeholder: Tempelkan link YouTube Unlisted / Google Drive / IG yang dapat diakses tanpa izin di sini]`

---

## Keterbatasan Program dan Sumber Pustaka

### Keterbatasan Program
- Penentuan status hanya mengandalkan hitungan jumlah pemakaian, bukan pemeriksaan kondisi fisik sebenarnya melalui sensor.
- Menggunakan siklus mingguan (Senin–Minggu), bukan tanggal kalender sebenarnya.
- Tidak ada penyimpanan permanen ke file eksternal atau basis data.
- Tidak mencatat waktu/tanggal kapan pakaian diserahkan maupun selesai dicuci di *laundry*.
- Pencarian dan pengurutan hanya dilakukan per kategori yang dipilih (baju saja atau celana saja), dan pencarian berhenti pada kecocokan nama pertama yang persis sama (*exact match*).

### Sumber Pustaka / Kode
- Pustaka standar bahasa C: `<stdio.h>`.
- Tidak menggunakan pustaka eksternal maupun fungsi *sorting*/*searching* bawaan; seluruh algoritma diimplementasikan sendiri.
