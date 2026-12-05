# Rancangan Program Sistem Manajemen Pakaian

## 1. Gambaran Umum Rancangan

Program Sistem Manajemen Pakaian merupakan program berbasis terminal yang dirancang untuk membantu pengguna mengelola inventaris baju dan celana berdasarkan jumlah pemakaian serta status pencuciannya.

Program menggunakan bahasa C dengan konsep dasar berupa input-output, variabel, percabangan, perulangan, fungsi, pointer, array, dan `struct`. Program juga menerapkan algoritma Linear Search untuk pencarian nama pakaian dan Bubble Sort untuk mengurutkan jumlah pemakaian.

Secara umum, program memiliki alur sebagai berikut:

1. Pengguna memasukkan jumlah awal baju dan celana.
2. Pengguna memasukkan nama serta jumlah pemakaian setiap pakaian.
3. Program menentukan status awal pakaian berdasarkan batas pemakaian.
4. Pengguna menentukan hari awal pengelolaan.
5. Program menampilkan dashboard dan menu utama.
6. Pengguna dapat menjalankan fitur pencatatan pemakaian, pengelolaan pencucian, melihat daftar pakaian, mengelola inventaris, serta melakukan searching dan sorting.
7. Program terus berjalan hingga pengguna memilih menu keluar.

Batas pemakaian yang diterapkan adalah 2 kali untuk baju dan 3 kali untuk celana. Jika jumlah pemakaian mencapai batas tersebut, status pakaian berubah menjadi Kotor.

---

## 2. Flowchart Program Terintegrasi

Flowchart berikut menggambarkan keseluruhan alur program mulai dari input awal hingga program berakhir. Seluruh menu utama dan proses penting di dalam fungsi ditampilkan dalam satu diagram.

```mermaid
flowchart TD
    A([MULAI]) --> B[/Input jumlah baju dan celana/]
    B --> C{Jumlah valid?}
    C -- Tidak --> B
    C -- Ya --> D[Inisialisasi input data baju]

    D --> E{i < jumlah baju?}
    E -- Ya --> F[/Input nama baju dan jumlah pemakaian/]
    F --> G{Jumlah pemakaian >= 0?}
    G -- Tidak --> F
    G -- Ya --> H{Jumlah pemakaian >= 2?}
    H -- Ya --> I[Status baju = Kotor]
    H -- Tidak --> J[Status baju = Bersih]
    I --> K[i = i + 1]
    J --> K
    K --> E
    E -- Tidak --> L[Inisialisasi input data celana]

    L --> M{j < jumlah celana?}
    M -- Ya --> N[/Input nama celana dan jumlah pemakaian/]
    N --> O{Jumlah pemakaian >= 0?}
    O -- Tidak --> N
    O -- Ya --> P{Jumlah pemakaian >= 3?}
    P -- Ya --> Q[Status celana = Kotor]
    P -- Tidak --> R[Status celana = Bersih]
    Q --> S[j = j + 1]
    R --> S
    S --> M
    M -- Tidak --> T[/Input hari awal 1-7/]

    T --> U{Hari berada pada rentang 1-7?}
    U -- Tidak --> T
    U -- Ya --> V[ Tampilkan dashboard dan status inventaris ]

    V --> W[/Tampilkan dan input pilihan menu utama/]
    W --> X{Pilihan 1-6?}
    X -- Tidak --> W

    X -- "1. Lanjutkan Hari" --> Y[Tambah hari satu langkah]
    Y --> Z{Hari > 7?}
    Z -- Ya --> AA[Hari = 1]
    Z -- Tidak --> AB[Hari tetap]
    AA --> AC
    AB --> AC

    subgraph PEMAKAIAN["PROSES PENCATATAN PEMAKAIAN"]
        AC[Catat pemakaian baju]
        AC --> AD[Hitung dan tampilkan baju Bersih]
        AD --> AE{Ada baju Bersih?}
        AE -- Tidak --> AK
        AE -- Ya --> AF[/Input jumlah baju yang digunakan/]
        AF --> AG{Jumlah antara 0 dan total Bersih?}
        AG -- Tidak --> AF
        AG -- Ya --> AH{Masih ada pakaian yang harus dipilih?}
        AH -- Ya --> AI[/Input nomor baju/]
        AI --> AJ{Nomor valid, status Bersih, dan belum dipilih?}
        AJ -- Tidak --> AI
        AJ -- Ya --> AL[Tambah jumlah pemakaian baju]
        AL --> AM{Pemakaian mencapai 2?}
        AM -- Ya --> AN[Status baju = Kotor]
        AM -- Tidak --> AO[Status tetap Bersih]
        AN --> AP[Tandai pakaian sudah dipilih]
        AO --> AP
        AP --> AQ[Tambah penghitung pilihan]
        AQ --> AH
        AH -- Tidak --> AK[Catat pemakaian celana]

        AK --> AR[Hitung dan tampilkan celana Bersih]
        AR --> AS{Ada celana Bersih?}
        AS -- Tidak --> AY
        AS -- Ya --> AT[/Input jumlah celana yang digunakan/]
        AT --> AU{Jumlah antara 0 dan total Bersih?}
        AU -- Tidak --> AT
        AU -- Ya --> AV{Masih ada pakaian yang harus dipilih?}
        AV -- Ya --> AW[/Input nomor celana/]
        AW --> AX{Nomor valid, status Bersih, dan belum dipilih?}
        AX -- Tidak --> AW
        AX -- Ya --> AZ[Tambah jumlah pemakaian celana]
        AZ --> BA{Pemakaian mencapai 3?}
        BA -- Ya --> BB[Status celana = Kotor]
        BA -- Tidak --> BC[Status tetap Bersih]
        BB --> BD[Tandai pakaian sudah dipilih]
        BC --> BD
        BD --> BE[Tambah penghitung pilihan]
        BE --> AV
        AV -- Tidak --> AY

        AY --> BF[Hitung total pakaian Kotor]
        BF --> BG{Ada pakaian Kotor?}
        BG -- Tidak --> BH[Proses pencatatan selesai]
        BG -- Ya --> BI[/Konfirmasi ingin mencuci: 1 Ya atau 2 Tidak/]
        BI --> BJ{Pilihan valid?}
        BJ -- Tidak --> BI
        BJ -- Ya --> BK{Pilihan = 1?}
        BK -- Ya --> BL[Ubah seluruh status Kotor menjadi Dicuci]
        BL --> BM[Tampilkan daftar pakaian]
        BK -- Tidak --> BN[Tampilkan pencucian ditunda]
        BM --> BH
        BN --> BH
    end

    BH --> V

    X -- "2. Detail Pencucian" --> CA[Tampilkan daftar baju dan celana]

    subgraph PENCUCIAN["PROSES PENGELOLAAN PENCUCIAN"]
        CA --> CB[/Input pilihan pencucian/]
        CB --> CC{Pilihan = 1?}
        CC -- Ya --> CD[Hitung pakaian berstatus Dicuci]
        CD --> CE{Ada pakaian Dicuci?}
        CE -- Tidak --> CF[Tampilkan tidak ada pakaian Dicuci]
        CE -- Ya --> CG[Ubah status Dicuci menjadi Bersih]
        CG --> CH[Atur jumlah pemakaian menjadi 0]
        CH --> CI[Tampilkan pencucian selesai]
        CC -- Tidak --> CJ{Pilihan = 2?}
        CJ -- Ya --> CK[Hitung pakaian berstatus Kotor]
        CK --> CL{Ada pakaian Kotor?}
        CL -- Tidak --> CM[Tampilkan tidak ada pakaian Kotor]
        CL -- Ya --> CN[Ubah status Kotor menjadi Dicuci]
        CN --> CO[Tampilkan pencucian dimulai]
        CJ -- Tidak --> CP{Pilihan = 3?}
        CP -- Ya --> CQ[Kembali ke dashboard]
        CP -- Tidak --> CR[Tampilkan pilihan tidak valid]
        CF --> CQ
        CI --> CQ
        CM --> CQ
        CO --> CQ
        CR --> CQ
    end

    CQ --> V

    X -- "3. Detail Seluruh Pakaian" --> DA[Tampilkan daftar baju]
    DA --> DB[Tampilkan daftar celana]
    DB --> DC[/Input angka untuk kembali/]
    DC --> V

    X -- "4. Tambah/Hapus Pakaian" --> EA[/Tampilkan dan input menu manajemen inventaris/]

    subgraph INVENTARIS["PROSES MANAJEMEN INVENTARIS"]
        EA --> EB{Pilihan menu}
        EB -- "1. Tambah Baju" --> EC[Periksa kapasitas array baju]
        EB -- "2. Tambah Celana" --> ED[Periksa kapasitas array celana]
        EB -- "3. Hapus Baju" --> EE[Periksa jumlah data baju]
        EB -- "4. Hapus Celana" --> EF[Periksa jumlah data celana]
        EB -- "5. Kembali" --> EG[Kembali ke dashboard]
        EB -- Lainnya --> EH[Tampilkan pilihan tidak valid]

        EC --> EI{Kapasitas baju < 100?}
        EI -- Tidak --> EJ[Tampilkan kapasitas penuh]
        EI -- Ya --> EK[/Input nama baju baru/]
        EK --> EL[Set pemakaian = 0 dan status = Bersih]
        EL --> EM[Tambah jumlah data baju]

        ED --> EN{Kapasitas celana < 100?}
        EN -- Tidak --> EO[Tampilkan kapasitas penuh]
        EN -- Ya --> EP[/Input nama celana baru/]
        EP --> EQ[Set pemakaian = 0 dan status = Bersih]
        EQ --> ER[Tambah jumlah data celana]

        EE --> ES{Data baju tersedia?}
        ES -- Tidak --> ET[Tampilkan belum ada data]
        ES -- Ya --> EU[Tampilkan daftar baju dan input nomor]
        EU --> EV{Nomor valid?}
        EV -- Tidak --> EW[Tampilkan nomor tidak valid]
        EV -- Ya --> EX{Status pakaian Dicuci?}
        EX -- Ya --> EY[Tolak penghapusan]
        EX -- Tidak --> EZ[Geser elemen array ke kiri]
        EZ --> FA[Kurangi jumlah data baju]

        EF --> FB{Data celana tersedia?}
        FB -- Tidak --> FC[Tampilkan belum ada data]
        FB -- Ya --> FD[Tampilkan daftar celana dan input nomor]
        FD --> FE{Nomor valid?}
        FE -- Tidak --> FF[Tampilkan nomor tidak valid]
        FE -- Ya --> FG{Status pakaian Dicuci?}
        FG -- Ya --> FH[Tolak penghapusan]
        FG -- Tidak --> FI[Geser elemen array ke kiri]
        FI --> FJ[Kurangi jumlah data celana]

        EJ --> EG
        EM --> EG
        EO --> EG
        ER --> EG
        ET --> EG
        EW --> EG
        EY --> EG
        FA --> EG
        FC --> EG
        FF --> EG
        FH --> EG
        FJ --> EG
        EH --> EG
    end

    EG --> V

    X -- "5. Searching dan Sorting" --> GA[/Tampilkan dan input pilihan searching atau sorting/]

    subgraph CARI_URUT["PROSES SEARCHING DAN SORTING"]
        GA --> GB{Pilihan = 3?}
        GB -- Ya --> GC[Kembali ke dashboard]
        GB -- Tidak --> GD{Pilihan = 1 atau 2?}
        GD -- Tidak --> GE[Tampilkan pilihan tidak valid]
        GD -- Ya --> GF[/Pilih kategori baju atau celana/]
        GF --> GG{Kategori valid?}
        GG -- Tidak --> GE
        GG -- Ya --> GH{Pilihan = 1?}

        GH -- Ya --> GI{Data kategori tersedia?}
        GI -- Tidak --> GJ[Tampilkan belum ada data]
        GI -- Ya --> GK[/Input nama pakaian yang dicari/]
        GK --> GL[Periksa data satu per satu dengan samaNama]
        GL --> GM{Nama ditemukan?}
        GM -- Ya --> GN[Tampilkan data pakaian ditemukan]
        GM -- Tidak --> GO[Tampilkan data tidak ditemukan]

        GH -- Tidak --> GP[/Input urutan sorting: 1 atau 2/]
        GP --> GQ{Pilihan urutan valid?}
        GQ -- Tidak --> GR[Tampilkan urutan tidak valid]
        GQ -- Ya --> GS{Data kategori tersedia?}
        GS -- Tidak --> GT[Tampilkan belum ada data]
        GS -- Ya --> GU[Bandingkan jumlah pemakaian bersebelahan]
        GU --> GV{Perlu ditukar?}
        GV -- Ya --> GW[Tukar seluruh record struct]
        GV -- Tidak --> GX[Lanjutkan pemeriksaan]
        GW --> GX
        GX --> GY{Seluruh iterasi selesai?}
        GY -- Tidak --> GU
        GY -- Ya --> GZ[Tampilkan hasil sorting]
        GZ --> HA[Tampilkan daftar pakaian terurut]

        GJ --> GC
        GN --> GC
        GO --> GC
        GE --> GC
        GR --> GC
        GT --> GC
        HA --> GC
    end

    GC --> V

    X -- "6. Keluar Program" --> IA[Tampilkan pesan program selesai]
    IA --> IB[Set lanjut = 0]
    IB --> IC{lanjut = 1?}
    IC -- Tidak --> ID([SELESAI])
```

**Keterangan flowchart:**

- Input jumlah baju dan celana harus berada pada rentang 0–100, tetapi keduanya tidak boleh sama-sama bernilai 0.
- Input jumlah pemakaian awal tidak boleh negatif.
- Status awal baju ditentukan berdasarkan batas 2 kali pemakaian, sedangkan celana berdasarkan batas 3 kali pemakaian.
- Hari menggunakan indeks 1–7. Jika hari melewati Minggu, program kembali ke Senin.
- Pada pencatatan pemakaian, pakaian yang dipilih harus berstatus Bersih dan tidak boleh dipilih dua kali dalam satu proses.
- Pakaian yang mencapai batas pemakaian berubah menjadi Kotor.
- Pakaian Kotor dapat dipindahkan menjadi Dicuci. Setelah pencucian selesai, status menjadi Bersih dan jumlah pemakaian kembali menjadi 0.
- Pakaian berstatus Dicuci tidak dapat dihapus.
- Linear Search mencari nama pakaian dengan pencocokan nama yang tidak membedakan huruf kapital dan kecil.
- Bubble Sort mengurutkan berdasarkan jumlah pemakaian, baik dari terkecil ke terbesar maupun sebaliknya.
- Pilihan menu utama divalidasi berulang. Beberapa submenu hanya menampilkan pesan ketika pilihan tidak valid, lalu kembali ke dashboard.

---

## 3. Rancangan Struktur Data (`struct`)

### 3.1 Deklarasi struktur

Struktur data yang digunakan dalam program adalah:

```c
struct data
{
    char tipe[20];
    int jumlahPemakaian;
    char status[20];
};
```

Struktur `data` digunakan untuk merepresentasikan satu item pakaian, baik baju maupun celana.

### 3.2 Penjelasan atribut

| Atribut | Tipe Data | Keterangan |
|---|---|---|
| `tipe` | `char[20]` | Menyimpan nama atau tipe pakaian. |
| `jumlahPemakaian` | `int` | Menyimpan jumlah pemakaian pakaian sejak terakhir dicuci. |
| `status` | `char[20]` | Menyimpan status pakaian, yaitu Bersih, Kotor, atau Dicuci. |

Kapasitas `char[20]` menyediakan ruang maksimal 19 karakter untuk teks, karena satu karakter digunakan sebagai penanda akhir string (`'\0'`).

### 3.3 Array yang digunakan

```c
struct data baju[100];
struct data celana[100];
```

Program menggunakan dua array dengan tipe struktur yang sama:

- `baju[100]` digunakan untuk menyimpan maksimal 100 data baju.
- `celana[100]` digunakan untuk menyimpan maksimal 100 data celana.

Dengan demikian, kapasitas keseluruhan program adalah maksimal 200 data pakaian, terdiri dari 100 baju dan 100 celana.

Kedua array dikelola secara terpisah. Oleh karena itu, proses pencarian dan pengurutan dilakukan berdasarkan kategori yang dipilih pengguna.

### 3.4 Contoh isi satu record

| Atribut | Contoh Nilai |
|---|---|
| `tipe` | `"Kemeja"` |
| `jumlahPemakaian` | `1` |
| `status` | `"Bersih"` |

Hubungan atribut dengan proses program:

- `inputTipe()` mengisi nama, jumlah pemakaian, dan status awal pakaian.
- `catatKategori()` menambah jumlah pemakaian dan mengubah status menjadi Kotor jika mencapai batas.
- `catatPemakaian()` dapat memindahkan status Kotor menjadi Dicuci.
- `detailPencucian()` dapat mengubah status Dicuci menjadi Bersih serta mengatur jumlah pemakaian menjadi 0.
- `tambahPakaian()` menambahkan record baru dengan jumlah pemakaian 0 dan status Bersih.
- `hapusPakaian()` menghapus record dari array dengan menggeser elemen setelahnya.
- `linearSearch()` menggunakan atribut `tipe` sebagai kunci pencarian.
- `bubbleSort()` menggunakan atribut `jumlahPemakaian` sebagai dasar pengurutan.

---

## 4. Daftar Fungsi dan Tanggung Jawabnya

Program menggunakan fungsi-fungsi yang dibagi berdasarkan tanggung jawab agar setiap proses memiliki bagian kerja yang lebih terstruktur.

### 4.1 Daftar fungsi

| No. | Fungsi | Tanggung Jawab |
|---:|---|---|
| 1 | `main()` | Mengatur alur utama program, mulai dari input awal, pemilihan hari, dashboard, menu utama, pemanggilan fitur, hingga penghentian program. |
| 2 | `inputJumlah()` | Meminta jumlah awal baju dan celana serta memvalidasi agar jumlah tidak negatif, tidak melebihi 100, dan tidak sama-sama 0. |
| 3 | `inputTipe()` | Menginput nama atau tipe pakaian dan jumlah pemakaian awal, kemudian menentukan status awal berdasarkan batas pemakaian. |
| 4 | `pencatatanHari()` | Meminta pengguna menentukan hari awal dan memvalidasi nilai hari pada rentang 1–7. |
| 5 | `tampilHari()` | Menampilkan nama hari berdasarkan nilai indeks hari. |
| 6 | `lanjutkanHari()` | Menambah nilai hari satu langkah dan mengembalikannya ke 1 jika melewati hari ke-7. |
| 7 | `dashboard()` | Menampilkan hari serta ringkasan jumlah baju dan celana berdasarkan status Bersih, Kotor, dan Dicuci. |
| 8 | `daftarMenu()` | Menampilkan menu utama, memvalidasi pilihan pada rentang 1–6, dan mengembalikan pilihan yang valid. |
| 9 | `hitungStatus()` | Menghitung jumlah pakaian berdasarkan karakter pertama dari status yang diminta. |
| 10 | `tampilDaftar()` | Menampilkan seluruh data pakaian berupa nomor, nama, jumlah pemakaian, dan status. |
| 11 | `catatKategori()` | Mencatat pemakaian pakaian berdasarkan kategori. Hanya pakaian Bersih yang dapat dipilih dan satu pakaian tidak boleh dipilih dua kali dalam proses yang sama. |
| 12 | `catatPemakaian()` | Mengatur pencatatan pemakaian baju dan celana, menghitung pakaian Kotor, serta menawarkan pemindahan status Kotor menjadi Dicuci. |
| 13 | `detailPencucian()` | Menampilkan daftar pakaian dan mengelola proses memulai pencucian atau menyelesaikan pencucian. |
| 14 | `tambahPakaian()` | Menambahkan satu data pakaian baru apabila kapasitas array belum penuh. |
| 15 | `hapusPakaian()` | Menghapus pakaian berdasarkan nomor yang dipilih, kecuali pakaian yang sedang berstatus Dicuci. |
| 16 | `manajemenLemari()` | Menampilkan menu untuk menambah atau menghapus baju dan celana. |
| 17 | `samaNama()` | Membandingkan dua nama tanpa membedakan huruf kapital dan kecil, serta mengembalikan nilai 1 jika sama dan 0 jika berbeda. |
| 18 | `linearSearch()` | Mencari pakaian berdasarkan nama atau tipe dengan memeriksa data satu per satu. |
| 19 | `bubbleSort()` | Mengurutkan data pakaian berdasarkan jumlah pemakaian menggunakan algoritma Bubble Sort. |
| 20 | `cariUrutkan()` | Mengatur menu searching dan sorting, pemilihan kategori, serta pemanggilan fungsi pencarian atau pengurutan. |

### 4.2 Pengelompokan fungsi

| Kelompok | Fungsi | Fokus |
|---|---|---|
| Alur utama dan navigasi | `main`, `dashboard`, `daftarMenu` | Mengatur jalannya program dan navigasi menu. |
| Input dan pengelolaan hari | `inputJumlah`, `inputTipe`, `pencatatanHari`, `tampilHari`, `lanjutkanHari` | Mengambil data awal dan mengatur hari pengelolaan. |
| Pengolahan dan tampilan data | `hitungStatus`, `tampilDaftar` | Menghitung serta menampilkan kondisi inventaris. |
| Pencatatan pemakaian | `catatKategori`, `catatPemakaian` | Mencatat pakaian yang digunakan dan menentukan statusnya. |
| Pengelolaan pencucian | `detailPencucian` | Mengatur perubahan status pakaian dalam proses pencucian. |
| Manajemen inventaris | `tambahPakaian`, `hapusPakaian`, `manajemenLemari` | Mengelola penambahan dan penghapusan data pakaian. |
| Searching dan sorting | `samaNama`, `linearSearch`, `bubbleSort`, `cariUrutkan` | Melakukan pencarian dan pengurutan data pakaian. |

### 4.3 Hubungan pemanggilan fungsi

Beberapa fungsi memanggil fungsi lain untuk menyelesaikan prosesnya. Hubungan tersebut dapat dijelaskan sebagai berikut:

- `main()` memanggil fungsi input awal, dashboard, menu, dan fungsi-fungsi fitur.
- `dashboard()` menggunakan `tampilHari()` dan `hitungStatus()`.
- `catatPemakaian()` menggunakan `catatKategori()`, `hitungStatus()`, dan `tampilDaftar()`.
- `catatKategori()` menggunakan `hitungStatus()` dan `tampilDaftar()`.
- `detailPencucian()` menggunakan `hitungStatus()` dan `tampilDaftar()`.
- `manajemenLemari()` memanggil `tambahPakaian()` atau `hapusPakaian()` sesuai pilihan pengguna.
- `hapusPakaian()` menggunakan `tampilDaftar()` sebelum proses penghapusan.
- `cariUrutkan()` memanggil `linearSearch()` atau `bubbleSort()`.
- `linearSearch()` menggunakan `samaNama()` untuk membandingkan nama pakaian.
- `bubbleSort()` menggunakan `tampilDaftar()` untuk menampilkan hasil pengurutan.

---

## 5. Algoritma Searching dan Sorting

### 5.1 Linear Search

Linear Search digunakan untuk mencari pakaian berdasarkan nama atau tipe pakaian.

Cara kerja algoritma:

1. Pengguna memilih fitur Searching.
2. Pengguna memilih kategori baju atau celana.
3. Program memeriksa apakah kategori tersebut memiliki data.
4. Pengguna memasukkan nama pakaian yang ingin dicari.
5. Program memeriksa nama setiap pakaian secara berurutan dari indeks pertama.
6. Fungsi `samaNama()` membandingkan nama pakaian dengan nama yang dimasukkan pengguna.
7. Jika ditemukan, program menampilkan data pakaian tersebut dan menghentikan pencarian.
8. Jika seluruh data sudah diperiksa tetapi tidak ditemukan kecocokan, program menampilkan pesan bahwa data tidak ditemukan.

Pencarian dilakukan dengan pencocokan nama secara tepat (*exact match*), tetapi tidak membedakan huruf kapital dan kecil.

Linear Search dipilih karena implementasinya sederhana dan dapat mencari data tanpa harus melakukan pengurutan terlebih dahulu.

### 5.2 Bubble Sort

Bubble Sort digunakan untuk mengurutkan pakaian berdasarkan jumlah pemakaian.

Program menyediakan dua pilihan pengurutan:

- Ascending: jumlah pemakaian terkecil ke terbesar.
- Descending: jumlah pemakaian terbesar ke terkecil.

Cara kerja algoritma:

1. Pengguna memilih fitur Sorting.
2. Pengguna memilih kategori baju atau celana.
3. Pengguna menentukan urutan pengurutan.
4. Program membandingkan jumlah pemakaian dua data yang bersebelahan.
5. Jika urutan tidak sesuai dengan pilihan pengguna, kedua record ditukar.
6. Proses perbandingan diulang hingga seluruh iterasi selesai.
7. Program menampilkan daftar pakaian yang telah terurut.

Pertukaran dilakukan terhadap seluruh record `struct data`, bukan hanya atribut `jumlahPemakaian`. Hal ini diperlukan agar nama, jumlah pemakaian, dan status tetap menjadi satu kesatuan data pakaian.

Bubble Sort dipilih karena mudah dipahami dan diimplementasikan untuk kebutuhan pengurutan data dalam proyek ini. Kapasitas setiap kategori dibatasi maksimal 100 data.

---

## 6. Kode Non-Final dan Kendala Pengembangan

### 6.1 Kode non-final

Pada tahap pengembangan awal, program telah memiliki konsep perulangan menu untuk memungkinkan pengguna mengakses fitur secara berulang. Namun, pada salah satu versi pengembangan, logika untuk menghentikan perulangan ketika pengguna memilih menu keluar belum diterapkan dengan benar.

Berikut rekonstruksi minimal kode yang menggambarkan kendala tersebut. Kode ini merupakan contoh mandiri yang dapat dikompilasi dan dijalankan untuk memperlihatkan masalah pada logika menu.

```c
#include <stdio.h>

int main()
{
    int lanjut = 1;
    int pilihan;

    while(lanjut == 1)
    {
        printf("\n===== MENU PROGRAM =====\n");
        printf("[1] Tampilkan Dashboard\n");
        printf("[2] Keluar Program\n");
        printf("Pilihan: ");
        scanf("%d", &pilihan);

        switch(pilihan)
        {
            case 1:
                printf("\nDashboard ditampilkan.\n");
                break;

            case 2:
                printf("\nProgram selesai.\n");
                break;

            default:
                printf("\nPilihan tidak valid.\n");
        }
    }

    return 0;
}
```

Kode tersebut dapat dijalankan, tetapi ketika pengguna memilih menu 2, program hanya menampilkan pesan selesai tanpa menghentikan perulangan `while`.

### 6.2 Kendala yang ditemukan

Kendala terletak pada variabel `lanjut` yang digunakan sebagai kondisi perulangan.

Pada awal program, nilai `lanjut` diatur menjadi 1. Selama nilai tersebut tetap 1, perulangan akan terus dijalankan. Pada pilihan keluar, program belum mengubah nilai variabel tersebut menjadi 0.

Akibatnya, meskipun pesan bahwa program selesai sudah ditampilkan, program tetap kembali menampilkan menu utama.

### 6.3 Upaya perbaikan

Perbaikan dilakukan dengan mengubah nilai variabel `lanjut` menjadi 0 pada pilihan keluar.

Bagian kode yang diperbaiki:

```c
case 2:
    printf("\nProgram selesai.\n");
    lanjut = 0;
    break;
```

Dengan perubahan tersebut, setelah pengguna memilih menu keluar, kondisi `while(lanjut == 1)` menjadi salah sehingga perulangan berhenti dan program dapat berakhir.

Kendala ini menjadi salah satu hal yang perlu diperhatikan dalam pengembangan program, karena penggunaan perulangan menu harus disertai pengaturan kondisi berhenti yang tepat.

---

## 7. Catatan Kesesuaian Rancangan dengan Implementasi

Beberapa hal berikut menjadi acuan agar rancangan tetap sesuai dengan kode final:

1. Program menggunakan dua array `struct data`, masing-masing berkapasitas 100 elemen.
2. Batas pemakaian baju adalah 2 kali, sedangkan celana adalah 3 kali.
3. Status awal ditentukan ketika data pakaian dimasukkan.
4. Pencatatan pemakaian hanya dapat dilakukan pada pakaian berstatus Bersih.
5. Pakaian yang sama tidak dapat dipilih dua kali dalam satu proses pencatatan.
6. Pakaian yang mencapai batas pemakaian berubah menjadi Kotor.
7. Pakaian Kotor dapat dipindahkan menjadi Dicuci.
8. Setelah pencucian selesai, pakaian berubah menjadi Bersih dan jumlah pemakaiannya diatur kembali menjadi 0.
9. Pakaian berstatus Dicuci tidak dapat dihapus.
10. Searching menggunakan Linear Search dengan pencocokan nama secara tepat tanpa membedakan kapitalisasi huruf.
11. Sorting menggunakan Bubble Sort dan mengubah urutan data secara langsung pada array.
12. Data tidak disimpan secara permanen. Seluruh data akan hilang setelah program ditutup.
13. Menu utama memiliki validasi pilihan berulang, sedangkan beberapa submenu hanya menampilkan pesan ketika pilihan tidak valid dan kemudian kembali ke dashboard.

**Akhir dokumen.**
