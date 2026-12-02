#include <stdio.h>

struct data
{
    char tipe[20];
    int jumlahPemakaian;
    int status;
};

void inputJumlah(int *jumlahPakaian, int *jumlahBaju, int *jumlahCelana){

        do{
            printf("\n============================");
            printf("\nJumlah Pakaian: ");
            scanf("%d", jumlahPakaian);
            printf("============================");
            if (*jumlahPakaian < 1)
            {
                printf("Jumlah Pakaian Invalid, Masukan Ulang!");
            }
        } while(*jumlahPakaian < 1);

        do{
        printf("\n\n============================");
        printf("\nJumlah Baju: ");
        scanf("%d", jumlahBaju);

        printf("Jumlah Celana: ");
        scanf("%d", jumlahCelana);
        printf("============================");
        
        if(*jumlahBaju + *jumlahCelana != *jumlahPakaian){
            printf("\nTotal Pakaian Invalid, Masukkan Ulang!\n");
        }
    } while(*jumlahBaju + *jumlahCelana != *jumlahPakaian);
}

void inputTipe(int jumlah, struct data pakaian[], int jenis){
    if(jenis == 1){
        for(int i = 0; i < jumlah; i++){
            printf("\nTipe Baju Ke-%d: ", i+1);
            scanf(" %19[^\n]", pakaian[i].tipe);
            printf("%s", pakaian[i].tipe);
        }
    }

    if(jenis == 2){
        for(int i = 0; i < jumlah; i++){
            printf("\nTipe Celana Ke-%d: ", i+1);
            scanf(" %19[^\n]", pakaian[i].tipe);
            printf("%s", pakaian[i].tipe);
        }
    }
}

int main(){
    int jumlahPakaian, jumlahBaju, jumlahCelana;

    inputJumlah(&jumlahPakaian, &jumlahBaju, &jumlahCelana);

    printf("%d %d %d", jumlahPakaian, jumlahBaju, jumlahCelana);

    struct data baju[jumlahBaju];
    struct data celana[jumlahCelana];

    inputTipe(jumlahBaju, baju, 1);
    inputTipe(jumlahCelana, celana, 2);    
}
