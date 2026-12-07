# Pengujian Program Sistem Manajemen Pakaian

## Lingkungan Pengujian

- **Sistem Operasi:** Windows
- **Compiler:** GCC (MinGW)
- **Berkas Sumber:** `src/main.c`
- **Perintah Kompilasi dan Eksekusi:** `gcc main.c -o main.exe` lalu `.\main.exe`

## Data Contoh Simulasi

Pengujian alur utama, pencarian, dan pengurutan menggunakan 5 data pakaian simulasi sebagai berikut:

| Kategori | Nama / Tipe Pakaian | Jumlah Pemakaian Awal | Status Awal |
| :--- | :--- | :--- | :--- |
| Baju | `Kemeja Putih` | 1 | `Bersih` |
| Baju | `Kaos Hitam` | 0 | `Bersih` |
| Baju | `Jaket Hoodie` | 2 | `Kotor` |
| Celana | `Celana Jeans` | 2 | `Bersih` |
| Celana | `Celana Chino` | 0 | `Bersih` |

## Tabel Kasus Uji

| No. | Skenario / Input | Hasil Diharapkan | Hasil Aktual | Status | Catatan |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | **Alur normal dengan masukan valid:** Input 3 baju dan 2 celana (data simulasi di atas), hari awal `1` (Senin), pilih menu `1` (hari menjadi Selasa), pakai baju `1` (`Kemeja Putih`) dan celana `1` (`Celana Jeans`), pilih `1` (cuci pakaian kotor), lalu pilih menu `2` → `1` (selesaikan pencucian), dan keluar (`6`). | Hari bertambah menjadi Selasa; pemakaian `Kemeja Putih` menjadi 2 (`Kotor`) dan `Celana Jeans` menjadi 3 (`Kotor`); setelah dicuci dan diselesaikan, keduanya kembali berstatus `Bersih` dengan pemakaian `0`. | Dashboard menampilkan Selasa dengan 3 baju `Bersih` dan 2 celana `Bersih` setelah pencucian selesai (`Pencucian selesai.`), lalu program berhenti dengan `Program selesai. Terima kasih!`. | Berhasil | Menguji siklus hari, pembaruan status otomatis, dan alur pencucian. |
| 2 | **Kondisi belum ada data:** Input `0` baju dan `1` celana (`Celana Jeans`, pemakaian `0`), hari awal `1`. Pilih menu `5` → `1` → `1` (Searching Baju), lalu menu `5` → `2` → `1` → `1` (Sorting Baju), kemudian keluar (`6`). | Program tidak mengalami *crash* dan menampilkan pesan bahwa belum ada data baju pada fitur pencarian maupun pengurutan. | Program menampilkan `Belum ada data BAJU.` pada fitur Searching maupun Sorting, lalu kembali ke dashboard dengan normal. | Berhasil | Kondisi kosong pada satu kategori tertangani dengan baik. |
| 3 | **Pencarian dengan data ditemukan (`linearSearch` & `samaNama`):** Input 3 baju (`Kemeja Putih` pemakaian 1, `Kaos Hitam` pemakaian 0, `Kemeja Putih` pemakaian 2) dan 2 celana. Pilih menu `5` → `1` → `1`, lalu masukkan kata kunci `kemeja putih` (huruf kecil semua). | Program menemukan kedua data `Kemeja Putih` tanpa membedakan huruf besar dan kecil, serta menampilkan indeks, pemakaian, dan statusnya. | Program mencetak `Data pakaian ditemukan!` serta menampilkan `[1] Kemeja Putih` (Pemakaian: 1, Status: Bersih) dan `[3] Kemeja Putih` (Pemakaian: 2, Status: Kotor). | Berhasil | Pencarian bersifat *case-insensitive* dan menampilkan seluruh data yang cocok. |
| 4 | **Pencarian dengan data tidak ditemukan:** Dengan 3 baju dan 2 celana dari data simulasi, pilih menu `5` → `1` → `1` (Searching Baju), lalu masukkan kata kunci `Sweater Abu`. | Program menampilkan pesan bahwa pakaian dengan nama tersebut tidak ditemukan. | Program mencetak `Pakaian dengan nama "Sweater Abu" tidak ditemukan.` dan kembali ke dashboard. | Berhasil | Pesan ketidakhadiran data tampil sesuai input. |
| 5 | **Pengurutan dari urutan awal belum teratur (`bubbleSort`):** Input 3 baju dengan pemakaian acak (`Kemeja Putih` = 2, `Kaos Hitam` = 0, `Jaket Hoodie` = 1). Pilih menu `5` → `2` → `1` → `1` (terkecil ke terbesar), lalu ulangi dengan pilihan `2` (terbesar ke terkecil). | Pada pilihan `1`, urutan tampil `Kaos Hitam` (0), `Jaket Hoodie` (1), `Kemeja Putih` (2). Pada pilihan `2`, urutan tampil terbalik menjadi 2, 1, 0. | Urutan terkecil ke terbesar dan terbesar ke terkecil tampil tepat sesuai jumlah pemakaian masing-masing baju. | Berhasil | Pengurutan dilakukan langsung pada array kategori `BAJU`. |
| 6 | **Validasi input di luar rentang, menu salah, dan input non-angka:** Uji input jumlah `0` dan `0`, `101` dan `1`, `abc` dan `1`, pemakaian `-1`, hari awal `8`, menu utama `9`, serta input huruf `a` pada menu utama sebelum keluar (`6`). | Program menolak setiap input tidak valid, membersihkan buffer agar tidak terjadi *infinite loop* saat menerima huruf, dan meminta input ulang. | Program mencetak `Jumlah pakaian tidak valid!`, `Jumlah tidak boleh negatif!`, `Hari tidak valid!`, dan `Menu tidak tersedia!` sesuai kondisi tanpa *infinite loop*. | Berhasil | Validasi tipe data angka dan rentang nilai berjalan normal. |
| 7 | **Validasi status pakaian dan batas minimal lemari:** Input 1 baju (`Kaos Polos`, pemakaian `2` / `Kotor`) dan 1 celana (`Celana Jeans`, pemakaian `0` / `Bersih`). Cuci baju (`2` → `2`), coba hapus baju (`4` → `3` → `1`), selesaikan cuci (`2` → `1`), hapus baju (`4` → `3` → `1`), lalu coba hapus celana terakhir (`4` → `4`). | Pakaian berstatus `Dicuci` tidak dapat dihapus; setelah `Bersih`, baju dapat dihapus; penghapusan celana terakhir ditolak agar lemari tetap memiliki minimal 1 pakaian. | Program mencetak `Pakaian sedang dicuci dan tidak dapat dihapus.`, kemudian `BAJU berhasil dihapus.`, dan menolak penghapusan terakhir dengan `Minimal harus ada 1 pakaian tersisa di lemari.`. | Berhasil | Menjaga konsistensi aturan minimal 1 pakaian dengan `inputJumlah()`. |
| 8 | **Validasi pemilihan pemakaian harian (`catatKategori`):** Dengan 2 baju (`Kaos Polos` status `Kotor`, `Kemeja Putih` status `Bersih`), pilih menu `1`, masukkan jumlah baju digunakan `2` (melebihi baju bersih), lalu ubah menjadi `1` dan pilih nomor `1` (baju kotor) sebelum memilih nomor `2` (baju bersih). | Program menolak jumlah pemakaian yang melebihi jumlah baju bersih, menolak pemilihan pakaian yang tidak bersih, dan hanya mencatat baju yang valid. | Program mencetak `Jumlah tidak valid!` saat diisi `2`, mencetak `Pakaian tidak bersih!` saat memilih nomor `1`, dan menerima nomor `2` dengan benar. | Berhasil | Validasi ketersediaan baju bersih dan pencegahan pilihan ganda berjalan sesuai aturan. |

## Catatan Hasil Pengujian

Seluruh skenario uji di atas telah dijalankan pada kode final `src/main.c` dan menunjukkan status **Berhasil**. Pada proses pengujian pengembangan sebelumnya sempat ditemukan kendala berupa *infinite loop* ketika pengguna memasukkan huruf pada `scanf("%d", ...)` serta terpotongnya nama pakaian yang melebihi batas karakter, namun kedua celah tersebut sudah diperbaiki pada versi final sehingga seluruh pengujian berjalan tanpa kegagalan.
