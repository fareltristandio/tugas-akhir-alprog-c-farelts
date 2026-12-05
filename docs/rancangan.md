
Flowchart menggunakan sintaks Mermaid. Simbol yang digunakan:

| Bentuk Mermaid | Fungsi flowchart |
|---|---|
| `([ ... ])` | Terminator: mulai atau selesai |
| `[/ ... /]` | Input/output: membaca atau menampilkan data |
| `[ ... ]` | Process: proses/perhitungan/penugasan |
| `{ ... }` | Decision: pengujian kondisi atau percabangan |
| `-->` | Flowline: arah aliran proses |

Setiap flowchart fungsi dapat dibaca sebagai subproses yang dipanggil dari flowchart utama.

## 23. Flowchart program utama

```mermaid
flowchart TD
    A([Mulai]) --> B[Inisialisasi lanjut = 1]
    B --> C[/Input jumlah baju dan celana/]
    C --> D[Proses inputJumlah]
    D --> E[/Input data baju/]
    E --> F[Proses inputTipe baju]
    F --> G[/Input data celana/]
    G --> H[Proses inputTipe celana]
    H --> I[/Pilih hari awal/]
    I --> J[Proses pencatatanHari]
    J --> K{lanjut = 1?}
    K -- Tidak --> Z([Selesai])
    K -- Ya --> L[Tampilkan dashboard]
    L --> M[/Tampilkan dan baca menu/]
    M --> N{Pilihan menu}
    N -- 1 --> O[lanjutkanHari]
    O --> P[catatPemakaian]
    P --> K
    N -- 2 --> Q[detailPencucian]
    Q --> K
    N -- 3 --> R[Tampilkan daftar baju]
    R --> S[Tampilkan daftar celana]
    S --> T[/Input angka untuk kembali/]
    T --> K
    N -- 4 --> U[manajemenLemari]
    U --> K
    N -- 5 --> V[cariUrutkan]
    V --> K
    N -- 6 --> W[/Tampilkan pesan program selesai/]
    W --> X[lanjut = 0]
    X --> K
```

## 24. Flowchart validasi jumlah pakaian (`inputJumlah`)

```mermaid
flowchart TD
    A([Mulai inputJumlah]) --> B[/Input jumlah baju/]
    B --> C[/Input jumlah celana/]
    C --> D{Ada jumlah negatif?}
    D -- Ya --> G[/Tampilkan jumlah tidak valid/]
    D -- Tidak --> E{Ada jumlah lebih dari 100?}
    E -- Ya --> G
    E -- Tidak --> F{Keduanya sama dengan 0?}
    F -- Ya --> G
    F -- Tidak --> H([Selesai inputJumlah])
    G --> B
```

## 25. Flowchart input data pakaian (`inputTipe`)

```mermaid
flowchart TD
    A([Mulai inputTipe]) --> B[i = 0]
    B --> C{i < jumlah?}
    C -- Tidak --> Z([Selesai inputTipe])
    C -- Ya --> D{jenis = 1?}
    D -- Ya --> E[/Input tipe baju/]
    D -- Tidak --> F[/Input nama celana/]
    E --> G[/Input jumlah pemakaian/]
    F --> G
    G --> H{Jumlah pemakaian < 0?}
    H -- Ya --> I[/Tampilkan pesan jumlah tidak boleh negatif/]
    I --> G
    H -- Tidak --> J{jenis = 1?}
    J -- Ya --> K[batas = 2]
    J -- Tidak --> L[batas = 3]
    K --> M{Jumlah pemakaian >= batas?}
    L --> M
    M -- Ya --> N[status = Kotor]
    M -- Tidak --> O[status = Bersih]
    N --> P[i = i + 1]
    O --> P
    P --> C
```

## 26. Flowchart pencatatan hari awal (`pencatatanHari`)

```mermaid
flowchart TD
    A([Mulai pencatatanHari]) --> B[/Tampilkan pilihan hari 1 sampai 7/]
    B --> C[/Input hari/]
    C --> D{hari < 1 atau hari > 7?}
    D -- Ya --> E[/Tampilkan hari tidak valid/]
    E --> B
    D -- Tidak --> F([Selesai pencatatanHari])
```

## 27. Flowchart menghitung status (`hitungStatus`)

```mermaid
flowchart TD
    A([Mulai hitungStatus]) --> B[total = 0 dan i = 0]
    B --> C{i < jumlah?}
    C -- Tidak --> H[/Kembalikan total/]
    H --> I([Selesai])
    C -- Ya --> D{status pakaian ke-i sama dengan status yang dicari?}
    D -- Ya --> E[total = total + 1]
    D -- Tidak --> F[i = i + 1]
    E --> F
    F --> C
```

## 28. Flowchart melanjutkan hari (`lanjutkanHari`)

```mermaid
flowchart TD
    A([Mulai lanjutkanHari]) --> B[hari = hari + 1]
    B --> C{hari > 7?}
    C -- Ya --> D[hari = 1]
    C -- Tidak --> E[Tampilkan nama hari]
    D --> E
    E --> F([Selesai])
```

## 29. Flowchart pencatatan pemakaian (`catatKategori`)

```mermaid
flowchart TD
    A([Mulai catatKategori]) --> B[Hitung jumlah pakaian berstatus Bersih]
    B --> C[Inisialisasi semua sudahDipilih = 0]
    C --> D[Tampilkan daftar pakaian]
    D --> E{Jumlah pakaian bersih = 0?}
    E -- Ya --> F[/Tampilkan tidak ada pakaian bersih/]
    F --> Z([Selesai])
    E -- Tidak --> G[/Input jumlah pakaian yang digunakan/]
    G --> H{Jumlah < 0 atau jumlah > jumlah bersih?}
    H -- Ya --> I[/Tampilkan jumlah tidak valid/]
    I --> G
    H -- Tidak --> J[i = 0]
    J --> K{i < jumlah digunakan?}
    K -- Tidak --> Z
    K -- Ya --> L[valid = 1]
    L --> M[/Input nomor pakaian/]
    M --> N{Nomor di luar rentang 1 sampai jumlah?}
    N -- Ya --> O[/Tampilkan nomor tidak valid/]
    O --> P[valid = 0]
    N -- Tidak --> Q{Status pakaian bukan Bersih?}
    Q -- Ya --> R[/Tampilkan pakaian tidak bersih/]
    R --> P
    Q -- Tidak --> S{Pakaian sudah dipilih?}
    S -- Ya --> T[/Tampilkan pakaian sudah dipilih/]
    T --> P
    S -- Tidak --> U[valid tetap 1]
    P --> V{valid = 0?}
    V -- Ya --> L
    V -- Tidak --> W[index = nomor - 1]
    U --> W
    W --> X[sudahDipilih index = 1]
    X --> Y[tambah jumlah pemakaian]
    Y --> AA{Jumlah pemakaian >= batas?}
    AA -- Ya --> AB[status = Kotor]
    AA -- Tidak --> AC[i = i + 1]
    AB --> AC
    AC --> K
```

## 30. Flowchart proses pencatatan pemakaian (`catatPemakaian`)

```mermaid
flowchart TD
    A([Mulai catatPemakaian]) --> B[Catat kategori baju dengan batas 2]
    B --> C[Catat kategori celana dengan batas 3]
    C --> D[/Tampilkan pencatatan berhasil/]
    D --> E[Hitung total pakaian berstatus Kotor]
    E --> F{Total kotor = 0?}
    F -- Ya --> G[/Tampilkan tidak ada pakaian kotor/]
    G --> Z([Selesai])
    F -- Tidak --> H[/Tanyakan apakah pakaian kotor ingin dicuci/]
    H --> I[/Input konfirmasi/]
    I --> J{Konfirmasi = 1 atau 2?}
    J -- Tidak --> K[/Tampilkan pilihan tidak valid/]
    K --> H
    J -- Ya --> L{Konfirmasi = 1?}
    L -- Tidak --> M[/Tampilkan pencucian ditunda/]
    M --> Z
    L -- Ya --> N[Ubah seluruh status Kotor pada baju menjadi Dicuci]
    N --> O[Ubah seluruh status Kotor pada celana menjadi Dicuci]
    O --> P[/Tampilkan daftar baju dan celana/]
    P --> Z
```

## 31. Flowchart pengelolaan pencucian (`detailPencucian`)

```mermaid
flowchart TD
    A([Mulai detailPencucian]) --> B[Tampilkan daftar baju dan celana]
    B --> C[/Tampilkan menu pencucian dan input pilihan/]
    C --> D{Pilihan = 1?}
    D -- Ya --> E[Hitung jumlah pakaian berstatus Dicuci]
    E --> F{Total Dicuci = 0?}
    F -- Ya --> G[/Tampilkan tidak ada pakaian yang sedang dicuci/]
    G --> Z([Selesai])
    F -- Tidak --> H[Untuk setiap baju berstatus Dicuci: pemakaian = 0 dan status = Bersih]
    H --> I[Untuk setiap celana berstatus Dicuci: pemakaian = 0 dan status = Bersih]
    I --> J[/Tampilkan pencucian selesai/]
    J --> Z
    D -- Tidak --> K{Pilihan = 2?}
    K -- Ya --> L[Hitung jumlah pakaian berstatus Kotor]
    L --> M{Total Kotor = 0?}
    M -- Ya --> N[/Tampilkan tidak ada pakaian kotor/]
    N --> Z
    M -- Tidak --> O[Ubah seluruh status Kotor pada baju menjadi Dicuci]
    O --> P[Ubah seluruh status Kotor pada celana menjadi Dicuci]
    P --> Q[/Tampilkan pencucian dimulai/]
    Q --> Z
    K -- Tidak --> R{Pilihan = 3?}
    R -- Ya --> Z
    R -- Tidak --> S[/Tampilkan pilihan tidak valid/]
    S --> Z
```

## 32. Flowchart tambah pakaian (`tambahPakaian`)

```mermaid
flowchart TD
    A([Mulai tambahPakaian]) --> B{Jumlah data >= 100?}
    B -- Ya --> C[/Tampilkan kapasitas penuh/]
    C --> Z([Selesai])
    B -- Tidak --> D[/Input nama pakaian baru/]
    D --> E[Set jumlah pemakaian = 0]
    E --> F[Set status = Bersih]
    F --> G[Tambah jumlah data sebesar 1]
    G --> H[/Tampilkan data berhasil ditambahkan/]
    H --> Z
```

## 33. Flowchart hapus pakaian (`hapusPakaian`)

```mermaid
flowchart TD
    A([Mulai hapusPakaian]) --> B{Jumlah data = 0?}
    B -- Ya --> C[/Tampilkan belum ada pakaian/]
    C --> Z([Selesai])
    B -- Tidak --> D[Tampilkan daftar pakaian]
    D --> E[/Input nomor pakaian yang dihapus/]
    E --> F{Nomor < 1 atau nomor > jumlah?}
    F -- Ya --> G[/Tampilkan nomor tidak valid/]
    G --> Z
    F -- Tidak --> H[index = nomor - 1]
    H --> I{Status pakaian = Dicuci?}
    I -- Ya --> J[/Tampilkan pakaian sedang dicuci dan tidak dapat dihapus/]
    J --> Z
    I -- Tidak --> K[Geser data setelah index satu posisi ke kiri]
    K --> L[Kurangi jumlah data sebesar 1]
    L --> M[/Tampilkan berhasil dihapus/]
    M --> Z
```

## 34. Flowchart manajemen lemari (`manajemenLemari`)

```mermaid
flowchart TD
    A([Mulai manajemenLemari]) --> B[/Tampilkan menu manajemen dan input pilihan/]
    B --> C{Pilihan}
    C -- 1 --> D[ tambahPakaian untuk baju ]
    C -- 2 --> E[ tambahPakaian untuk celana ]
    C -- 3 --> F[ hapusPakaian untuk baju ]
    C -- 4 --> G[ hapusPakaian untuk celana ]
    C -- 5 --> H[Kembali tanpa perubahan]
    C -- Selain 1 sampai 5 --> I[/Tampilkan pilihan tidak valid/]
    D --> Z([Selesai])
    E --> Z
    F --> Z
    G --> Z
    H --> Z
    I --> Z
```

## 35. Flowchart pencarian linear (`linearSearch`)

```mermaid
flowchart TD
    A([Mulai linearSearch]) --> B{Jumlah data = 0?}
    B -- Ya --> C[/Tampilkan belum ada data/]
    C --> Z([Selesai])
    B -- Tidak --> D[/Input nama pakaian yang dicari/]
    D --> E[ditemukan = 0 dan i = 0]
    E --> F{i < jumlah?}
    F -- Tidak --> K{ditemukan = 0?}
    K -- Ya --> L[/Tampilkan data tidak ditemukan/]
    K -- Tidak --> Z
    L --> Z
    F -- Ya --> G[Bandingkan nama dengan samaNama]
    G --> H{Nama sama?}
    H -- Ya --> I[/Tampilkan data pakaian ditemukan/]
    I --> J[ditemukan = 1]
    J --> Z
    H -- Tidak --> M[i = i + 1]
    M --> F
```

## 36. Flowchart pembanding nama (`samaNama`)

```mermaid
flowchart TD
    A([Mulai samaNama]) --> B[i = 0]
    B --> C{Karakter a dan b belum mencapai akhir?}
    C -- Tidak --> J{Kedua karakter akhir bersamaan?}
    J -- Ya --> K[/Kembalikan 1/]
    J -- Tidak --> L[/Kembalikan 0/]
    K --> Z([Selesai])
    L --> Z
    C -- Ya --> D[Ambil karakter a dan b pada indeks i]
    D --> E{Karakter a huruf kapital?}
    E -- Ya --> F[Ubah karakter a menjadi huruf kecil]
    E -- Tidak --> G
    F --> G{Karakter b huruf kapital?}
    G -- Ya --> H[Ubah karakter b menjadi huruf kecil]
    G -- Tidak --> I
    H --> I{Kedua karakter berbeda?}
    I -- Ya --> L
    I -- Tidak --> M[i = i + 1]
    M --> C
```

## 37. Flowchart Bubble Sort (`bubbleSort`)

```mermaid
flowchart TD
    A([Mulai bubbleSort]) --> B{Jumlah data = 0?}
    B -- Ya --> C[/Tampilkan belum ada data/]
    C --> Z([Selesai])
    B -- Tidak --> D[i = 0]
    D --> E{i < jumlah - 1?}
    E -- Tidak --> N{urutan = 1?}
    E -- Ya --> F[j = 0]
    F --> G{j < jumlah - i - 1?}
    G -- Tidak --> M[i = i + 1]
    M --> E
    G -- Ya --> H{urutan = 1 dan data j > data j+1?}
    H -- Ya --> I[Tukar seluruh data j dan data j+1]
    H -- Tidak --> J{urutan = 2 dan data j < data j+1?}
    J -- Ya --> I
    J -- Tidak --> K[Tidak ada pertukaran]
    I --> L[j = j + 1]
    K --> L
    L --> G
    N -- Ya --> O[/Tampilkan urutan terkecil ke terbesar/]
    N -- Tidak --> P[/Tampilkan urutan terbesar ke terkecil/]
    O --> Q[Tampilkan daftar hasil sorting]
    P --> Q
    Q --> Z
```

## 38. Flowchart menu searching dan sorting (`cariUrutkan`)

```mermaid
flowchart TD
    A([Mulai cariUrutkan]) --> B[/Tampilkan menu searching sorting dan input pilihan/]
    B --> C{Pilihan = 3?}
    C -- Ya --> Z([Selesai])
    C -- Tidak --> D{Pilihan = 1 atau 2?}
    D -- Tidak --> E[/Tampilkan pilihan tidak valid/]
    E --> Z
    D -- Ya --> F[/Tampilkan kategori dan input kategori/]
    F --> G{Kategori = 1?}
    G -- Ya --> H[pakaian = baju, jumlah = jumlahBaju, jenis = BAJU]
    G -- Tidak --> I{Kategori = 2?}
    I -- Ya --> J[pakaian = celana, jumlah = jumlahCelana, jenis = CELANA]
    I -- Tidak --> K[/Tampilkan kategori tidak valid/]
    K --> Z
    H --> L{Pilihan = 1?}
    J --> L
    L -- Ya --> M[CALL linearSearch]
    M --> Z
    L -- Tidak --> N[/Tampilkan pilihan urutan dan input urutan/]
    N --> O{Urutan = 1 atau 2?}
    O -- Ya --> P[CALL bubbleSort]
    O -- Tidak --> Q[/Tampilkan pilihan urutan tidak valid/]
    P --> Z
    Q --> Z
```

---

# BAGIAN C — RINGKASAN ALUR DAN PEMETAAN FUNGSI

## 39. Pemetaan menu utama

| Pilihan | Nama menu | Fungsi yang dipanggil | Hasil utama |
|---:|---|---|---|
| 1 | Lanjutkan Hari | `lanjutkanHari`, `catatPemakaian` | Hari bertambah dan pemakaian pakaian dicatat |
| 2 | Detail Pencucian | `detailPencucian` | Memulai atau menyelesaikan pencucian |
| 3 | Detail Seluruh Pakaian | `tampilDaftar` | Menampilkan daftar baju dan celana |
| 4 | Tambah/Hapus Pakaian | `manajemenLemari` | Mengelola data inventaris |
| 5 | Searching dan Sorting | `cariUrutkan` | Mencari atau mengurutkan data |
| 6 | Keluar Program | — | Mengakhiri perulangan utama |

## 40. Pemetaan fungsi pendukung

| Fungsi | Peran |
|---|---|
| `inputJumlah` | Memvalidasi jumlah awal baju dan celana |
| `inputTipe` | Menginput nama, jumlah pemakaian, dan status awal pakaian |
| `pencatatanHari` | Memvalidasi hari awal |
| `tampilHari` | Mengubah angka hari menjadi nama hari |
| `hitungStatus` | Menghitung jumlah pakaian berdasarkan status |
| `tampilDaftar` | Menampilkan seluruh data dalam satu kategori |
| `dashboard` | Menampilkan hari dan ringkasan status inventaris |
| `daftarMenu` | Menampilkan dan memvalidasi menu utama |
| `lanjutkanHari` | Menambah hari dan mengembalikan Minggu ke Senin |
| `catatKategori` | Mencatat pemakaian untuk satu kategori pakaian |
| `catatPemakaian` | Mengelola pencatatan pemakaian baju dan celana |
| `detailPencucian` | Mengelola status pakaian yang dicuci |
| `tambahPakaian` | Menambahkan satu data pakaian |
| `hapusPakaian` | Menghapus data pakaian dengan validasi |
| `manajemenLemari` | Menyediakan menu tambah/hapus baju atau celana |
| `samaNama` | Membandingkan dua nama tanpa membedakan kapitalisasi |
| `linearSearch` | Mencari nama pakaian secara berurutan |
| `bubbleSort` | Mengurutkan data berdasarkan jumlah pemakaian |
| `cariUrutkan` | Mengatur pilihan pencarian/pengurutan dan kategori |

## 41. Catatan penting saat menggambar ulang flowchart

1. **Input/output** harus memakai simbol jajar genjang. Contohnya membaca jumlah baju, memasukkan nama pakaian, dan menampilkan pesan.
2. **Proses** harus memakai persegi panjang. Contohnya `total ← total + 1`, mengubah status, menukar data, dan menaikkan indeks.
3. **Keputusan** harus memakai belah ketupat. Contohnya memeriksa `jumlah < 0`, `pilihan = 1`, atau `status = "Dicuci"`.
4. **Mulai dan selesai** harus memakai terminator berbentuk oval atau kapsul.
5. Setiap cabang keputusan diberi label **Ya/Tidak** atau nilai pilihan yang sesuai.
6. Panah harus menunjukkan arah aliran dengan jelas. Untuk validasi, alur dari kondisi tidak valid kembali ke simbol input.
7. Panggilan fungsi dapat digambarkan sebagai predefined process/subprocess jika standar simbol yang digunakan di kelas mengharuskannya. Flowchart fungsi tersebut kemudian ditampilkan terpisah.
8. Flowchart utama tidak perlu memuat seluruh detail perulangan internal setiap fungsi. Gunakan flowchart subproses agar diagram utama tidak terlalu padat.

## 42. Catatan kesesuaian dengan kode sumber

- Program mengubah status menjadi `Kotor` ketika jumlah pemakaian mencapai batas kategori.
- Pakaian yang dipilih untuk dipakai harus berstatus `Bersih`, dan satu item tidak boleh dipilih dua kali dalam satu proses pemakaian.
- Pada pilihan mencuci dari proses pencatatan pemakaian, semua pakaian berstatus `Kotor` diubah menjadi `Dicuci`.
- Pada menu detail pencucian, pilihan menyelesaikan pencucian mengubah pakaian berstatus `Dicuci` menjadi `Bersih` dan mengatur jumlah pemakaiannya menjadi 0.
- Fungsi penghapusan melarang penghapusan pakaian yang sedang berstatus `Dicuci`.
- Sorting mengubah urutan record di array secara langsung. Dengan demikian, hasil pengurutan memengaruhi urutan data yang ditampilkan berikutnya.
- Validasi pilihan menu utama dilakukan di `daftarMenu`. Sebaliknya, menu di dalam `detailPencucian`, `manajemenLemari`, dan `cariUrutkan` memiliki penanganan validasi sesuai kondisi masing-masing di kode sumber.

---
