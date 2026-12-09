# Sistem Manajemen Pakaian

**Nama:** Farel Tristandio Saputro  
**Kelas:** MKB 1B  

## Deskripsi Proyek

### Masalah dan Calon Pengguna
Masalah pengelolaan pakaian umumnya dirasakan dalam kehidupan sehari-hari, khususnya di lingkungan mahasiswa yang ketersediaan pakaian untuk kuliahnya minim. Ketika kegiatan kuliah terlalu padat, pengelolaan pakaian menjadi kurang teratur sehingga pakaian bersih dan kotor sering tercampur. Akibatnya, seringkali kesulitan mengetahui pakaian mana yang masih bersih dan siap digunakan. Selama ini, pemeriksaan kondisi pakaian dilakukan secara manual satu per satu menggunakan penglihatan dan penciuman, cara tersebut kurang efektif karena memakan lebih banyak waktu.

### Solusi
**Sistem Manajemen Pakaian** adalah program berbasis terminal menggunakan bahasa C untuk membantu pengguna mencatat penggunaan pakaian setiap harinya. Program ini menyimpan daftar baju dan celana, menentukan status pakaian secara otomatis (`Bersih`, `Kotor`, atau `Dicuci`) berdasarkan batas jumlah pemakaian yang telah ditetapkan (2 kali untuk baju dan 3 kali untuk celana), mengelola proses pencucian, menambah atau menghapus data pakaian, serta mencari dan mengurutkan data pakaian.

### Batasan Program
- Penentuan status kebersihan pakaian hanya didasarkan pada jumlah pemakaian yang ditetapkan di dalam program, bukan dari kondisi pakaian sebenarnya.
- Sistem menggunakan siklus mingguan dari Senin sampai Minggu, bukan tanggal sesuai kalender.
- Penyimpanan data bersifat sementara di memori dan akan hilang ketika pengguna keluar dari program.

---

## Daftar Fitur dan Pemetaan Konsep

### Fitur Utama
1. **Pencatatan Data Awal dan Hari Awal:** Memasukkan jumlah baju dan celana, nama atau tipe pakaian, jumlah pemakaian awal sejak terakhir dicuci, serta memilih hari awal program dijalankan.
2. **Dashboard Pakaian:** Menampilkan hari yang sedang berjalan serta ringkasan jumlah baju dan celana berdasarkan status `Bersih`, `Kotor`, dan `Dicuci`.
3. **Lanjutkan Hari dan Catat Pemakaian (`[1]`):** Memperbarui hari ke hari berikutnya dalam siklus mingguan, mencatat pakaian bersih yang digunakan pada hari tersebut, memperbarui jumlah pemakaian dan statusnya, serta menyediakan opsi untuk mencuci pakaian kotor.
4. **Detail Pencucian (`[2]`):** Memindahkan pakaian berstatus `Kotor` menjadi `Dicuci`, atau menyelesaikan pencucian sehingga status pakaian kembali `Bersih` dan jumlah pemakaiannya menjadi `0`.
5. **Detail Seluruh Pakaian (`[3]`):** Menampilkan seluruh daftar baju dan celana beserta jumlah pemakaian dan statusnya saat ini.
6. **Tambah/Hapus Pakaian (`[4]`):** Menambahkan data pakaian baru atau menghapus data pakaian yang sudah ada (selama pakaian tidak sedang berstatus `Dicuci`).
7. **Searching dan Sorting (`[5]`):** Mencari data pakaian berdasarkan nama atau tipe pakaian, serta mengurutkan data pakaian berdasarkan jumlah pemakaian.
8. **Keluar Program (`[6]`):** Mengakhiri program.

### Pemetaan Konsep ke Kode (`src/main.c`)

| Konsep | Implementasi dalam Program | Lokasi Fungsi / Berkas |
| :--- | :--- | :--- |
| **Array of Struct** | Menggunakan `struct data` dengan atribut `tipe`, `jumlahPemakaian`, dan `status` yang disimpan dalam dua array berkapasitas masing-masing 100 data, yaitu `baju[100]` dan `celana[100]`. | `src/main.c` (`struct data`, `main()`) |
| **Fungsi** | Program dibagi menjadi 20 fungsi dengan tanggung jawab masing-masing: pengendali alur (`main()`), input dan validasi (`inputJumlah()`, `inputTipe()`, `pencatatanHari()`), tampilan dan informasi (`dashboard()`, `tampilHari()`, `daftarMenu()`, `tampilDaftar()`, `hitungStatus()`), pengelolaan hari dan pemakaian (`lanjutkanHari()`, `catatKategori()`, `catatPemakaian()`), pengelolaan pakaian (`tambahPakaian()`, `hapusPakaian()`, `manajemenLemari()`), pencucian (`detailPencucian()`), serta pencarian dan pengurutan (`samaNama()`, `linearSearch()`, `bubbleSort()`, `cariUrutkan()`). | `src/main.c` |
| **Searching** | Menggunakan algoritma **Linear Search** untuk mencocokkan nama pakaian satu per satu dari awal array tanpa harus mengurutkan data terlebih dahulu, dibantu fungsi `samaNama()` untuk membandingkan nama tanpa membedakan huruf besar dan huruf kecil. | `src/main.c` (`linearSearch()`, `samaNama()`, `cariUrutkan()`) |
| **Sorting** | Menggunakan algoritma **Bubble Sort** untuk mengurutkan data pada kategori pakaian yang dipilih berdasarkan `jumlahPemakaian`, baik dari terkecil ke terbesar maupun dari terbesar ke terkecil. | `src/main.c` (`bubbleSort()`, `cariUrutkan()`) |

---

## Lingkungan Pengujian dan Cara Menjalankan

- **Sistem Operasi:** Windows
- **Compiler:** GCC (MinGW)

### Perintah Kompilasi dan Menjalankan
Masuk ke direktori `src` terlebih dahulu, lalu jalankan perintah kompilasi dan eksekusi berikut:

```bash
cd src
gcc main.c -o main.exe
.\main.exe
```

*(Catatan: File hasil kompilasi `main.exe` tidak diunggah ke repositori, jadi proses kompilasi harus dilakukan terlebih dahulu.)*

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
Tipe Celana      : Celana Jeans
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

- [Usulan Masalah]([https://www.google.com/search?q=docs%2Fusulan-masalah.md](https://github.com/fareltristandio/tugas-akhir-alprog-c-farelts/blob/main/docs/usulan-masalah.md))
- [Rancangan Program]([https://www.google.com/search?q=docs%2Francangan.md](https://github.com/fareltristandio/tugas-akhir-alprog-c-farelts/blob/main/docs/usulan-masalah.md))
- [Laporan Akhir]([https://www.google.com/search?q=docs%2Flaporan.md](https://github.com/fareltristandio/tugas-akhir-alprog-c-farelts/blob/main/docs/laporan.md))
- [Pengujian Program]([https://www.google.com/search?q=docs%2Fpengujian.md](https://github.com/fareltristandio/tugas-akhir-alprog-c-farelts/blob/main/docs/pengujian.md))
- [Catatan Proses]([https://www.google.com/search?q=docs%2Fcatatan-proses.md](https://github.com/fareltristandio/tugas-akhir-alprog-c-farelts/blob/main/docs/catatan-proses.md))
- [Pernyataan Penggunaan AI]([https://www.google.com/search?q=docs%2Fpenggunaan-ai.md](https://github.com/fareltristandio/tugas-akhir-alprog-c-farelts/blob/main/docs/penggunaan-ai.md))

---

## Video Presentasi

- **Tautan Video:** `(https://youtu.be/3J1wwWCIzfk?si=LHsGV08WxFFdrzSC)`

---

## Keterbatasan Program dan Sumber Pustaka

### Keterbatasan Program
- Status pakaian tidak diperiksa melalui sensor atau kondisi fisik sebenarnya, melainkan hanya berdasarkan hitungan jumlah pemakaian.
- Program menggunakan siklus hari mingguan (Senin sampai Minggu) tanpa tanggal kalender yang sebenarnya.
- Data inventaris dan pemakaian belum disimpan secara permanen ke dalam file atau basis data, sehingga seluruh data akan hilang saat program ditutup.
- Program tidak mencatat tanggal atau waktu kapan pakaian diserahkan maupun selesai dicuci di *laundry*.
- Proses pencarian dan pengurutan hanya dijalankan pada satu kategori pakaian yang dipilih (baju saja atau celana saja), bukan seluruh pakaian sekaligus, dan pencarian berhenti pada kecocokan nama pertama yang persis sama.

### Sumber Pustaka / Kode
- Pustaka standar bahasa C: `<stdio.h>`.
- Tidak ada pustaka atau sumber kode eksternal lain yang digunakan; seluruh algoritma pengurutan dan pencarian ditulis sendiri di dalam program.
