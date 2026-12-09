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
void hapusTagihan();

int main(){
    int pilihan = 0;
    char inputMenu[20];

    do {
        pilihan = 0;

        tampilMenu();

        printf("Pilih menu: ");

        if(scanf("%19s", inputMenu) != 1){
            break;
        }

        if(inputMenu[0] < '1' || inputMenu[0] > '8' || inputMenu[1] != '\0'){
            printf("\nInput tidak valid! silahkan masukan angka 1-8.\n");
            continue;
        }

        pilihan = inputMenu[0] - '0';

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
                hapusTagihan();
                break;    

            case 8:
                printf("Terima Kasih telah menggunakan BillTrack!\n");
                break;

            default:
                printf("pilihan tidak valid!!!\n");
        }
    } while (pilihan !=8);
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
    printf("7. Hapus Tagihan\n");
    printf("8. keluar\n");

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
        printf("\nTagihan ke-%d\n", i+1);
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
    int nomor;

    if (jumlahTagihan == 0){
        printf("belum ada tagihan!!!, input dulu\n");
        return;
    }

    tampilkanTagihan();

    printf("\nMasukan nomor tagihan yang sudah dibayar: ");
    scanf("%d", &nomor);

    if(nomor < 1 || nomor > jumlahTagihan){
        printf("Nomor tagihan tidak valid!, cek lagi!\n");
        return;
    }

    daftarTagihan[nomor-1].status = 1;

    printf("Masukan tanggal pembayaran(DD-MM-YYYY): ");
    scanf("%10s", daftarTagihan[nomor -1].tanggalBayar);

    printf("\nStatus pembayaran berhasil diperbarui!\n");
}

void cariTagihan(){
    char keyword[50];
    int ditemukan = 0;

    printf("\n===== CARI TAGIHAN =====\n");
    printf("Masukan nama tagihan: ");
    scanf(" %49[^\n]", keyword);

    for (int i = 0; i < jumlahTagihan; i++){
        if(strcmp(daftarTagihan[i].nama,keyword) == 0){
            printf("\nTagihan ditemukan! \n");
            printf("Nama        : %s\n", daftarTagihan[i].nama);
            printf("Nominal     : Rp%d\n", daftarTagihan[i].nominal);
            printf("Jatuh Tempo : %s\n", daftarTagihan[i].jatuhTempo);

            if (daftarTagihan[i].status == 0){
                printf("Status  : BELUM LUNAS!\n");
            } else {
                printf("Status  : LUNAS\n");
                printf("Tanggal Bayar: %s\n", daftarTagihan[i].tanggalBayar);
            }
            ditemukan = 1;
            break;
        }
    }

    if(ditemukan == 0){
        printf("\nTagihan tidak ditemukan! cek lagi!\n");
    }

}

void urutkanTagihan(){
    struct Tagihan sementara;

    int hari1, bulan1, tahun1;
    int hari2, bulan2, tahun2;

    if(jumlahTagihan == 0){
        printf("\nBelum ada data tagihan\n");
        return;
    }

    for(int i = 0; i < jumlahTagihan - 1; i++){
        for(int j = 0; j < jumlahTagihan - i - 1; j++){

            sscanf(daftarTagihan[j].jatuhTempo,"%d-%d-%d", &hari1, &bulan1, &tahun1);
            sscanf(daftarTagihan[j +1].jatuhTempo, "%d-%d-%d", &hari2, &bulan2, &tahun2);

            if (tahun1 > tahun2 || (tahun1 == tahun2 && bulan1 > bulan2) 
                                || (tahun1 == tahun2 && bulan1 == bulan2 && hari1 > hari2)){
                                    sementara = daftarTagihan[j];
                                    daftarTagihan[j] = daftarTagihan[j + 1];
                                    daftarTagihan [j + 1] = sementara;
                                }
        }
    }

    printf("\n===== URUTAN JATUH TEMPO TERDEKAT =====\n");

    for(int i = 0; i < jumlahTagihan; i++){
        printf("\n%d. %s", i + 1, daftarTagihan[i].nama);
        printf("\n  Nominal     : Rp%d", daftarTagihan[i].nominal);
        printf("\n  Jatuh Tempo : %s", daftarTagihan[i].jatuhTempo);

        if(daftarTagihan[i].status == 0){
            printf("\n  Status  : BELUM LUNAS!\n");
        } else {
            printf("\n  Status  : LUNAS\n");
        }
    }
}

void rekapTagihan(){
    int jumlahLunas = 0;
    int jumlahBelumLunas = 0;

    int totalTagihan = 0;
    int totalLunas = 0;
    int totalBelumLunas = 0;

    for (int i = 0; i < jumlahTagihan; i++){
        totalTagihan += daftarTagihan[i].nominal;
        
        if (daftarTagihan[i].status == 1){
            jumlahLunas++;
            totalLunas+= daftarTagihan[i].nominal;
        } else {
            jumlahBelumLunas++;
            totalBelumLunas+= daftarTagihan[i].nominal;
        }
    }

    printf("\n===== REKAP TAGIHAN BILLTRACK =====\n");
    printf("Jumlah seluruh tagihan  : %d\n", jumlahTagihan);
    printf("Tagihan sudah lunas     : %d\n", jumlahLunas);
    printf("Tagihan belum lunas     : %d\n", jumlahBelumLunas);
    
    printf("\nTotal seluruh tagihan : Rp%d\n", totalTagihan);
    printf("Total sudah dibayar     : Rp%d\n", totalLunas);
    printf("Total belum bayar       : Rp%d\n", totalBelumLunas);
}

void hapusTagihan(){
    int nomor;
    char konfirmasi;

    if(jumlahTagihan == 0){
        printf("\nBelum ada data tagihan! mau hapus apa?\n");
        return;
    }

    tampilkanTagihan();

    printf("\nMasukan nomor tagihan yang ingin dihapus: ");
    scanf("%d", &nomor);

    if(nomor < 1 || nomor > jumlahTagihan){
        printf("\nNomor tagihan tidak valid! cek lagi!\n");
        return;
    }

    printf("Yakin ingin menghapus tagihan ini? (Y/N): ");
    scanf(" %c", &konfirmasi);

    if(konfirmasi == 'Y' || konfirmasi == 'y'){
        for(int i = nomor - 1; i < jumlahTagihan - 1; i++){
            daftarTagihan[i] = daftarTagihan[i + 1];
        }

        jumlahTagihan--;

        printf("\nTagihan berhasil dihapus\n");
    }else {
        printf("\nPenghapusan dibatalkan!\n");
    }
}