/**
 * PROGRAM: MyGrade Companion (IPK Tracker)
 * DESKRIPSI: Memenuhi Syarat UAS Dasar Pemrograman
 * FITUR: CRUD, Sorting, Searching, File Handling, Pointer, Struct, Enum
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- KONSTANTA & WARNA (Agar Tampilan Menarik) ---
#define MAX_DATA 50
#define FILE_NAME "database_ipk.txt"

// Kode warna ANSI (Bekerja di Terminal VS Code)
#define MERAH "\033[1;31m"
#define HIJAU "\033[1;32m"
#define KUNING "\033[1;33m"
#define BIRU "\033[1;34m"
#define RESET "\033[0m"

// --- [STRUCT & ENUM] ---
typedef enum
{
    AMAN,    // 0
    WASPADA, // 1
    BAHAYA   // 2
} StatusEvaluasi;

typedef struct
{
    int semester;
    int sks;
    float ips;
    StatusEvaluasi status;
    char catatan[100]; // Alasan/Evaluasi diri
} DataSemester;

// --- VARIABEL GLOBAL (ARRAY) ---
DataSemester riwayat[MAX_DATA];
int jumlahData = 0;

// --- PROTOTYPE FUNGSI (MODULARISASI) ---
void loadData();
void saveData();
void tambahData();
void tampilkanData();
void ubahData();
void hapusData();
void urutkanData();    // Sorting
void cariData();       // Searching
void simulasiTarget(); // Fitur Spesial (Matematika)
void printGaris();
const char *getStatusLabel(StatusEvaluasi s);

// --- MAIN PROGRAM ---
int main()
{
    loadData(); // Baca file saat program mulai
    int pilihan;

    do
    {
        // system("cls"); // Gunakan ini jika di Windows CMD biasa
        // system("clear"); // Gunakan ini di Mac/Linux

        printf("\n%s=== MY GRADE COMPANION ===%s\n", BIRU, RESET);
        printf("[1] Tambah Data Semester\n");
        printf("[2] Tampilkan Riwayat & IPK\n");
        printf("[3] Ubah Data\n");
        printf("[4] Hapus Data\n");
        printf("[5] Urutkan (Ranking IPS Tertinggi)\n");
        printf("[6] Cari Data Semester\n");
        printf("%s[7] Simulasi Target IPK (Fitur Spesial)%s\n", KUNING, RESET);
        printf("[0] Simpan & Keluar\n");
        printf("Pilihan: ");
        scanf("%d", &pilihan);
        getchar(); // Membersihkan buffer newline

        switch (pilihan)
        {
        case 1:
            tambahData();
            break;
        case 2:
            tampilkanData();
            break;
        case 3:
            ubahData();
            break;
        case 4:
            hapusData();
            break;
        case 5:
            urutkanData();
            break;
        case 6:
            cariData();
            break;
        case 7:
            simulasiTarget();
            break;
        case 0:
            saveData();
            printf("Data tersimpan. Bye!\n");
            break;
        default:
            printf("%sPilihan tidak valid!%s\n", MERAH, RESET);
        }
    } while (pilihan != 0);

    return 0;
}

// --- IMPLEMENTASI FUNGSI ---

// [FILE HANDLING] Membaca data dari file txt
void loadData()
{
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL)
        return; // Jika file belum ada, abaikan

    jumlahData = 0;
    while (fscanf(fp, "%d %d %f %d %[^\n]",
                  &riwayat[jumlahData].semester,
                  &riwayat[jumlahData].sks,
                  &riwayat[jumlahData].ips,
                  (int *)&riwayat[jumlahData].status,
                  riwayat[jumlahData].catatan) != EOF)
    {
        jumlahData++;
    }
    fclose(fp);
}

// [FILE HANDLING] Menyimpan data ke file txt
void saveData()
{
    FILE *fp = fopen(FILE_NAME, "w");
    for (int i = 0; i < jumlahData; i++)
    {
        fprintf(fp, "%d %d %.2f %d %s\n",
                riwayat[i].semester,
                riwayat[i].sks,
                riwayat[i].ips,
                riwayat[i].status,
                riwayat[i].catatan);
    }
    fclose(fp);
}

// Helper untuk label Enum
const char *getStatusLabel(StatusEvaluasi s)
{
    switch (s)
    {
    case AMAN:
        return "AMAN";
    case WASPADA:
        return "WASPADA";
    case BAHAYA:
        return "BAHAYA";
    default:
        return "-";
    }
}

// [CRUD] Create
void tambahData()
{
    if (jumlahData >= MAX_DATA)
    {
        printf("Memori penuh!\n");
        return;
    }

    DataSemester *baru = &riwayat[jumlahData]; // [POINTER] Mengarah ke array slot kosong

    printf("\n--- Input Data Semester ---\n");
    printf("Semester ke: ");
    scanf("%d", &baru->semester);
    printf("Jumlah SKS: ");
    scanf("%d", &baru->sks);
    printf("IPS (0.00 - 4.00): ");
    scanf("%f", &baru->ips);
    getchar(); // Clear buffer

    // Logika Otomatis menentukan Status Enum
    if (baru->ips >= 3.5)
        baru->status = AMAN;
    else if (baru->ips >= 3.0)
        baru->status = WASPADA;
    else
        baru->status = BAHAYA;

    printf("Catatan Evaluasi (Singkat): ");
    scanf("%[^\n]", baru->catatan);

    jumlahData++;
    printf("%sData berhasil ditambahkan!%s\n", HIJAU, RESET);
}

// [CRUD] Read + Operator Matematika IPK
void tampilkanData()
{
    if (jumlahData == 0)
    {
        printf("Belum ada data.\n");
        return;
    }

    float totalPoin = 0;
    int totalSks = 0;

    printGaris();
    printf("| %-3s | %-3s | %-4s | %-8s | %-20s |\n", "Sem", "SKS", "IPS", "Status", "Catatan");
    printGaris();

    for (int i = 0; i < jumlahData; i++)
    {
        // Mewarnai output berdasarkan kondisi
        char *warna = RESET;
        if (riwayat[i].status == BAHAYA)
            warna = MERAH;
        else if (riwayat[i].status == AMAN)
            warna = HIJAU;

        printf("| %-3d | %-3d | %s%-4.2f%s | %s%-8s%s | %-20s |\n",
               riwayat[i].semester,
               riwayat[i].sks,
               warna, riwayat[i].ips, RESET,
               warna, getStatusLabel(riwayat[i].status), RESET,
               riwayat[i].catatan);

        // Kalkulasi IPK Kumulatif
        totalPoin += (riwayat[i].ips * riwayat[i].sks);
        totalSks += riwayat[i].sks;
    }
    printGaris();

    if (totalSks > 0)
    {
        float ipk = totalPoin / totalSks;
        printf(">> Total SKS: %d\n", totalSks);
        printf(">> IPK Kumulatif Saat Ini: %s%.2f%s\n", BIRU, ipk, RESET);
    }
}

// [CRUD] Update (Menggunakan Pointer)
void ubahData()
{
    int sem, found = 0;
    printf("Masukkan Semester yang mau diedit: ");
    scanf("%d", &sem);

    // [SEARCHING] Linear Search sederhana untuk update
    for (int i = 0; i < jumlahData; i++)
    {
        if (riwayat[i].semester == sem)
        {
            printf("Data Ditemukan. Masukkan Nilai Baru:\n");

            // Pointer 'ptr' menunjuk ke data yang mau diubah
            DataSemester *ptr = &riwayat[i];

            printf("IPS Baru: ");
            scanf("%f", &ptr->ips);

            // Update status otomatis
            if (ptr->ips >= 3.5)
                ptr->status = AMAN;
            else if (ptr->ips >= 3.0)
                ptr->status = WASPADA;
            else
                ptr->status = BAHAYA;

            printf("%sData berhasil diupdate!%s\n", HIJAU, RESET);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("%sData tidak ditemukan!%s\n", MERAH, RESET);
}

// [CRUD] Delete
void hapusData()
{
    int sem, found = 0;
    printf("Hapus data semester ke: ");
    scanf("%d", &sem);

    for (int i = 0; i < jumlahData; i++)
    {
        if (riwayat[i].semester == sem)
        {
            // Geser semua data setelahnya ke kiri
            for (int j = i; j < jumlahData - 1; j++)
            {
                riwayat[j] = riwayat[j + 1];
            }
            jumlahData--;
            found = 1;
            printf("%sData berhasil dihapus.%s\n", HIJAU, RESET);
            break;
        }
    }
    if (!found)
        printf("%sData tidak ditemukan!%s\n", MERAH, RESET);
}

// [SORTING] Bubble Sort (Descending berdasarkan IPS)
void urutkanData()
{
    if (jumlahData < 2)
        return;

    for (int i = 0; i < jumlahData - 1; i++)
    {
        for (int j = 0; j < jumlahData - i - 1; j++)
        {
            if (riwayat[j].ips < riwayat[j + 1].ips)
            { // Descending
                DataSemester temp = riwayat[j];
                riwayat[j] = riwayat[j + 1];
                riwayat[j + 1] = temp;
            }
        }
    }
    printf("%sData berhasil diurutkan berdasarkan IPS tertinggi!%s\n", HIJAU, RESET);
    tampilkanData();
}

// [SEARCHING] Mencari data spesifik
void cariData()
{
    int sem, found = 0;
    printf("Cari Semester ke: ");
    scanf("%d", &sem);

    for (int i = 0; i < jumlahData; i++)
    {
        if (riwayat[i].semester == sem)
        {
            printf("\n--- DITEMUKAN ---\n");
            printf("Semester : %d\n", riwayat[i].semester);
            printf("SKS      : %d\n", riwayat[i].sks);
            printf("IPS      : %.2f\n", riwayat[i].ips);
            printf("Catatan  : %s\n", riwayat[i].catatan);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("%sData tidak ditemukan.%s\n", MERAH, RESET);
}

// [FITUR SPESIAL] Logika Matematika Simulasi
void simulasiTarget()
{
    float totalPoin = 0;
    int totalSks = 0;

    // Hitung kondisi saat ini
    for (int i = 0; i < jumlahData; i++)
    {
        totalPoin += (riwayat[i].ips * riwayat[i].sks);
        totalSks += riwayat[i].sks;
    }

    if (totalSks == 0)
    {
        printf("Isi data semester dulu ya!\n");
        return;
    }

    float ipkSaatIni = totalPoin / totalSks;
    float target;
    int sisaSks;

    printf("\n=== %sSIMULASI TARGET KELULUSAN%s ===\n", KUNING, RESET);
    printf("IPK Kamu Sekarang: %.2f\n", ipkSaatIni);
    printf("Masukkan Target IPK Lulus: ");
    scanf("%f", &target);
    printf("Sisa SKS yang akan diambil: ");
    scanf("%d", &sisaSks);

    int totalSksNanti = totalSks + sisaSks;
    // Rumus: (Target * TotalSKS) - PoinYangSudahAda
    float poinDibutuhkan = (target * totalSksNanti) - totalPoin;
    float targetPerSem = poinDibutuhkan / sisaSks;

    printf("\n---------------------------------\n");
    if (targetPerSem > 4.00)
    {
        printf("%sHampir Mustahil!%s Kamu butuh rata-rata %.2f di sisa semester.\n", MERAH, RESET, targetPerSem);
        printf("Saran: Coba turunkan sedikit targetmu agar realistis.\n");
    }
    else if (targetPerSem < 0)
    {
        printf("%sAman Banget!%s IPK kamu sudah di atas target.\n", HIJAU, RESET);
        printf("Asal lulus aja udah tercapai kok.\n");
    }
    else
    {
        printf("Strategi: Kamu harus dapet rata-rata IPS %s%.2f%s\n", BIRU, targetPerSem, RESET);
        printf("di setiap semester sisa untuk mencapai target %.2f.\n", target);
    }
    printf("---------------------------------\n");
}

void printGaris()
{
    printf("+-----+-----+------+----------+----------------------+\n");
}