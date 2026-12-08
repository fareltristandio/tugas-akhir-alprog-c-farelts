#include <stdio.h>

struct data
{
    char tipe[50];
    int jumlahPemakaian;
    char status[20];
};

void inputJumlah(int *jumlahBaju, int *jumlahCelana);
void inputTipe(struct data pakaian[], int jumlah, int jenis);
void dashboard(struct data baju[], int jumlahBaju, struct data celana[], int jumlahCelana, int hari);
int daftarMenu();
void pencatatanHari(int *hari);
void tampilHari(int hari);
void lanjutkanHari(int *hari);
void catatKategori(struct data pakaian[], int jumlah, int batas, char jenis[]);
void catatPemakaian(struct data baju[], int jumlahBaju, struct data celana[], int jumlahCelana);

int hitungStatus(struct data pakaian[], int jumlah, char status);
void tampilDaftar(struct data pakaian[], int jumlah, char jenis[]);
void detailPencucian(struct data baju[], int jumlahBaju, struct data celana[], int jumlahCelana);
void tambahPakaian(struct data pakaian[], int *jumlah, char jenis[]);
void hapusPakaian(struct data pakaian[], int *jumlah, char jenis[]);
void manajemenLemari(struct data baju[], int *jumlahBaju, struct data celana[], int *jumlahCelana);

int samaNama(char a[], char b[]);
void linearSearch(struct data pakaian[], int jumlah, char jenis[]);
void bubbleSort(struct data pakaian[], int jumlah, int urutan, char jenis[]);
void cariUrutkan(struct data baju[], int jumlahBaju, struct data celana[], int jumlahCelana);

int main(){
    int jumlahBaju, jumlahCelana;
    int hari, lanjut = 1;

    struct data baju[100];
    struct data celana[100];

    inputJumlah(&jumlahBaju, &jumlahCelana);

    inputTipe(baju, jumlahBaju, 1);
    inputTipe(celana, jumlahCelana, 2);
    printf("\n=============================================================");

    pencatatanHari(&hari);

    while(lanjut == 1 && !feof(stdin)){

        dashboard(baju, jumlahBaju, celana, jumlahCelana, hari);

        switch(daftarMenu()){

            case 1:
                lanjutkanHari(&hari);
                catatPemakaian(baju, jumlahBaju, celana, jumlahCelana);
                break;

            case 2:
                detailPencucian(baju, jumlahBaju, celana, jumlahCelana);
                break;

            case 3:
                tampilDaftar(baju, jumlahBaju, "BAJU");
                tampilDaftar(celana, jumlahCelana, "CELANA");

                int kembali;
                printf("\nMasukkan angka apa saja untuk kembali ke dashboard: ");
                scanf("%9d", &kembali);
                scanf("%*[^\n]");
                break;

            case 4:
                manajemenLemari(baju, &jumlahBaju, celana, &jumlahCelana);
                break;

            case 5:
                cariUrutkan(baju, jumlahBaju, celana, jumlahCelana);
                break;

            case 6:
                printf("\nProgram selesai. Terima kasih!\n");
                lanjut = 0;
                break;
        }
    }

    return 0;
}

void inputJumlah(int *jumlahBaju, int *jumlahCelana){

    printf("\n=============================================================");
    printf("\n\n                  SISTEM MANAJEMEN PAKAIAN                   ");
    printf("\n");

    do{
        printf("\nJumlah Baju      : ");
        if(scanf("%9d", jumlahBaju) != 1){
            *jumlahBaju = -1;
        }
        scanf("%*[^\n]");

        printf("Jumlah Celana    : ");
        if(scanf("%9d", jumlahCelana) != 1){
            *jumlahCelana = -1;
        }
        scanf("%*[^\n]");

        if(*jumlahBaju < 0 || *jumlahCelana < 0 ||
           *jumlahBaju > 100 || *jumlahCelana > 100 ||
           (*jumlahBaju == 0 && *jumlahCelana == 0)){
            printf("\nJumlah pakaian tidak valid!\n");
        }

    } while((*jumlahBaju < 0 || *jumlahCelana < 0 ||
             *jumlahBaju > 100 || *jumlahCelana > 100 ||
             (*jumlahBaju == 0 && *jumlahCelana == 0)) && !feof(stdin));
    printf("\n=============================================================\n");
}

void inputTipe(struct data pakaian[], int jumlah, int jenis){

    for(int i = 0; i < jumlah; i++){
        if(jenis == 1){
            printf("\n------------------- INPUT DATA %s KE-%d --------------------\n", "BAJU", i+1);
            printf("Tipe Baju        : ");
            if(scanf(" %49[^\n]", pakaian[i].tipe) != 1) pakaian[i].tipe[0] = '\0';
            scanf("%*[^\n]");
        }
        else{
            printf("\n------------------ INPUT DATA %s KE-%d -------------------\n", "CELANA", i+1);
            printf("Nama Celana      : ");
            if(scanf(" %49[^\n]", pakaian[i].tipe) != 1) pakaian[i].tipe[0] = '\0';
            scanf("%*[^\n]");
        }

        do{
            printf("Jumlah pemakaian : ");
            if(scanf("%9d", &pakaian[i].jumlahPemakaian) != 1){
                pakaian[i].jumlahPemakaian = -1;
            }
            scanf("%*[^\n]");

            if(pakaian[i].jumlahPemakaian < 0){
                printf("Jumlah tidak boleh negatif!\n");
            }

        } while(pakaian[i].jumlahPemakaian < 0 && !feof(stdin));

        int batas;

        if(jenis == 1){
            batas = 2;
        }
        else{
            batas = 3;
        }

        if(pakaian[i].jumlahPemakaian >= batas){
            sprintf(pakaian[i].status, "Kotor");
        }
        else{
            sprintf(pakaian[i].status, "Bersih");
        }
    }

}

void pencatatanHari(int *hari){

    printf("\n\n---------------------- PILIH HARI AWAL ----------------------\n\n");
    printf("[1] Senin        [2] Selasa        [3] Rabu         [4] Kamis\n");
    printf("[5] Jumat        [6] Sabtu         [7] Minggu\n");

    do{
        printf("\nPilihan hari: ");
        if(scanf("%9d", hari) != 1){
            *hari = 0;
        }
        scanf("%*[^\n]");

        if(*hari < 1 || *hari > 7){
            printf("Hari tidak valid!\n");
        }

    } while((*hari < 1 || *hari > 7) && !feof(stdin));
}

void tampilHari(int hari){

    char namaHari[7][8] = {
        "Senin", "Selasa", "Rabu", "Kamis",
        "Jumat", "Sabtu", "Minggu"
    };

    printf("%s", namaHari[hari - 1]);
}

int hitungStatus(struct data pakaian[], int jumlah, char status){

    int total = 0;

    for(int i = 0; i < jumlah; i++){
        if(pakaian[i].status[0] == status){
            total++;
        }
    }

    return total;
}

void tampilDaftar(struct data pakaian[], int jumlah, char jenis[]){

    printf("\n------------------------- DAFTAR %s -----------------------\n", jenis);

    if(jumlah == 0){
        printf("Belum ada data pakaian.\n");
        return;
    }

    for(int i = 0; i < jumlah; i++){
        printf("\n[%d] %-15s |    Pemakaian: %-3d |    Status: %s\n",
               i + 1,
               pakaian[i].tipe,
               pakaian[i].jumlahPemakaian,
               pakaian[i].status);
    }
}

void dashboard(struct data baju[], int jumlahBaju, struct data celana[], int jumlahCelana, int hari){

    printf("\n=============================================================");
    printf("\n\n--------------------- DASHBOARD PAKAIAN ---------------------");
    printf("\n");

    printf("\nHari: ");
    tampilHari(hari);

    printf("\n\n--------------------- STATUS INVENTARIS ---------------------");
    printf("\n");
    printf("\n                   Baju            Celana");

    printf("\nBersih               %-10d       %d",
           hitungStatus(baju, jumlahBaju, 'B'),
           hitungStatus(celana, jumlahCelana, 'B'));

    printf("\nKotor                %-10d       %d",
           hitungStatus(baju, jumlahBaju, 'K'),
           hitungStatus(celana, jumlahCelana, 'K'));

    printf("\nDicuci               %-10d       %d",
           hitungStatus(baju, jumlahBaju, 'D'),
           hitungStatus(celana, jumlahCelana, 'D'));
}

int daftarMenu(){

    int pilihan;

    printf("\n");
    printf("\n------------------------- MENU UTAMA ------------------------\n");
    printf("\n[1] Lanjutkan Hari");
    printf("\n[2] Detail Pencucian");
    printf("\n[3] Detail Seluruh Pakaian");
    printf("\n[4] Tambah/Hapus Pakaian");
    printf("\n[5] Searching dan Sorting");
    printf("\n[6] Keluar Program\n");
    printf("\n=============================================================");

    do{
        printf("\nPilihan: ");
        if(scanf("%9d", &pilihan) != 1){
            pilihan = 0;
        }
        scanf("%*[^\n]");

        if(pilihan < 1 || pilihan > 6){
            printf("Menu tidak tersedia!\n");
        }

    } while((pilihan < 1 || pilihan > 6) && !feof(stdin));
    printf("=============================================================");

    return pilihan;
}

void lanjutkanHari(int *hari){

    (*hari)++;

    if(*hari > 7){
        *hari = 1;
    }

    printf("\n\nHari diperbarui menjadi: ");
    tampilHari(*hari);
    printf("\n");
}

void catatKategori(struct data pakaian[], int jumlah, int batas, char jenis[]){

    int jumlahBersih = hitungStatus(pakaian, jumlah, 'B');
    int jumlahDigunakan, pilihan;
    int sudahDipilih[100] = {0};

    tampilDaftar(pakaian, jumlah, jenis);

    if(jumlahBersih == 0){
        printf("\nTidak ada %s bersih yang tersedia.\n", jenis);
        return;
    }

    do{
        if(jenis[0] == 'B'){
            printf("\nJumlah %s yang digunakan: ", "baju");
            if(scanf("%9d", &jumlahDigunakan) != 1){
                jumlahDigunakan = -1;
            }
            scanf("%*[^\n]");
        }
        else{
            printf("\nJumlah %s yang digunakan: ", "celana");
            if(scanf("%9d", &jumlahDigunakan) != 1){
                jumlahDigunakan = -1;
            }
            scanf("%*[^\n]");
        }

        if(jumlahDigunakan < 0 || jumlahDigunakan > jumlahBersih){
            printf("Jumlah tidak valid!\n");
        }

    } while((jumlahDigunakan < 0 || jumlahDigunakan > jumlahBersih) && !feof(stdin));

    for(int i = 0; i < jumlahDigunakan; i++){

        int valid;

        do{
            valid = 1;

            if(jenis[0] == 'B'){
                printf("Pilih nomor %s ke-%d: ", "baju", i + 1);
                if(scanf("%9d", &pilihan) != 1){
                    pilihan = 0;
                }
                scanf("%*[^\n]");
            }
            else{
                printf("Pilih nomor %s ke-%d: ", "celana", i + 1);
                if(scanf("%9d", &pilihan) != 1){
                    pilihan = 0;
                }
                scanf("%*[^\n]");
            }

            if(pilihan < 1 || pilihan > jumlah){
                printf("Nomor tidak valid!\n");
                valid = 0;
            }
            else if(pakaian[pilihan - 1].status[0] != 'B'){
                printf("Pakaian tidak bersih!\n");
                valid = 0;
            }
            else if(sudahDipilih[pilihan - 1] == 1){
                printf("Pakaian sudah dipilih!\n");
                valid = 0;
            }

        } while(valid == 0 && !feof(stdin));

        if(valid == 0){
            return;
        }

        int index = pilihan - 1;
        sudahDipilih[index] = 1;

        pakaian[index].jumlahPemakaian++;

        if(pakaian[index].jumlahPemakaian >= batas){
            sprintf(pakaian[index].status, "Kotor");
        }
    }
}

void catatPemakaian(struct data baju[], int jumlahBaju, struct data celana[], int jumlahCelana){

    int konfirmasi;
    int totalKotor;

    printf("\n=============================================================\n");
    printf("\n                     PENCATATAN PEMAKAIAN                    \n");

    catatKategori(baju, jumlahBaju, 2, "BAJU");
    catatKategori(celana, jumlahCelana, 3, "CELANA");

    printf("\nPencatatan pemakaian berhasil!\n");

    totalKotor = hitungStatus(baju, jumlahBaju, 'K') +
                 hitungStatus(celana, jumlahCelana, 'K');

    if(totalKotor == 0){
        printf("\nTidak ada pakaian kotor yang perlu dicuci.\n");
        return;
    }

    printf("\n------------------------ OPSI MENCUCI -----------------------\n");

    do{
        printf("\nApakah pakaian kotor ingin dicuci?");
        printf("\n[1] Ya");
        printf("\n[2] Tidak");
        printf("\nPilihan: ");
        if(scanf("%9d", &konfirmasi) != 1){
            konfirmasi = 0;
        }
        scanf("%*[^\n]");

        if(konfirmasi != 1 && konfirmasi != 2){
            printf("Pilihan tidak valid!\n");
        }

    } while(konfirmasi != 1 && konfirmasi != 2 && !feof(stdin));

    if(konfirmasi == 1){

        for(int i = 0; i < jumlahBaju; i++){
            if(baju[i].status[0] == 'K'){
                sprintf(baju[i].status, "Dicuci");
            }
        }

        for(int i = 0; i < jumlahCelana; i++){
            if(celana[i].status[0] == 'K'){
                sprintf(celana[i].status, "Dicuci");
            }
        }

        printf("\nPakaian kotor berhasil dimasukkan ke daftar pencucian.\n");

        tampilDaftar(baju, jumlahBaju, "BAJU");
        tampilDaftar(celana, jumlahCelana, "CELANA");
    }
    else{
        printf("\nPencucian ditunda.\n");
    }
}

void detailPencucian(struct data baju[], int jumlahBaju, struct data celana[], int jumlahCelana){

    int pilihan;

    printf("\n\n                      KELOLA PENCUCIAN                      \n");

    tampilDaftar(baju, jumlahBaju, "BAJU");
    tampilDaftar(celana, jumlahCelana, "CELANA");

    printf("\n=============================================================");
    printf("\n[1] Selesaikan pencucian");
    printf("\n[2] Cuci pakaian kotor");
    printf("\n[3] Kembali");
    printf("\nPilihan: ");
    if(scanf("%9d", &pilihan) != 1){
        pilihan = 0;
    }
    scanf("%*[^\n]");

    if(pilihan == 1){

        int total = hitungStatus(baju, jumlahBaju, 'D') + hitungStatus(celana, jumlahCelana, 'D');

        if(total == 0){
            printf("\nTidak ada pakaian yang sedang dicuci.\n");
            return;
        }

        for(int i = 0; i < jumlahBaju; i++){
            if(baju[i].status[0] == 'D'){
                baju[i].jumlahPemakaian = 0;
                sprintf(baju[i].status, "Bersih");
            }
        }

        for(int i = 0; i < jumlahCelana; i++){
            if(celana[i].status[0] == 'D'){
                celana[i].jumlahPemakaian = 0;
                sprintf(celana[i].status, "Bersih");
            }
        }

        printf("\nPencucian selesai.\n");
    }

    else if(pilihan == 2){

        int total = hitungStatus(baju, jumlahBaju, 'K') + hitungStatus(celana, jumlahCelana, 'K');

        if(total == 0){
            printf("\nTidak ada pakaian kotor.\n");
            return;
        }

        for(int i = 0; i < jumlahBaju; i++){
            if(baju[i].status[0] == 'K'){
                sprintf(baju[i].status, "Dicuci");
            }
        }

        for(int i = 0; i < jumlahCelana; i++){
            if(celana[i].status[0] == 'K'){
                sprintf(celana[i].status, "Dicuci");
            }
        }

        printf("\nPencucian dimulai.\n");
    }

    else if(pilihan != 3){
        printf("\nPilihan tidak valid.\n");
    }
}

void tambahPakaian(struct data pakaian[], int *jumlah, char jenis[]){

    if(*jumlah >= 100){
        printf("\nKapasitas %s sudah penuh.\n", jenis);
        return;
    }

    printf("\nNama %s baru: ", jenis);
    if(scanf(" %49[^\n]", pakaian[*jumlah].tipe) != 1) pakaian[*jumlah].tipe[0] = '\0';
    scanf("%*[^\n]");

    pakaian[*jumlah].jumlahPemakaian = 0;
    sprintf(pakaian[*jumlah].status, "Bersih");

    (*jumlah)++;

    printf("\n%s berhasil ditambahkan.\n", jenis);
}

void hapusPakaian(struct data pakaian[], int *jumlah, char jenis[]){

    int nomor;

    if(*jumlah == 0){
        printf("\nBelum ada %s.\n", jenis);
        return;
    }

    tampilDaftar(pakaian, *jumlah, jenis);

    printf("\nNomor %s yang ingin dihapus: ", jenis);
    if(scanf("%9d", &nomor) != 1){
        nomor = 0;
    }
    scanf("%*[^\n]");

    if(nomor < 1 || nomor > *jumlah){
        printf("\nNomor tidak valid.\n");
        return;
    }

    int index = nomor - 1;

    if(pakaian[index].status[0] == 'D'){
        printf("\nPakaian sedang dicuci dan tidak dapat dihapus.\n");
        return;
    }

    for(int i = index; i < *jumlah - 1; i++){
        pakaian[i] = pakaian[i + 1];
    }

    (*jumlah)--;

    printf("\n%s berhasil dihapus.\n", jenis);
}

void manajemenLemari(struct data baju[], int *jumlahBaju, struct data celana[], int *jumlahCelana){

    int pilihan;

    printf("\n\n                    MANAJEMEN INVENTARIS                     \n");
    printf("\n[1] Tambah Baju");
    printf("\n[2] Tambah Celana");
    printf("\n[3] Hapus Baju");
    printf("\n[4] Hapus Celana");
    printf("\n[5] Kembali");
    printf("\nPilihan: ");
    if(scanf("%9d", &pilihan) != 1){
        pilihan = 0;
    }
    scanf("%*[^\n]");

    switch(pilihan){

        case 1:
            tambahPakaian(baju, jumlahBaju, "BAJU");
            break;

        case 2:
            tambahPakaian(celana, jumlahCelana, "CELANA");
            break;

        case 3:
            if(*jumlahBaju == 1 && *jumlahCelana == 0){
                printf("\nMinimal harus ada 1 pakaian tersisa di lemari.\n");
            }
            else{
                hapusPakaian(baju, jumlahBaju, "BAJU");
            }
            break;

        case 4:
            if(*jumlahCelana == 1 && *jumlahBaju == 0){
                printf("\nMinimal harus ada 1 pakaian tersisa di lemari.\n");
            }
            else{
                hapusPakaian(celana, jumlahCelana, "CELANA");
            }
            break;

        case 5:
            break;

        default:
            printf("\nPilihan tidak valid.\n");
    }
}

int samaNama(char a[], char b[]){

    int i = 0;

    while(a[i] != '\0' && b[i] != '\0'){

        char hurufA = a[i];
        char hurufB = b[i];

        if(hurufA >= 'A' && hurufA <= 'Z'){
            hurufA = hurufA + 32;
        }

        if(hurufB >= 'A' && hurufB <= 'Z'){
            hurufB = hurufB + 32;
        }

        if(hurufA != hurufB){
            return 0;
        }

        i++;
    }

    if(a[i] == '\0' && b[i] == '\0'){
        return 1;
    }

    return 0;
}

void linearSearch(struct data pakaian[], int jumlah, char jenis[]){

    char namaCari[50];
    int ditemukan = 0;

    if(jumlah == 0){
        printf("\nBelum ada data %s.\n", jenis);
        return;
    }

    printf("\n---------------------- SEARCHING %s -----------------------\n", jenis);
    printf("\nMasukkan nama pakaian yang dicari: ");
    if(scanf(" %49[^\n]", namaCari) != 1) namaCari[0] = '\0';
    scanf("%*[^\n]");

    for(int i = 0; i < jumlah; i++){

        if(samaNama(pakaian[i].tipe, namaCari) == 1){

            if(ditemukan == 0){
                printf("\nData pakaian ditemukan!");
                printf("\n---------------------- HASIL PENCARIAN ----------------------\n");
            }
            printf("\n[%d] %s      |     Pemakaian: %d     |      Status: %s\n",
                   i + 1,
                   pakaian[i].tipe,
                   pakaian[i].jumlahPemakaian,
                   pakaian[i].status);

            ditemukan = 1;
        }
    }

    if(ditemukan == 0){
        printf("\nPakaian dengan nama \"%s\" tidak ditemukan.\n", namaCari);
    }
}

void bubbleSort(struct data pakaian[], int jumlah, int urutan, char jenis[]){

    struct data sementara;

    if(jumlah == 0){
        printf("\nBelum ada data %s.\n", jenis);
        return;
    }

    for(int i = 0; i < jumlah - 1; i++){

        for(int j = 0; j < jumlah - i - 1; j++){

            if(urutan == 1 && pakaian[j].jumlahPemakaian > pakaian[j + 1].jumlahPemakaian){

                sementara = pakaian[j];
                pakaian[j] = pakaian[j + 1];
                pakaian[j + 1] = sementara;
            }

            else if(urutan == 2 && pakaian[j].jumlahPemakaian < pakaian[j + 1].jumlahPemakaian){

                sementara = pakaian[j];
                pakaian[j] = pakaian[j + 1];
                pakaian[j + 1] = sementara;
            }
        }
    }

    if(urutan == 1){
        printf("\n------------------ HASIL SORTING %s ------------------------\n", jenis);
        printf("\nUrutan jumlah pemakaian: Terkecil ke Terbesar\n");
    }
    else{
        printf("\n------------------ HASIL SORTING %s ------------------------\n", jenis);
        printf("\nUrutan jumlah pemakaian: Terbesar ke Terkecil\n");
    }

    tampilDaftar(pakaian, jumlah, jenis);
}

void cariUrutkan(struct data baju[], int jumlahBaju, struct data celana[], int jumlahCelana){

    int pilihan, kategori, urutan;
    struct data *pakaian;
    int jumlah;
    char jenis[20];

    printf("\n\n                   SEARCHING DAN SORTING                    \n");
    printf("\n[1] Searching pakaian");
    printf("\n[2] Sorting pakaian");
    printf("\n[3] Kembali");
    printf("\nPilihan: ");
    if(scanf("%9d", &pilihan) != 1){
        pilihan = 0;
    }
    scanf("%*[^\n]");

    if(pilihan == 3){
        return;
    }

    if(pilihan != 1 && pilihan != 2){
        printf("\nPilihan tidak valid.\n");
        return;
    }

    printf("\n---------------------- PILIH KATEGORI -----------------------\n");
    printf("\n[1] Baju");
    printf("\n[2] Celana");
    printf("\nPilihan: ");
    if(scanf("%9d", &kategori) != 1){
        kategori = 0;
    }
    scanf("%*[^\n]");

    if(kategori == 1){
        pakaian = baju;
        jumlah = jumlahBaju;
        sprintf(jenis, "BAJU");
    }
    else if(kategori == 2){
        pakaian = celana;
        jumlah = jumlahCelana;
        sprintf(jenis, "CELANA");
    }
    else{
        printf("\nKategori tidak valid.\n");
        return;
    }

    if(pilihan == 1){
        linearSearch(pakaian, jumlah, jenis);
    }
    else if(pilihan == 2){

        printf("\n---------------------- PILIH URUTAN -------------------------\n");
        printf("\n[1] Pemakaian terkecil ke terbesar");
        printf("\n[2] Pemakaian terbesar ke terkecil");
        printf("\nPilihan: ");
        if(scanf("%9d", &urutan) != 1){
            urutan = 0;
        }
        scanf("%*[^\n]");

        if(urutan == 1 || urutan == 2){
            bubbleSort(pakaian, jumlah, urutan, jenis);
        }
        else{
            printf("\nPilihan urutan tidak valid.\n");
        }
    }
}
