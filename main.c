#include <stdio.h>   // Untuk fungsi input-output (printf, fprintf, fopen, fclose)
#include <stdlib.h>  // Untuk fungsi umum seperti atoi dan system
#include <string.h>  // Untuk manipulasi string seperti strcpy dan strcspn
#include <ctype.h>   // Untuk pengecekan karakter seperti isdigit dan toupper

#define MAX_ITEM 5   // Menentukan jumlah mata pelajaran

// ===================== STRUKTUR DATA =====================

// Struktur untuk menyimpan data mata pelajaran
typedef struct {
    char nama[30];     // Nama mata pelajaran
    int kkm;           // Nilai KKM mata pelajaran
    int nilai;         // Nilai siswa
    char status[15];   // Status kelulusan (LULUS / TIDAK LULUS)
} Mapel;


// ===================== FUNGSI BANTU =====================

// Menghapus karakter newline '\n' dari input fgets
void trim(char str[]){
    str[strcspn(str, "\n")] = '\0';
}

// Mengecek apakah nama mengandung angka
// Return 1 = valid, 0 = tidak valid
int validNama(char str[]){
    // Mengecek setiap karakter sampai akhir string
    for(int i = 0; str[i] != '\0'; i++){
        // Jika ditemukan angka maka nama tidak valid
        if(isdigit(str[i])){
            return 0;
        }
    }
    return 1; // Jika tidak ada angka maka valid
}

// Mengecek apakah input hanya berisi angka
// Return 1 = valid angka, 0 = tidak valid
int validAngka(char str[]){
    // Mengecek setiap karakter
    for(int i = 0; str[i] != '\0'; i++){
        // Jika ada karakter selain angka maka tidak valid
        if(!isdigit(str[i])){
            return 0;
        }
    }
    return 1;
}


// ===================== TAMPIL TABEL AWAL =====================

// Menampilkan daftar mata pelajaran dan KKM sebelum input nilai
void tampilTabelAwal(Mapel m[]){
    printf("======================================================\n");
    printf("| %-2s | %-22s | %-6s |\n", "No", "Mata Pelajaran", "KKM");
    printf("======================================================\n");

    // Perulangan untuk menampilkan seluruh mapel
    for(int i = 0; i < MAX_ITEM; i++){
        printf("| %-2d | %-22s | %-6d |\n",
               i+1,        // Nomor urut
               m[i].nama,  // Nama mapel
               m[i].kkm);  // Nilai KKM
    }

    printf("======================================================\n");
}


// ===================== HITUNG RATA-RATA =====================

// Menghitung rata-rata seluruh nilai siswa
float hitungRata(Mapel m[]){
    int total = 0;  // Menyimpan total nilai

    // Menjumlahkan semua nilai
    for(int i = 0; i < MAX_ITEM; i++){
        total += m[i].nilai;
    }

    // Mengembalikan hasil rata-rata
    return total / (float)MAX_ITEM;
}


// ===================== TENTUKAN PREDIKAT =====================

// Menentukan predikat berdasarkan rata-rata
char tentukanPredikat(float rata){
    if(rata >= 86){
        return 'A';
    }else if(rata >= 80){
        return 'B';
    }else if(rata >= 70){
        return 'C';
    }else{
        return 'D';
    }
}


// ===================== CETAK KE FILE =====================

// Mencetak seluruh data rapor ke file .txt
void cetakFile(Mapel m[],
               char nama[],
               char nis[],
               char kelas[],
               char sekolah[],
               float rata,
               char predikat){

    char namaFile[50];

    // Membuat nama file berdasarkan NIS
    sprintf(namaFile, "rapor%s.txt", nis);

    // Membuka file dalam mode write (menimpa jika sudah ada)
    FILE *fp = fopen(namaFile, "w");

    // Jika file gagal dibuat
    if(fp == NULL){
        printf("Gagal membuat file!\n");
        return;
    }

    // Menulis header rapor
    fprintf(fp,"================================================================\n");
    fprintf(fp,"                     NILAI RAPOR SISWA\n");
    fprintf(fp,"================================================================\n");

    // Menulis identitas siswa
    fprintf(fp,"Nama Siswa   : %s\n",nama);
    fprintf(fp,"NIS          : %s\n",nis);
    fprintf(fp,"Kelas        : %s\n",kelas);
    fprintf(fp,"Nama Sekolah : %s\n\n",sekolah);

    // Menulis tabel nilai
    fprintf(fp,"================================================================\n");
    fprintf(fp,"| %-2s | %-22s | %-6s | %-7s | %-12s |\n",
            "No","Mata Pelajaran","KKM","Nilai","Status");
    fprintf(fp,"================================================================\n");

    // Perulangan untuk mencetak setiap mata pelajaran
    for(int i = 0; i < MAX_ITEM; i++){
        fprintf(fp,"| %-2d | %-22s | %-6d | %-7d | %-12s |\n",
                i+1,
                m[i].nama,
                m[i].kkm,
                m[i].nilai,
                m[i].status);
    }

    // Menulis rata-rata dan predikat
    fprintf(fp,"================================================================\n");
    fprintf(fp,"Rata-rata : %.2f\n",rata);
    fprintf(fp,"Predikat  : %c\n",predikat);
    fprintf(fp,"================================================================\n");

    fclose(fp); // Menutup file

    printf("\nRapor berhasil dicetak: %s\n",namaFile);
}


// ===================== MAIN PROGRAM =====================

int main(){

    // Inisialisasi data mata pelajaran dan KKM
    Mapel data[MAX_ITEM] = {
        {"Pemrograman Web",76,0,"-"},
        {"Pemrograman Mobile",76,0,"-"},
        {"Basis Data",76,0,"-"},
        {"PBO",76,0,"-"},
        {"Kewirausahaan",79,0,"-"}
    };

    tampilTabelAwal(data); // Menampilkan daftar mapel awal

    char nama[50], nis[20], kelas[20], sekolah[50];
    char temp[50];        // Variabel sementara untuk input angka
    char konfirmasi;      // Untuk menyimpan pilihan Y/N
    float rata;           // Untuk menyimpan rata-rata
    char predikat;        // Untuk menyimpan predikat

    // ================= INPUT IDENTITAS =================

    // Input nama dengan validasi
    do{
        printf("\n=== INPUT IDENTITAS SISWA ===\n");
        printf("Nama Siswa     : ");
        fgets(nama, sizeof(nama), stdin);
        trim(nama);

        if(!validNama(nama)){
            printf("Nama tidak boleh mengandung angka!\n");
        }

    }while(!validNama(nama));

    // Input NIS dengan validasi angka
    do{
        printf("NIS            : ");
        fgets(temp, sizeof(temp), stdin);
        trim(temp);

        if(!validAngka(temp)){
            printf("NIS harus berupa angka!\n");
        }

    }while(!validAngka(temp));

    strcpy(nis, temp); // Menyimpan NISN yang valid

    // Input kelas dan sekolah
    printf("Kelas          : ");
    fgets(kelas, sizeof(kelas), stdin);
    trim(kelas);

    printf("Nama Sekolah   : ");
    fgets(sekolah, sizeof(sekolah), stdin);
    trim(sekolah);


    // ================= INPUT NILAI =================

    while(1){

        printf("\n=== INPUT NILAI MATA PELAJARAN ===\n");

        // Perulangan untuk setiap mata pelajaran
        for(int i = 0; i < MAX_ITEM; i++){

            do{
                printf("Nilai %-22s : ", data[i].nama);
                fgets(temp, sizeof(temp), stdin);
                trim(temp);

                // Validasi agar hanya angka
                if(!validAngka(temp)){
                    printf("Nilai harus angka!\n");
                    continue;
                }

                // Mengubah string menjadi integer
                data[i].nilai = atoi(temp);

                // Validasi range nilai
                if(data[i].nilai < 0 || data[i].nilai > 100){
                    printf("Nilai harus antara 0 - 100!\n");
                }

            }while(!validAngka(temp) ||
                   data[i].nilai < 0 ||
                   data[i].nilai > 100);

            // Menentukan status kelulusan berdasarkan KKM
            if(data[i].nilai >= data[i].kkm){
                strcpy(data[i].status,"LULUS");
            }else{
                strcpy(data[i].status,"TIDAK LULUS");
            }
        }

        system("cls"); // Membersihkan layar

        // Menghitung rata-rata dan menentukan predikat
        rata = hitungRata(data);
        predikat = tentukanPredikat(rata);

        // Menampilkan hasil rapor
        printf("================================================================\n");
        printf("                     NILAI RAPOR SISWA\n");
        printf("================================================================\n");
        printf("Nama Siswa   : %s\n",nama);
        printf("NIS          : %s\n",nis);
        printf("Kelas        : %s\n",kelas);
        printf("Nama Sekolah : %s\n\n",sekolah);

        printf("================================================================\n");
        printf("| %-2s | %-22s | %-5s | %-7s | %-12s |\n",
               "No","Mapel","KKM","Nilai","Status");
        printf("================================================================\n");

        for(int i = 0; i < MAX_ITEM; i++){
            printf("| %-2d | %-22s | %-5d | %-7d | %-12s |\n",
                   i+1, data[i].nama, data[i].kkm, data[i].nilai, data[i].status);
        }

        printf("================================================================\n");
        printf("Rata-rata : %.2f\n",rata);
        printf("Predikat  : %c\n",predikat);
        printf("================================================================\n");

        // Konfirmasi apakah ingin mencetak rapor
        do{
            printf("\nApakah data sudah valid?\n");
            printf("Tekan [Y] untuk Cetak rapor\n");
            printf("Tekan [N] untuk Input ulang nilai\n");
            printf("Input [Y/N] : ");
            fgets(temp, sizeof(temp), stdin);

            // Mengambil huruf pertama dan mengubah menjadi huruf besar
            konfirmasi = toupper(temp[0]);

        }while(konfirmasi != 'Y' && konfirmasi != 'N');

        // Jika memilih Y maka cetak file, Jika pilih N, ulang input nilai
        if(konfirmasi == 'Y'){
            cetakFile(data,nama,nis,kelas,sekolah,rata,predikat);
            break;
        }

        system("cls"); // Jika pilih N, ulang input nilai
    }

    return 0; // Program selesai
}
