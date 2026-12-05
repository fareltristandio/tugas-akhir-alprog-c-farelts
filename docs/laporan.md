# Laporan Sistem Manajemen Pakaian

## 1. Analisis Masalah

Masalah pengelolaan pakaian umumnya dirasakan dalam kehidupan sehari-hari, khususnya di lingkungan mahasiswa yang memiliki ketersediaan pakaian kuliah yang terbatas. Dengan jumlah pakaian yang terbatas, mahasiswa perlu mengelola pakaiannya dengan baik agar selalu memiliki pakaian yang tepat dan layak untuk digunakan kuliah.

Ketika aktivitas dan kesibukan kuliah terlalu padat, pengelolaan pakaian sering menjadi kurang teratur. Akibat dari pengelolaan yang tidak teratur ini, pengguna kesulitan mengetahui pakaian mana yang masih bersih dan siap digunakan, atau mendapati pakaian yang ingin dipakai ternyata dalam kondisi kotor maupun sedang dicuci.

Selama ini, karena tidak adanya pencatatan, penentuan kondisi pakaian dilakukan secara manual menggunakan penglihatan dan penciuman untuk menilai apakah pakaian sudah kotor. Cara manual tersebut kurang efektif karena harus dilakukan satu per satu dan memakan waktu. Berdasarkan alur tersebut—**kegiatan padat → pengelolaan pakaian kurang teratur → sulit mengetahui ketersediaan pakaian → membutuhkan pencatatan**—diperlukan sebuah program pencatatan sederhana untuk memantau status dan ketersediaan pakaian secara lebih terstruktur.

---

## 2. Bukti Tahap Empathize

Berdasarkan pengalaman pribadi dan pengamatan terhadap rekan-rekan di sekitar, ditemukan beberapa permasalahan utama dalam pengelolaan pakaian sehari-hari:

- Ketika kegiatan terlalu padat, pakaian sering diletakkan secara sembarang, baik pakaian bersih maupun kotor. Karena pakaian tercampur, mencari dan memilih baju yang masih bersih memakan waktu lebih lama serta membuat persediaan pakaian bersih tidak diketahui secara pasti.
- Ketika pencatatan pakaian tidak dilakukan dengan baik, pakaian yang seharusnya digunakan untuk acara atau hari tertentu sering kali dalam kondisi tidak siap saat akan dipakai, misalnya sudah kotor, sedang dicuci, atau masih di *laundry*.
- Ketika waktu pencucian pakaian tidak dikelola dengan baik, pakaian kotor sering menumpuk. Jika seluruh pakaian kotor dicuci sekaligus, ketersediaan pakaian yang siap pakai menjadi berkurang dan menimbulkan masalah baru.

---

## 3. Solusi dan Batasan Program

### Solusi Program

Program Sistem Manajemen Pakaian yang telah diimplementasikan membantu pengguna memantau ketersediaan pakaian sehari-hari melalui fitur-fitur berikut:

- **Pencatatan jumlah dan jenis pakaian:** Pengguna dapat memasukkan jumlah serta nama/tipe untuk setiap baju dan celana pada awal program.
- **Penentuan status otomatis:** Program menentukan status pakaian (`Bersih`, `Kotor`, atau `Dicuci`) secara otomatis berdasarkan batas jumlah pemakaian masing-masing kategori.
- **Pencatatan pemakaian harian:** Program mencatat pakaian bersih yang dipakai setiap kali hari dilanjutkan, lalu memperbarui jumlah pemakaian dan statusnya.
- **Pengelolaan pencucian:** Pengguna dapat langsung memindahkan pakaian kotor ke daftar pencucian setelah mencatat pemakaian harian, maupun menyelesaikan pencucian melalui menu khusus hingga status pakaian kembali `Bersih` dengan jumlah pemakaian direset menjadi `0`.
- **Manajemen inventaris lemari:** Pengguna dapat menambah pakaian baru atau menghapus data pakaian yang sudah ada (selama tidak sedang berstatus `Dicuci`).
- **Pencarian pakaian berdasarkan nama:** Pengguna dapat mencari data pakaian tertentu pada kategori baju atau celana berdasarkan nama/tipe pakaian.
- **Pengurutan pakaian berdasarkan jumlah pemakaian:** Pengguna dapat mengurutkan daftar baju atau celana berdasarkan jumlah pemakaian secara menaik (terkecil ke terbesar) maupun menurun (terbesar ke terkecil).

### Batasan Program

- Penentuan status kebersihan pakaian hanya didasarkan pada jumlah pemakaian yang telah ditetapkan di dalam program, bukan berdasarkan kondisi fisik sebenarnya (seperti noda atau bau).
- Sistem menggunakan siklus mingguan berulang dari Senin hingga Minggu, bukan tanggal kalender sebenarnya.
- Program belum menggunakan penyimpanan permanen (seperti file eksternal atau basis data), sehingga seluruh data bersifat sementara dan akan hilang ketika program ditutup.

---

## 4. Algoritma Program

Secara keseluruhan, alur kerja program berjalan sebagai berikut:

1. **Input jumlah dan identitas pakaian:** Program meminta pengguna memasukkan jumlah baju dan jumlah celana yang dimiliki (minimal 1 pakaian secara total, maksimal 100 per kategori), kemudian meminta nama/tipe untuk setiap baju dan celana.
2. **Input jumlah pemakaian awal:** Untuk setiap pakaian yang didaftarkan, program meminta jumlah pemakaian sejak terakhir kali dicuci (tidak boleh bernilai negatif).
3. **Penentuan status awal dan hari awal:** Program secara otomatis menetapkan status awal setiap pakaian (`Bersih` atau `Kotor`) sesuai aturan kategori, lalu meminta pengguna memilih hari awal (Senin–Minggu).
4. **Menampilkan dashboard dan menu utama:** Program menampilkan ringkasan hari aktif serta jumlah pakaian berstatus `Bersih`, `Kotor`, dan `Dicuci` untuk kategori baju dan celana, diikuti oleh 6 pilihan menu utama.
5. **Pemilihan fitur oleh pengguna:** Pengguna memilih fitur yang diinginkan, yaitu melanjutkan hari dan mencatat pemakaian, mengelola pencucian, melihat daftar seluruh pakaian, menambah/menghapus pakaian, melakukan pencarian/pengurutan, atau keluar dari program.
6. **Pemrosesan dan pembaruan data:** Program menjalankan fungsi sesuai pilihan menu, memperbarui data pada array `baju` atau `celana`, lalu kembali menampilkan dashboard terbaru.
7. **Perulangan program:** Langkah 4 hingga 6 terus berulang di dalam perulangan `while` selama pengguna belum memilih menu keluar (`[6] Keluar Program`).

### Aturan Penentuan Status

Program menggunakan ambang batas jumlah pemakaian berikut untuk mengubah status pakaian menjadi `Kotor`:

| Kategori | Batas Pemakaian Sebelum Berstatus Kotor |
| :--- | :--- |
| Baju | 2 kali (`jumlahPemakaian >= 2`) |
| Celana | 3 kali (`jumlahPemakaian >= 3`) |

Angka batas pemakaian di atas merupakan aturan simulasi yang ditetapkan untuk kebutuhan logika program, bukan standar universal kebersihan pakaian.

---

## 5. Rancangan Data

Program merepresentasikan setiap item pakaian menggunakan `struct data` agar atribut yang berbeda tipe data dapat dikelompokkan menjadi satu kesatuan entitas yang rapi dan mudah dikelola.

```c
struct data
{
    char tipe[20];
    int jumlahPemakaian;
    char status[20];
};
```

Fungsi masing-masing atribut pada `struct data` adalah sebagai berikut:

- `tipe`: Menyimpan nama atau jenis pakaian (maksimal 19 karakter + null terminator), misalnya `"Kemeja Putih"` atau `"Jeans Hitam"`.
- `jumlahPemakaian`: Menyimpan jumlah berapa kali pakaian telah dipakai sejak terakhir kali dicuci.
- `status`: Menyimpan kondisi pakaian saat ini, yaitu `"Bersih"`, `"Kotor"`, atau `"Dicuci"`.

Data pakaian dipisahkan ke dalam dua array terpisah di `main()`, yaitu `struct data baju[100]` dan `struct data celana[100]`. Pemisahan ini dilakukan karena baju dan celana memiliki aturan batas pemakaian yang berbeda (2 kali untuk baju dan 3 kali untuk celana), serta mempermudah penyajian dashboard, pencatatan pemakaian harian, pencarian, dan pengurutan per kategori. Masing-masing array memiliki kapasitas maksimal **100 data**.

Dalam operasional program, struktur data ini digunakan pada:

- **Pencatatan pemakaian:** Mengakses elemen berdasarkan nomor pilihan pengguna, menambah nilai `jumlahPemakaian`, dan memperbarui string `status` apabila mencapai batas kategori.
- **Pencarian:** Membaca atribut `tipe` pada setiap elemen array untuk dicocokkan dengan kata kunci yang dicari.
- **Pengurutan:** Membandingkan atribut `jumlahPemakaian` antar elemen dan menukar posisi keseluruhan `struct data` menggunakan variabel sementara.

---

## 6. Pembagian Fungsi

Program dipecah menjadi beberapa fungsi modular berdasarkan tanggung jawabnya masing-masing:

| Kelompok | Fungsi yang Terkait |
| :--- | :--- |
| Pengendali alur utama | `main()` |
| Input dan validasi | `inputJumlah()`, `inputTipe()`, `pencatatanHari()` |
| Tampilan dan informasi | `dashboard()`, `tampilHari()`, `daftarMenu()`, `tampilDaftar()`, `hitungStatus()` |
| Pengelolaan hari dan pemakaian | `lanjutkanHari()`, `catatKategori()`, `catatPemakaian()` |
| Pengelolaan pakaian | `tambahPakaian()`, `hapusPakaian()`, `manajemenLemari()` |
| Pencucian | `detailPencucian()` |
| Searching dan sorting | `samaNama()`, `linearSearch()`, `bubbleSort()`, `cariUrutkan()` |

Pembagian fungsi berdasarkan tanggung jawab ini membuat program jauh lebih terstruktur, mudah dibaca, dan mudah dipelihara. Jika terdapat kesalahan logika pada satu fitur—misalnya pada proses pencucian atau validasi input—perbaikan dapat dilakukan langsung pada fungsi yang bersangkutan tanpa mengganggu bagian kode lainnya. Selain itu, fungsi seperti `tampilDaftar()` dan `hitungStatus()` dapat digunakan kembali di berbagai menu tanpa perlu menulis ulang kode yang sama.

---

## 7. Pemilihan Algoritma Sorting dan Searching

### Linear Search (`linearSearch` & `samaNama`)

Program menggunakan algoritma **Linear Search** untuk mencari pakaian berdasarkan nama/tipe pada kategori yang dipilih (baju atau celana):

- Data diperiksa satu per satu secara berurutan mulai dari indeks awal array (`0`) hingga akhir data (`jumlah - 1`).
- Pencarian mencocokkan input pengguna dengan atribut `tipe` pada setiap elemen.
- Program menggunakan fungsi pembantu `samaNama()` untuk membandingkan nama secara *case-insensitive* (tidak membedakan huruf besar dan huruf kecil).
- Algoritma ini tidak memerlukan data yang sudah terurut terlebih dahulu, sehingga pengguna dapat langsung mencari pakaian kapan saja meskipun data baru ditambahkan atau belum diurutkan.

### Bubble Sort (`bubbleSort`)

Program menggunakan algoritma **Bubble Sort** untuk mengurutkan daftar pakaian pada kategori yang dipilih berdasarkan jumlah pemakaian:

- Nilai yang dibandingkan pada setiap elemen adalah atribut `jumlahPemakaian`.
- Pada setiap langkah iterasi, dua elemen yang bersebelahan (`j` dan `j + 1`) dibandingkan.
- Jika urutannya tidak sesuai dengan pilihan pengguna, posisi kedua elemen `struct data` tersebut ditukar menggunakan variabel sementara.
- Proses perbandingan dan penukaran diulang melalui perulangan bersarang hingga seluruh elemen pada array kategori yang dipilih berada dalam urutan yang benar.
- Program menyediakan dua mode pengurutan, yaitu menaik (pemakaian terkecil ke terbesar) dan menurun (pemakaian terbesar ke terkecil).

**Alasan Pemilihan:** Bubble Sort dipilih karena algoritmanya relatif mudah dipahami dan diimplementasikan. Selain itu, proses pengurutan hanya dijalankan pada satu array kategori yang dipilih (baju atau celana) dengan kapasitas maksimal 100 data, sehingga waktu eksekusi Bubble Sort tetap cepat dan memadai untuk skala data program ini.

---

## 8. Keterbatasan Program

Setelah implementasi selesai dilakukan, terdapat beberapa keterbatasan pada program ini:

- **Penilaian kebersihan berbasis hitungan:** Status pakaian tidak diperiksa melalui sensor atau kondisi fisik sebenarnya, melainkan hanya mengandalkan hitungan jumlah pemakaian.
- **Siklus hari simulasi:** Program menggunakan siklus hari mingguan (Senin–Minggu) tanpa tanggal kalender yang sebenarnya.
- **Penyimpanan sementara:** Data inventaris dan riwayat pemakaian tidak disimpan secara permanen ke dalam file atau basis data, sehingga seluruh data akan hilang saat program berakhir.
- **Tidak ada pencatatan waktu pencucian:** Program tidak mencatat tanggal atau waktu kapan pakaian kotor diserahkan maupun selesai dicuci (misalnya saat dititipkan ke *laundry*).
- **Pencarian dan pengurutan per kategori:** Proses *searching* dan *sorting* hanya dapat dijalankan pada satu kategori pakaian yang dipilih (baju saja atau celana saja), bukan menggabungkan seluruh pakaian secara bersamaan. Selain itu, pencarian menghentikan proses pada kecocokan nama pertama yang persis sama (*exact match*).
