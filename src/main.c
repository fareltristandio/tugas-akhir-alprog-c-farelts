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

    if(*indexHari == 8){
        *indexHari = 1;
    }
}
