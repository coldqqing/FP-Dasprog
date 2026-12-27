
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"testdoang.h"

#define MAX 1000

struct barang{
    int kelompok;
    char nama[100];
    char deskripsi[200];
    int harga;
};
struct barang arr[MAX];
int n=0;
char *namaKelompok[]={"Semen","Cat","Keramik","Sanitasi","Elektronik"};

void bacaFile(){
    FILE *file=fopen("inventory.txt","r");
    char baris[500];
    n=0;
    if(file==NULL){
        return;
    }
    while(n<MAX && fgets(baris,sizeof(baris),file)!=NULL){
        char *token;

        token=strtok(baris,"|");
        arr[n].kelompok=atoi(token);

        token=strtok(NULL,"|");
        strcpy(arr[n].nama,token);

        token=strtok(NULL,"|");
        strcpy(arr[n].deskripsi,token);

        token=strtok(NULL,"\n");
        arr[n].harga=atoi(token);
        n++;
    }

    fclose(file);
}

void simpanFile(){
    FILE *file=fopen("inventory.txt","w");
    if(file==NULL){
        printf("Gagal menyimpan file!\n");
        return;
    }
    for(int i=0;i<n;i++){
        fprintf(file,"%d|%s|%s|%d\n",
        arr[i].kelompok,arr[i].nama,arr[i].deskripsi,arr[i].harga);
    }

    fclose(file);
}

void tungguEnter(){
    printf("\nTekan ENTER untuk kembali...");
    getchar();
}

void tampilkanData(){
    system("cls");

    printf("========================================\n");
    printf("          DAFTAR INVENTORY KIKING\n");
    printf("========================================\n");

    for(int k=1;k<=5;k++){
        printf("\n[%s]\n",namaKelompok[k-1]);

        int ada=0;

        for(int i=0;i<n;i++){
            if(arr[i].kelompok==k){
                ada=1;

                printf("----------------------------------------\n");
                printf("Nama       : %s\n",arr[i].nama);
                printf("Deskripsi  : %s\n",arr[i].deskripsi);
                printf("Harga      : Rp %d\n",arr[i].harga);
            }
        }

        if(ada==0){
            printf("Belum ada barang.\n");
        }
    }

    printf("\n========================================\n");
    tungguEnter();
}

void tambahData(){
    system("cls");

    if(n>=MAX){
        printf("Inventory sudah penuh!\n");
        tungguEnter();
        return;
    }

    printf("========================================\n");
    printf("             TAMBAH DATA\n");
    printf("========================================\n");

    printf("\nKelompok Barang:\n");

    for(int i=0;i<5;i++){
        printf("%d. %s\n",i+1,namaKelompok[i]);
    }

    printf("\nPilih kelompok: ");
    scanf("%d",&arr[n].kelompok);

    if(arr[n].kelompok<1 || arr[n].kelompok>5){
        printf("Kelompok tidak valid!\n");
        tungguEnter();
        return;
    }

    printf("Nama barang: ");
    scanf(" %99[^\n]",arr[n].nama);

    printf("Deskripsi barang: ");
    scanf(" %199[^\n]",arr[n].deskripsi);

    printf("Harga barang: ");
    scanf("%d",&arr[n].harga);

    if(arr[n].harga<0){
        printf("Harga tidak valid!\n");
        tungguEnter();
        return;
    }

    n++;
    simpanFile();

    printf("\nData berhasil ditambahkan!\n");
    tungguEnter();
}


void ubahData(){
    system("cls");

    char cari[100];
    int idx=-1;
    int pilih;

    printf("========================================\n");
    printf("              UBAH DATA\n");
    printf("========================================\n");

    printf("Masukkan nama barang yang ingin diubah: ");
    scanf(" %99[^\n]",cari);

    for(int i=0;i<n;i++){
        if(strcmp(arr[i].nama,cari)==0){
            idx=i;
            break;
        }
    }

    if(idx==-1){
        printf("\nBarang tidak ditemukan!\n");
        tungguEnter();
        return;
    }

    printf("\nData ditemukan!\n");
    printf("Nama       : %s\n",arr[idx].nama);
    printf("Deskripsi  : %s\n",arr[idx].deskripsi);
    printf("Harga      : Rp %d\n",arr[idx].harga);

    printf("\nApa yang ingin diubah?\n");
    printf("1. Nama barang\n");
    printf("2. Deskripsi barang\n");
    printf("3. Harga barang\n");
    printf("Pilih: ");
    scanf("%d",&pilih);

    if(pilih==1){
        printf("\nMasukkan nama baru: ");
        scanf(" %99[^\n]",arr[idx].nama);
    }else if(pilih==2){
        printf("\nMasukkan deskripsi baru: ");
        scanf(" %199[^\n]",arr[idx].deskripsi);
    }else if(pilih==3){
        printf("\nMasukkan harga baru: ");
        scanf("%d",&arr[idx].harga);

        if(arr[idx].harga<0){
            printf("Harga tidak valid!\n");
            tungguEnter();
            return;
        }
    }else{
        printf("\nPilihan tidak valid!\n");
        tungguEnter();
        return;
    }

    simpanFile();

    printf("\nData berhasil diubah!\n");
    tungguEnter();
}


void hapusData(){
    system("cls");

    char cari[100];
    int idx=-1;

    printf("========================================\n");
    printf("              HAPUS DATA\n");
    printf("========================================\n");

    printf("Masukkan nama barang yang ingin dihapus: ");
    scanf(" %99[^\n]",cari);

    for(int i=0;i<n;i++){
        if(strcmp(arr[i].nama,cari)==0){
            idx=i;
            break;
        }
    }

    if(idx==-1){
        printf("\nBarang tidak ditemukan!\n");
        tungguEnter();
        return;
    }

    for(int i=idx;i<n-1;i++){
        arr[i]=arr[i+1];
    }

    n--;
    simpanFile();

    printf("\nData berhasil dihapus!\n");
    tungguEnter();
}

void menuUtama(){
    int pilih=0;
    int tombol;

    char *menu[]={"Tambah Data","Ubah Data","Hapus Data","Tampilkan Data","Keluar"};

    while(1){
        system("cls");

        printf("========================================\n");
        printf("       INVENTORY TOKO BANGUNAN KIKING\n");
        printf("========================================\n\n");

        for(int i=0;i<5;i++){
            if(i==pilih){
                printf("       > %s\n",menu[i]);
            }else{
                printf("         %s\n",menu[i]);
            }
        }

        printf("\n========================================\n");
        printf("Gunakan PANAH ATAS/BAWAH untuk navigasi\n");
        printf("ENTER untuk memilih menu\n");
        printf("Shortcut: T, U, H, L, K\n");
        printf("========================================\n");

        tombol=bacaTombol();

        if(tombol==KEY_UP){
            pilih--;

            if(pilih<0){
                pilih=4;
            }
        }else if(tombol==KEY_DOWN){
            pilih++;

            if(pilih>4){
                pilih=0;
            }
        }else if(tombol==KEY_ENTER){
            switch(pilih){
                case 0:
                    tambahData();
                    break;
                case 1:
                    ubahData();
                    break;
                case 2:
                    hapusData();
                    break;
                case 3:
                    tampilkanData();
                    break;
                case 4:
                    return;
            }
        }else{
            switch(tombol){
                case 'T':
                    tambahData();
                    break;
                case 'U':
                    ubahData();
                    break;
                case 'H':
                    hapusData();
                    break;
                case 'L':
                    tampilkanData();
                    break;
                case 'K':
                    return;
            }
        }
    }
}

int main(){
    bacaFile();
    menuUtama();

    system("cls");

    printf("========================================\n");
    printf("   TERIMA KASIH TELAH MENGGUNAKAN\n");
    printf("       INVENTORY TOKO BANGUNAN\n");
    printf("               KIKING\n");
    printf("========================================\n");

    return 0;
}
