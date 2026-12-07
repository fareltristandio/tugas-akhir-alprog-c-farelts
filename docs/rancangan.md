# Rancangan dan Progres Program

## 1. Flowchart

Flowchart berikut menggambarkan alur program yang direncanakan pada versi akhir. Beberapa fitur pada kode non-final masih belum tersedia dan akan dikembangkan pada tahap berikutnya.

```mermaid
flowchart TD
    A([Mulai]) --> B[/Input jumlah baju dan celana/]
    B --> C{Jumlah data valid?}
    C -->|Tidak| B
    C -->|Ya| D[Input nama dan jumlah pemakaian pakaian]
    D --> E[Menentukan status awal pakaian]
    E --> F[/Input hari awal/]
    F --> G[Menampilkan dashboard]

    G --> H[/Menampilkan dan memilih menu utama/]
    H --> I{Pilihan menu}

    I -->|1. Lanjutkan Hari| J[Memperbarui hari]
    J --> K[Mencatat pemakaian pakaian]
    K --> G

    I -->|2. Detail Pencucian| L[Menampilkan dan mengelola pakaian yang dicuci]
    L --> M{Pilih tindakan pencucian}
    M -->|Pindahkan pakaian kotor ke dicuci| N[Mengubah status menjadi Dicuci]
    M -->|Selesaikan pencucian| O[Mengubah status menjadi Bersih dan pemakaian menjadi 0]
    N --> G
    O --> G

    I -->|3. Detail Pakaian| P[Menampilkan daftar baju dan celana]
    P --> G

    I -->|4. Manajemen Lemari| Q{Pilih tindakan}
    Q -->|Tambah| R[Menambahkan pakaian]
    Q -->|Hapus| S[Memilih dan menghapus pakaian]
    R --> G
    S --> G

    I -->|5. Searching dan Sorting| T{Pilih kategori dan proses}
    T -->|Searching| U[Memasukkan nama pakaian]
    U --> V{Data ditemukan?}
    V -->|Ya| W[Menampilkan data pakaian]
    V -->|Tidak| X[Menampilkan pesan data tidak ditemukan]
    W --> G
    X --> G
    T -->|Sorting| Y[Memilih urutan berdasarkan jumlah pemakaian]
    Y --> Z[Mengurutkan data dengan Bubble Sort]
    Z --> G

    I -->|6. Keluar| AA([Selesai])
    I -->|Pilihan tidak valid| AB[Menampilkan pesan kesalahan]
    AB --> G
```

## 2. Rancangan `struct`

Struktur data yang digunakan adalah `struct data` untuk menyimpan informasi setiap pakaian.

```c
struct data
{
    char tipe[20];
    int jumlahPemakaian;
    char status[20];
};
```

Keterangan setiap atribut:

| Atribut | Tipe Data | Fungsi |
|---|---|---|
| `tipe` | `char[50]` | Menyimpan nama atau jenis pakaian, misalnya Kemeja Putih atau Celana Jeans. |
| `jumlahPemakaian` | `int` | Menyimpan jumlah pemakaian pakaian. |
| `status` | `char[20]` | Menyimpan status pakaian, yaitu Bersih, Kotor, atau Dicuci. |

Data pakaian disimpan menggunakan dua array of struct, yaitu:

```c
struct data baju[100];
struct data celana[100];
```

Array `baju` digunakan untuk menyimpan data baju dan array `celana` digunakan untuk menyimpan data celana. Kapasitas maksimal masing-masing array adalah 100 data, sehingga kapasitas keseluruhan adalah 200 data. Jumlah data yang dimasukkan harus divalidasi agar tidak melebihi kapasitas array.

## 3. Daftar Fungsi dan Tanggung Jawabnya

| No. | Nama Fungsi | Tanggung Jawab |
|---:|---|---|
| 1 | `main()` | Menjalankan alur utama program dan mengatur perpindahan menu. |
| 2 | `inputJumlah()` | Memasukkan dan memvalidasi jumlah baju dan celana yang akan dikelola. |
| 3 | `inputTipe()` | Memasukkan nama pakaian dan jumlah pemakaian awal. |
| 4 | `pencatatanHari()` | Memasukkan hari awal yang digunakan dalam program. |
| 5 | `tampilHari()` | Menampilkan nama hari berdasarkan nilai hari yang tersimpan. |
| 6 | `lanjutkanHari()` | Memperbarui hari ke hari berikutnya dalam siklus Senin sampai Minggu. |
| 7 | `dashboard()` | Menampilkan ringkasan jumlah pakaian berdasarkan kategori dan statusnya. |
| 8 | `daftarMenu()` | Menampilkan pilihan menu utama dan menerima pilihan pengguna. |
| 9 | `hitungStatus()` | Menghitung jumlah pakaian berdasarkan status Bersih, Kotor, dan Dicuci. |
| 10 | `tampilDaftar()` | Menampilkan seluruh data baju dan celana. |
| 11 | `catatKategori()` | Mencatat pakaian dari kategori yang dipilih untuk digunakan pada hari tersebut. |
| 12 | `catatPemakaian()` | Memproses pemakaian pakaian dan memperbarui jumlah pemakaiannya serta statusnya. |
| 13 | `detailPencucian()` | Mengelola pakaian yang berstatus Kotor atau Dicuci. |
| 14 | `tambahPakaian()` | Menambahkan data pakaian baru ke dalam kategori yang dipilih. |
| 15 | `hapusPakaian()` | Menghapus data pakaian dari kategori yang dipilih sesuai ketentuan program. |
| 16 | `manajemenLemari()` | Mengatur pilihan tambah atau hapus pakaian. |
| 17 | `samaNama()` | Membandingkan nama pakaian tanpa membedakan huruf besar dan huruf kecil. |
| 18 | `linearSearch()` | Mencari data pakaian berdasarkan nama menggunakan algoritma Linear Search. |
| 19 | `bubbleSort()` | Mengurutkan data pakaian berdasarkan jumlah pemakaian menggunakan algoritma Bubble Sort. |
| 20 | `cariUrutkan()` | Mengatur proses pencarian atau pengurutan data pakaian sesuai pilihan pengguna. |

## 4. Kode Non-Final
Pada awalnya program baru bisa menerima input pakaian dan fitur melanjutkan hari, dan belum ada opsi mencuci pakaian kotor ketika melanjutkan hari. fitur pada menu selain lanjutkan hari dan keluar program masih belum dibuat. Berikut kode non-final nya

```
#include <stdio.h>

struct data
{
    char tipe[20];
    int jumlahPemakaian;
    char status[20];
};

void inputJumlah(int *jumlahPakaian, int *jumlahBaju, int *jumlahCelana);
void inputTipe(int jumlah, struct data pakaian[], int jenis);
void dashboard(struct data baju[], int jumlahBaju, struct data celana[], int jumlahCelana, int indexHari);
int daftarMenu();
void pencatatanHari(int *indexHari);
void tampilHari(int indexHari);
void lanjutkanHari(int *indexHari);
void catatPemakaian(struct data baju[], int jumlahBaju, struct data celana[], int jumlahCelana);

int main(){
    int jumlahPakaian, jumlahBaju, jumlahCelana;

    inputJumlah(&jumlahPakaian, &jumlahBaju, &jumlahCelana);

    struct data baju[100];
    struct data celana[100];

    inputTipe(jumlahBaju, baju, 1);
    inputTipe(jumlahCelana, celana, 2);    

    int indexHari;
    pencatatanHari(&indexHari);

    int lanjut = 1;

    while(lanjut == 1){
        int pilihanMenu = 0;

        dashboard(baju, jumlahBaju, celana, jumlahCelana, indexHari);
        pilihanMenu = daftarMenu();

        switch(pilihanMenu){
            case 1:
                lanjutkanHari(&indexHari);
                catatPemakaian(baju, jumlahBaju, celana, jumlahCelana);
                break;

            case 2:
                printf("\nFitur Detail Pencucian belum tersedia.\n");
                break;

            case 3:
                printf("\nFitur Daftar Pakaian belum tersedia.\n");
                break;

            case 4:
                printf("\nFitur Tambah/Hapus Pakaian belum tersedia.\n");
                break;

            case 5:
                printf("\nFitur Searching/Sorting belum tersedia\n");
                lanjut = 0;
                break;

            case 6:
                printf("\nProgram selesai. Terima kasih!\n");
                lanjut = 0;
                break;
        }
    }

    return 0;
}

//fungsi input jumlah pakaian serta jumlah jenis baju dan celana
void inputJumlah(int *jumlahPakaian, int *jumlahBaju, int *jumlahCelana){

    do{
            do{
                printf("\n============================");
                printf("\nJumlah Pakaian: ");
                scanf("%d", jumlahPakaian);
                if (*jumlahPakaian < 1)
                {
                    printf("Jumlah Pakaian Invalid, Masukan Ulang!");
                }
            } while(*jumlahPakaian < 1);

            do{
                printf("Jumlah Baju: ");
                scanf("%d", jumlahBaju);

                printf("Jumlah Celana: ");
                scanf("%d", jumlahCelana);
                printf("============================");
                
                if((*jumlahBaju < 1) || (*jumlahCelana < 1)){
                    printf("\nTotal Baju atau Celana Invalid!\n");
                }
            } while((*jumlahBaju < 1) || (*jumlahCelana < 1));

            if(*jumlahBaju + *jumlahCelana != *jumlahPakaian){
                printf("\n\nJumlah Invalid!");
            }
        } while(*jumlahBaju + *jumlahCelana != *jumlahPakaian);
}

//fungsi input tipe tiap baju dan celana
void inputTipe(int jumlah, struct data pakaian[], int jenis){
    if(jenis == 1){
        for(int i = 0; i < jumlah; i++){
            printf("\n\n============================");
            printf("\nTipe Baju Ke-%d: ", i+1);
            scanf(" %19[^\n]", pakaian[i].tipe);

            do{
                printf("Jumlah Pemakaian Sejak Terakhir Dicuci: ");
                scanf("%d", &pakaian[i].jumlahPemakaian);
                if(pakaian[i].jumlahPemakaian < 0 || pakaian[i].jumlahPemakaian > 20){
                    printf("\n Input Invalid");
                }
            } while(pakaian[i].jumlahPemakaian < 0 || pakaian[i].jumlahPemakaian > 20);
            
            if(pakaian[i].jumlahPemakaian < 2){
                sprintf(pakaian[i].status, "Bersih");
            }
            else{
                sprintf(pakaian[i].status, "Kotor");
            }

            printf("============================");
        }
    }

    if(jenis == 2){
        for(int i = 0; i < jumlah; i++){
            printf("\n\n============================");
            printf("\nTipe Celana Ke-%d: ", i+1);
            scanf(" %19[^\n]", pakaian[i].tipe);

            do{
                printf("Jumlah Pemakaian Sejak Terakhir Dicuci: ");
                scanf("%d", &pakaian[i].jumlahPemakaian);
                if(pakaian[i].jumlahPemakaian < 0 || pakaian[i].jumlahPemakaian > 20){
                    printf("\n Input Invalid");
                }
            } while(pakaian[i].jumlahPemakaian < 0 || pakaian[i].jumlahPemakaian > 20);

            if(pakaian[i].jumlahPemakaian < 3){
                sprintf(pakaian[i].status, "Bersih");
            }
            else{
                sprintf(pakaian[i].status, "Kotor");
            }

            printf("============================");
        }
    }
}

void pencatatanHari(int *indexHari){
    printf("\n------------------------------------\n");
    printf("Input Dalam Bentuk Angka (Senin = 1; Selasa = 2; ....)\n");
    do {
        printf("Masukkan Hari: ");
        scanf("%d", indexHari);

        if (*indexHari < 1 || *indexHari > 7) {
            printf("Hari tidak valid!\n");
        }

    } while (*indexHari < 1 || *indexHari > 7);

    printf("------------------------------------\n");

}

void tampilHari(int indexHari){
    char hari[7][8] = {"Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"};

    printf("%s", hari[indexHari - 1]);
}

void dashboard(struct data baju[], int jumlahBaju, struct data celana[], int jumlahCelana, int indexHari)
{
    int bajuBersih = 0;
    int bajuKotor = 0;
    int bajuDicuci = 0;

    int celanaBersih = 0;
    int celanaKotor = 0;
    int celanaDicuci = 0;

    for(int i = 0; i < jumlahBaju; i++){
        if(baju[i].status[0] == 'B'){
            bajuBersih++;
        }
        else if(baju[i].status[0] == 'K'){
            bajuKotor++;
        }
        else if(baju[i].status[0] == 'D'){
            bajuDicuci++;
        }
    }

    for(int i = 0; i < jumlahCelana; i++){
        if(celana[i].status[0] == 'B'){
            celanaBersih++;
        }
        else if(celana[i].status[0] == 'K'){
            celanaKotor++;
        }
        else if(celana[i].status[0] == 'D'){
            celanaDicuci++;
        }
    }

    printf("\n==================================================\n");
    printf("                 DASHBOARD PAKAIAN                ");
    printf("\n==================================================");

    printf("\nHari: ");
    tampilHari(indexHari);

    printf("\n================= STATUS PAKAIAN =================");

    printf("\n\nBAJU");
    printf("\nBersih         : %d", bajuBersih);
    printf("\nKotor          : %d", bajuKotor);
    printf("\nSedang Dicuci  : %d", bajuDicuci);

    printf("\n\nCELANA");
    printf("\nBersih         : %d", celanaBersih);
    printf("\nKotor          : %d", celanaKotor);
    printf("\nSedang Dicuci  : %d", celanaDicuci);

    printf("\n==================================================\n");
}

int daftarMenu(){
    int pilihan;

    printf("=================== Daftar Menu ===================");
    printf("\n\n1. Lanjutkan Hari");
    printf("\n2. Detail Pencucian");
    printf("\n3. Detail Seluruh Pakaian");
    printf("\n4. Tambah/Hapus Pakaian");
    printf("\n5. Searching dan Sorting\n");
    printf("\n6. Keluar Program\n");
    printf("====================================================");

    do{
        printf("\nPilih Menu: ");
        scanf("%d", &pilihan);

        if(pilihan < 1 || pilihan > 5){
            printf("Pilihan tidak tersedia! Silakan pilih kembali.\n");
        }

    } while(pilihan < 1 || pilihan > 5);

    return pilihan;
}

void lanjutkanHari(int *indexHari){
    (*indexHari)++;

    if(*indexHari > 7){
        *indexHari = 1;
    }

    printf("\nHari berhasil diperbarui: ");
    tampilHari(*indexHari);
    printf("\n");
}


void catatPemakaian(struct data baju[], int jumlahBaju,
                    struct data celana[], int jumlahCelana){

    int jumlahBajuYangDigunakan;
    int jumlahCelanaYangDigunakan;

    int pilihanBaju[jumlahBaju];
    int pilihanCelana[jumlahCelana];

    int valid;
    int index;

    // ================= DAFTAR BAJU =================

    printf("\n-------------- Daftar Baju --------------");

    for(int i = 0; i < jumlahBaju; i++){
        printf("\n%d. %s", i + 1, baju[i].tipe);
    }

    do{
        printf("\nJumlah Baju Yang Digunakan Hari Ini: ");
        scanf("%d", &jumlahBajuYangDigunakan);

        if(jumlahBajuYangDigunakan < 0 ||
           jumlahBajuYangDigunakan > jumlahBaju){
            printf("Jumlah tidak valid!\n");
        }

    } while(jumlahBajuYangDigunakan < 0 ||
            jumlahBajuYangDigunakan > jumlahBaju);

    // Memilih baju

    for(int i = 0; i < jumlahBajuYangDigunakan; i++){

        do{
            valid = 1;

            printf("Pilih nomor baju: ");
            scanf("%d", &pilihanBaju[i]);

            if(pilihanBaju[i] < 1 ||
               pilihanBaju[i] > jumlahBaju){

                printf("Nomor baju tidak valid!\n");
                valid = 0;
            }

            // Memeriksa seluruh pilihan sebelumnya
            for(int j = 0; j < i; j++){

                if(pilihanBaju[i] == pilihanBaju[j]){
                    printf("Baju sudah dipilih sebelumnya!\n");
                    valid = 0;
                    break;
                }
            }

        } while(valid == 0);

        // Memperbarui pemakaian dan status
        index = pilihanBaju[i] - 1;

        baju[index].jumlahPemakaian++;

        if(baju[index].jumlahPemakaian >= 2){
            sprintf(baju[index].status, "Kotor");
        }
        else{
            sprintf(baju[index].status, "Bersih");
        }
    }

    // ================= DAFTAR CELANA =================

    printf("\n-------------- Daftar Celana --------------");

    for(int i = 0; i < jumlahCelana; i++){
        printf("\n%d. %s", i + 1, celana[i].tipe);
    }

    do{
        printf("\nJumlah Celana Yang Digunakan Hari Ini: ");
        scanf("%d", &jumlahCelanaYangDigunakan);

        if(jumlahCelanaYangDigunakan < 0 ||
           jumlahCelanaYangDigunakan > jumlahCelana){
            printf("Jumlah tidak valid!\n");
        }

    } while(jumlahCelanaYangDigunakan < 0 ||
            jumlahCelanaYangDigunakan > jumlahCelana);

    // Memilih celana

    for(int i = 0; i < jumlahCelanaYangDigunakan; i++){

        do{
            valid = 1;

            printf("Pilih nomor celana: ");
            scanf("%d", &pilihanCelana[i]);

            if(pilihanCelana[i] < 1 ||
               pilihanCelana[i] > jumlahCelana){

                printf("Nomor celana tidak valid!\n");
                valid = 0;
            }

            // Memeriksa seluruh pilihan sebelumnya
            for(int j = 0; j < i; j++){

                if(pilihanCelana[i] == pilihanCelana[j]){
                    printf("Celana sudah dipilih sebelumnya!\n");
                    valid = 0;
                    break;
                }
            }

        } while(valid == 0);

        // Memperbarui pemakaian dan status
        index = pilihanCelana[i] - 1;

        celana[index].jumlahPemakaian++;

        if(celana[index].jumlahPemakaian >= 3){
            sprintf(celana[index].status, "Kotor");
        }
        else{
            sprintf(celana[index].status, "Bersih");
        }
    }

    printf("\nPencatatan pemakaian berhasil!\n");
}

```


## 5. Kendala dan Upaya Perbaikan

Salah satu kendala yang ditemukan adalah ketika memasukkan nama pakaian yang terdiri dari lebih dari satu kata, seperti Kemeja Putih. Jika menggunakan format input biasa dengan `scanf("%s", ...)`, program hanya akan membaca kata pertama sebelum spasi.

Untuk mengatasi kendala tersebut, terdapat beberapa pilihan yang dapat digunakan, seperti `fgets()` atau mengubah format `scanf()`. Pada program ini digunakan format:

```c
scanf(" %19[^\n]", pakaian[i].tipe);
```

Format tersebut memungkinkan program membaca nama pakaian sampai pengguna menekan Enter, termasuk jika nama pakaian memiliki spasi. Angka `19` membatasi jumlah karakter yang dibaca agar tetap tersedia satu karakter untuk `'\0'` sebagai penanda akhir string pada array berukuran 20 karakter. Spasi di awal format digunakan untuk melewati karakter whitespace yang tersisa dari input sebelumnya.
