# Rancangan Program Sistem Manajemen Pakaian

## 1. Gambaran Singkat

Program **Sistem Manajemen Pakaian** dibuat untuk membantu mahasiswa mengelola persediaan dan pemakaian pakaian. Program mencatat data baju dan celana, jumlah pemakaian, serta status pakaian.

Status pakaian terdiri dari `Bersih`, `Kotor`, dan `Dicuci`. Batas pemakaian yang digunakan dalam simulasi program adalah 2 kali untuk baju dan 3 kali untuk celana. Program juga menyediakan fitur pencatatan pemakaian, pengelolaan pencucian, penambahan dan penghapusan data, pencarian, serta pengurutan.

## 2. Flowchart Program Utama

Flowchart berikut menggambarkan alur utama program. Proses di dalam setiap fitur ditampilkan sebagai satu subproses agar diagram tetap ringkas. Detail validasi ditangani oleh fungsi masing-masing.

```mermaid
flowchart TD
    A([Mulai]) --> B[/Input jumlah baju dan celana/]
    B --> C[Input nama dan jumlah pemakaian pakaian]
    C --> D[Menentukan status awal pakaian]
    D --> E[/Input hari awal/]
    E --> F[Menampilkan dashboard]
    F --> G[/Menampilkan dan memilih menu utama/]
    G --> H{Pilihan menu}

    H -->|1. Lanjutkan Hari| I[Memperbarui hari dan mencatat pemakaian]
    H -->|2. Detail Pencucian| J[Mengelola proses pencucian pakaian]
    H -->|3. Detail Pakaian| K[Menampilkan daftar baju dan celana]
    H -->|4. Manajemen Lemari| L[Menambah atau menghapus pakaian]
    H -->|5. Searching dan Sorting| M[Mencari atau mengurutkan data pakaian]
    H -->|6. Keluar| N([Selesai])

    I --> O[Kembali ke dashboard]
    J --> O
    K --> O
    L --> O
    M --> O
    O --> F
```
## 3. Rancangan `struct`

Setiap pakaian disimpan menggunakan struktur `data` dengan tiga atribut.

```c
struct data
{
    char tipe[20];
    int jumlahPemakaian;
    char status[20];
};
```

| Atribut | Tipe data | Keterangan |
|---|---|---|
| `tipe` | `char[20]` | Menyimpan nama atau tipe pakaian. |
| `jumlahPemakaian` | `int` | Menyimpan jumlah pemakaian pakaian. |
| `status` | `char[20]` | Menyimpan status pakaian: `Bersih`, `Kotor`, atau `Dicuci`. |

Struktur tersebut digunakan pada dua array:

```c
struct data baju[100];
struct data celana[100];
```

Setiap array dapat menampung maksimal 100 data. Dengan demikian, kapasitas keseluruhan program adalah maksimal 200 data pakaian.

## 4. Daftar Fungsi dan Tanggung Jawab

| No. | Fungsi | Tanggung jawab |
|---:|---|---|
| 1 | `main` | Mengatur alur utama program, input awal, dashboard, menu, dan pemanggilan fitur. |
| 2 | `inputJumlah` | Meminta dan memvalidasi jumlah awal baju dan celana. |
| 3 | `inputTipe` | Menginput nama dan jumlah pemakaian pakaian serta menentukan status awalnya. |
| 4 | `pencatatanHari` | Meminta dan memvalidasi hari awal. |
| 5 | `tampilHari` | Menampilkan nama hari berdasarkan nilai hari. |
| 6 | `lanjutkanHari` | Memperbarui hari dan mengembalikannya ke Senin setelah Minggu. |
| 7 | `dashboard` | Menampilkan hari dan ringkasan jumlah pakaian berdasarkan status. |
| 8 | `daftarMenu` | Menampilkan menu utama dan memvalidasi pilihan pengguna. |
| 9 | `hitungStatus` | Menghitung jumlah pakaian berdasarkan status tertentu. |
| 10 | `tampilDaftar` | Menampilkan daftar pakaian beserta jumlah pemakaian dan statusnya. |
| 11 | `catatKategori` | Mencatat pemakaian pakaian pada satu kategori dan memperbarui statusnya jika mencapai batas. |
| 12 | `catatPemakaian` | Mengatur pencatatan pemakaian baju dan celana serta pilihan untuk memulai pencucian. |
| 13 | `detailPencucian` | Mengelola proses mulai mencuci dan menyelesaikan pencucian. |
| 14 | `tambahPakaian` | Menambahkan satu data pakaian ke kategori yang dipilih. |
| 15 | `hapusPakaian` | Menghapus data pakaian berdasarkan nomor yang dipilih, sesuai ketentuan program. |
| 16 | `manajemenLemari` | Menyediakan menu untuk menambah atau menghapus baju dan celana. |
| 17 | `samaNama` | Membandingkan dua nama tanpa membedakan huruf kapital dan huruf kecil. |
| 18 | `linearSearch` | Mencari pakaian berdasarkan nama menggunakan metode Linear Search. |
| 19 | `bubbleSort` | Mengurutkan pakaian berdasarkan jumlah pemakaian menggunakan Bubble Sort. |
| 20 | `cariUrutkan` | Mengatur pilihan kategori dan menjalankan fitur pencarian atau pengurutan. |

## 5. Kode Non-Final 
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

    struct data baju[jumlahBaju];
    struct data celana[jumlahCelana];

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
                printf("\nFitur Manajemen Inventaris belum tersedia.\n");
                break;

            case 5:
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
    printf("\n5. Keluar Program\n");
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


## 6. Kendala dan Upaya Perbaikan
Kendala saya adalah ketika membuat satu input yang menerima beberapa kata dengan spasi (misalnya: Kemeja Putih). Upaya perbaikan yang saya lakukan adalah dengan mencari tau cara membuat satu input yang menerima beberapa kata, ada beberapa opsi yang bisa dilakukan, 2 diantaranya adalah dengan memodifikasi scanf atau menggunakan fgets. Saya memilih menggunakan scanf yang dimodifikasi agar dapat menerima setiap karakter sampai menekan tombol enter, misal scanf(" %99[^\n]", kalimat); dengan cara ini, saya bisa menerima dan menyimpan input string yang mengandung spasi.

