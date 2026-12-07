#include <stdio.h>
#include <string.h>

#define MAX_TAGIHAN 20

struct Tagihan
{
    char nama[50];
    int nominal;
    char jatuhTempo[11];
    int status;
    char tanggalBayar[11];
};

struct Tagihan
daftarTagihan[MAX_TAGIHAN];

int jumlahTagihan = 0;

void tampilMenu();
void tambahTagihan();
void tampilkanTagihan();
void ubahStatus();
void cariTagihan();
void urutkanTagihan();
void rekapTagihan();

int main(){
    int pilihan;

    do {
        tampilMenu();

        printf("Pilih menu: ");
        scanf("%d", &pilihan);

        switch (pilihan){
            case 1:
                tambahTagihan();
                break;

            case 2:
                tampilkanTagihan();
                break;

            case 3:
                ubahStatus();
                break;
            
            case 4:
                cariTagihan();
                break;

            case 5:
                urutkanTagihan();
                break;

            case 6:
                rekapTagihan();
                break;

            case 7:
                printf("Terima Kasih telah menggunakan BillTrack!\n");
                break;

            default:
                printf("pilihan tidak valid!!!\n");
        }
    } while (pilihan !=7);
    return 0;
}

void tampilMenu(){
    printf("\n======== BILLTRACK ========\n");
    printf("1. Tambah Tagihan\n");
    printf("2. Tampilkan Tagihan\n");
    printf("3. Ubah Status Tagihan\n");
    printf("4. Cari Tagihan\n");
    printf("5. Urutkan Tagihan\n");
    printf("6. Rekap Tagihan saya\n");
    printf("7. Keluar\n");

printf("===========================\n");
}

void tambahTagihan(){
    if (jumlahTagihan >=MAX_TAGIHAN) {
        printf("\nKapasitas tagihan sudah full!!!\n");
        return;
    }

    printf("\n===== TAMBAH TAGIHAN =====\n");

    printf("Nama Tagihan: ");
    scanf(" %49[^\n]", daftarTagihan[jumlahTagihan].nama);

    printf("Nominal: ");
    if (scanf("%d", &daftarTagihan[jumlahTagihan].nominal) !=1 ||

    daftarTagihan[jumlahTagihan].nominal <= 0){
        printf("Nominal tidak valid!\n");
        return;
    }

    printf("Tanggal jatuh tempo (DD-MM-YYYY): ");
    scanf("%10s", daftarTagihan[jumlahTagihan].jatuhTempo);

    daftarTagihan[jumlahTagihan].status = 0;

    strcpy(daftarTagihan[jumlahTagihan].tanggalBayar, "");

    jumlahTagihan++;

    printf("\nTagihan berhasil ditambahkan!\n");
}

void tampilkanTagihan(){
    printf("\n===== DAFTAR TAGIHAN =====\n");

    if (jumlahTagihan == 0){
        printf("belum ada tagihan.\n");
        return;
    }

    for (int i = 0; i < jumlahTagihan; i++){
        printf("\nTagihan ke%d\n", i+1);
        printf("Nama        : %s\n", daftarTagihan[i].nama);
        printf("Nominal     : Rp%d\n", daftarTagihan[i].nominal);
        printf("Jatuh Tempo : %s\n", daftarTagihan[i].jatuhTempo);

        if (daftarTagihan[i].status == 0){
            printf("Status  : BELUM LUNAS!\n");
        } else {
            printf("Status  : LUNAS\n");
            printf("Tanggal bayar: %s\n", daftarTagihan[i].tanggalBayar);
        }

    }
}

void ubahStatus(){
    printf("belum di update bro!");
}

void cariTagihan(){
    printf("belum di update bro!");
}

void urutkanTagihan(){
    printf("belum di update bro!");
}

void rekapTagihan(){
    printf("belum di update bro!");
}