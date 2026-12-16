/*
 * ===========================================================
 *  PET ADOPTION MANAGEMENT SYSTEM
 *  COMP6360004 - Algorithm and Programming (Final Project)
 * ===========================================================
 *  Fitur utama:
 *   - Menu, Input, Output
 *   - CRUD (Create, Read, Update, Delete) data hewan
 *   - Proses adopsi & pengembalian (return) hewan
 *   - Searching : Binary Search (rekursif) by ID,
 *                 Linear Search by Nama & Jenis hewan
 *   - Sorting   : Bubble, Selection, Quick Sort (rekursif)
 *   - File      : pets.txt (data), adoption_log.txt (riwayat)
 *
 *  Kompatibel dengan Dev-C++ 5.11 (TDM-GCC 4.9.2) setelan default
 *  (gaya C89: semua variabel dideklarasikan di awal blok).
 *
 *  Topik materi yang dipakai:
 *   - Operator, Operand, Arithmetic : perhitungan biaya adopsi, umur, statistik
 *   - Selection (if / switch)       : validasi, menu, aturan biaya
 *   - Repetition (for/while/do)     : menu loop, input validation, tabel
 *   - Pointers and Arrays           : pointer traversal, array statistik, pointer arithmetic
 *   - Function and Recursion        : binary search, quick sort, sum fee rekursif
 *   - Structure and Union           : struct Pet, union PetDetail (detail per jenis hewan)
 *   - Memory Allocation             : malloc, realloc, free (array dinamis)
 *   - File Processing               : fopen, fgets, fprintf, fclose
 * ===========================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define DATA_FILE   "pets.txt"
#define LOG_FILE    "adoption_log.txt"
#define STR_LEN     50
#define PHONE_LEN   20
#define DATE_LEN    16
#define INIT_CAP    4
#define MAX_FIELDS  12
#define VACCINE_FEE 150000.0   /* biaya vaksin jika belum divaksin */

/* ---------- ENUM jenis hewan ---------- */
enum Species { DOG = 1, CAT, BIRD, RABBIT };

/* ---------- UNION: detail khusus tiap jenis hewan ----------
 * Hanya satu anggota yang dipakai sesuai jenis hewannya
 * sehingga memori dibagi bersama (hemat memori).            */
typedef union {
    int   trainingLevel;   /* DOG    : level latihan 0-5       */
    char  furType[16];     /* CAT    : tipe bulu (Short/Long)  */
    float wingspanCm;      /* BIRD   : rentang sayap (cm)      */
    int   litterTrained;   /* RABBIT : 1 = sudah litter-train  */
} PetDetail;

/* ---------- STRUCT data hewan ---------- */
typedef struct {
    int       id;
    char      name[STR_LEN];
    int       species;            /* nilai enum Species */
    char      breed[STR_LEN];
    int       ageMonths;          /* umur dalam bulan */
    int       vaccinated;         /* 1 = sudah, 0 = belum */
    PetDetail detail;
    int       adopted;            /* 0 = tersedia, 1 = sudah diadopsi */
    char      adopterName[STR_LEN];
    char      adopterPhone[PHONE_LEN];
    char      adoptDate[DATE_LEN];
    double    feePaid;            /* biaya yang dibayar saat adopsi */
} Pet;

/* ---------- STRUCT database (array dinamis) ---------- */
typedef struct {
    Pet *data;      /* dialokasikan dengan malloc/realloc */
    int  count;
    int  capacity;
    int  nextId;
} Database;

/* ================= PROTOTYPE ================= */
/* utilitas input */
void   readLine(const char *prompt, char *buf, int size);
int    readInt(const char *prompt, int min, int max);
double readDouble(const char *prompt, double min, double max);
void   pressEnter(void);
void   getToday(char *out, int size);
int    containsIgnoreCase(const char *text, const char *key);

/* helper hewan */
const char *speciesName(int s);
double calculateFee(const Pet *p);
void   formatAge(int months, char *out, size_t size);
void   detailToString(const Pet *p, char *out, size_t size);
void   inputDetail(Pet *p);
int    selectSpecies(void);

/* memori & database */
void   initDatabase(Database *db);
void   ensureCapacity(Database *db);
void   freeDatabase(Database *db);
int    findIndexById(const Database *db, int id);

/* file */
void   loadData(Database *db);
void   saveData(const Database *db);
void   appendLog(const char *type, const Pet *p, double fee);
void   showHistory(void);

/* CRUD */
void   addPet(Database *db);
void   viewPets(const Database *db);
void   updatePet(Database *db);
void   deletePet(Database *db);
void   printTableHeader(void);
void   printTableRow(const Pet *p);
void   printPetDetail(const Pet *p);

/* adopsi */
void   adoptPet(Database *db);
void   returnPet(Database *db);

/* searching */
int    binarySearchId(const Pet *arr, int low, int high, int target);
void   searchMenu(Database *db);

/* sorting */
int    comparePets(const Pet *a, const Pet *b, int key, int asc);
void   swapPets(Pet *a, Pet *b);
void   bubbleSort(Pet *arr, int n, int key, int asc);
void   selectionSort(Pet *arr, int n, int key, int asc);
int    partition(Pet *arr, int low, int high, int key, int asc);
void   quickSort(Pet *arr, int low, int high, int key, int asc);
void   sortMenu(Database *db);

/* statistik */
double sumFeePaid(const Pet *p, int n);
void   showStatistics(const Database *db);

/* ================= MAIN ================= */
int main(void)
{
    Database db;
    int choice;

    initDatabase(&db);
    loadData(&db);

    do {
        printf("\n=========================================\n");
        printf("      PET ADOPTION MANAGEMENT SYSTEM\n");
        printf("=========================================\n");
        printf(" 1. Tambah Hewan (Create)\n");
        printf(" 2. Lihat Semua Hewan (Read)\n");
        printf(" 3. Ubah Data Hewan (Update)\n");
        printf(" 4. Hapus Hewan (Delete)\n");
        printf(" 5. Cari Hewan (Searching)\n");
        printf(" 6. Urutkan Hewan (Sorting)\n");
        printf(" 7. Adopsi Hewan\n");
        printf(" 8. Batalkan / Kembalikan Adopsi\n");
        printf(" 9. Statistik\n");
        printf("10. Riwayat Adopsi (dari file)\n");
        printf(" 0. Simpan & Keluar\n");
        printf("-----------------------------------------\n");
        choice = readInt("Pilih menu [0-10]: ", 0, 10);

        switch (choice) {
            case 1:  addPet(&db);        break;
            case 2:  viewPets(&db);      break;
            case 3:  updatePet(&db);     break;
            case 4:  deletePet(&db);     break;
            case 5:  searchMenu(&db);    break;
            case 6:  sortMenu(&db);      break;
            case 7:  adoptPet(&db);      break;
            case 8:  returnPet(&db);     break;
            case 9:  showStatistics(&db);break;
            case 10: showHistory();      break;
            case 0:
                saveData(&db);
                printf("\nData disimpan ke %s. Terima kasih!\n", DATA_FILE);
                break;
        }
        if (choice != 0) pressEnter();
    } while (choice != 0);

    freeDatabase(&db);   /* bebaskan memori dinamis */
    return 0;
}

/* ================= UTILITAS INPUT ================= */

/* Membaca satu baris teks tidak kosong. Karakter '|' diganti '-'
 * agar tidak merusak format file.                                */
void readLine(const char *prompt, char *buf, int size)
{
    char *start;
    char *p;

    while (1) {
        printf("%s", prompt);
        if (fgets(buf, size, stdin) == NULL) {
            printf("\nInput berakhir. Program ditutup.\n");
            exit(1);
        }
        buf[strcspn(buf, "\r\n")] = '\0';

        /* hapus spasi di awal */
        start = buf;
        while (*start == ' ') start++;
        if (start != buf) memmove(buf, start, strlen(start) + 1);

        if (buf[0] == '\0') {
            printf("  [!] Input tidak boleh kosong.\n");
            continue;
        }
        for (p = buf; *p; p++)      /* pointer traversal */
            if (*p == '|') *p = '-';
        return;
    }
}

int readInt(const char *prompt, int min, int max)
{
    char buf[64], *end;
    long v;
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            printf("\nInput berakhir. Program ditutup.\n");
            exit(1);
        }
        v = strtol(buf, &end, 10);
        if (end == buf || (*end != '\n' && *end != '\0')) {
            printf("  [!] Masukkan angka yang valid.\n");
        } else if (v < min || v > max) {
            printf("  [!] Angka harus antara %d dan %d.\n", min, max);
        } else {
            return (int)v;
        }
    }
}

double readDouble(const char *prompt, double min, double max)
{
    char buf[64], *end;
    double v;
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            printf("\nInput berakhir. Program ditutup.\n");
            exit(1);
        }
        v = strtod(buf, &end);
        if (end == buf || (*end != '\n' && *end != '\0'))
            printf("  [!] Masukkan angka yang valid.\n");
        else if (v < min || v > max)
            printf("  [!] Nilai harus antara %.1f dan %.1f.\n", min, max);
        else
            return v;
    }
}

void pressEnter(void)
{
    char buf[8];
    printf("\nTekan ENTER untuk melanjutkan...");
    fgets(buf, sizeof(buf), stdin);
}

void getToday(char *out, int size)
{
    time_t t = time(NULL);
    struct tm *tmv = localtime(&t);
    strftime(out, size, "%Y-%m-%d", tmv);
}

/* Cek apakah 'key' ada di dalam 'text' (tidak peka huruf besar/kecil) */
int containsIgnoreCase(const char *text, const char *key)
{
    size_t klen = strlen(key);
    if (klen == 0) return 1;
    for (; *text; text++) {                       /* pointer arithmetic */
        size_t i = 0;
        while (i < klen && text[i] &&
               tolower((unsigned char)text[i]) == tolower((unsigned char)key[i]))
            i++;
        if (i == klen) return 1;
    }
    return 0;
}

/* ================= HELPER HEWAN ================= */

const char *speciesName(int s)
{
    switch (s) {
        case DOG:    return "Anjing";
        case CAT:    return "Kucing";
        case BIRD:   return "Burung";
        case RABBIT: return "Kelinci";
        default:     return "Lainnya";
    }
}

/* Perhitungan biaya adopsi (Operator, Operand, Arithmetic):
 *  - Biaya dasar tergantung jenis hewan
 *  - Umur < 12 bulan (bayi)      : biaya +20%
 *  - Umur >= 96 bulan (senior)   : biaya -50%
 *  - Belum divaksin              : + Rp150.000 (biaya vaksin)   */
double calculateFee(const Pet *p)
{
    double fee;

    switch (p->species) {
        case DOG:    fee = 500000.0; break;
        case CAT:    fee = 400000.0; break;
        case BIRD:   fee = 300000.0; break;
        default:     fee = 250000.0; break;
    }

    if (p->ageMonths < 12)
        fee = fee * 120.0 / 100.0;
    else if (p->ageMonths >= 96)
        fee = fee * 50.0 / 100.0;

    if (!p->vaccinated)
        fee += VACCINE_FEE;

    return fee;
}

/* Konversi bulan -> "X th Y bln" memakai operator / dan % */
void formatAge(int months, char *out, size_t size)
{
    int years = months / 12;
    int rest  = months % 12;
    if (years > 0)
        snprintf(out, size, "%dth %dbln", years, rest);
    else
        snprintf(out, size, "%dbln", rest);
}

void detailToString(const Pet *p, char *out, size_t size)
{
    switch (p->species) {
        case DOG:    snprintf(out, size, "%d", p->detail.trainingLevel); break;
        case CAT:    snprintf(out, size, "%s", p->detail.furType);       break;
        case BIRD:   snprintf(out, size, "%.1f", p->detail.wingspanCm);  break;
        default:     snprintf(out, size, "%d", p->detail.litterTrained); break;
    }
}

/* Input detail khusus sesuai jenis (memakai UNION) */
void inputDetail(Pet *p)
{
    int opt;
    switch (p->species) {
        case DOG:
            p->detail.trainingLevel = readInt("Level latihan anjing [0-5]: ", 0, 5);
            break;
        case CAT:
            opt = readInt("Tipe bulu kucing (1=Short, 2=Long): ", 1, 2);
            strcpy(p->detail.furType, (opt == 1) ? "Short" : "Long");
            break;
        case BIRD:
            p->detail.wingspanCm = (float)readDouble("Rentang sayap (cm) [1-300]: ", 1, 300);
            break;
        default:
            p->detail.litterTrained = readInt("Sudah litter-train? (1=Ya, 0=Tidak): ", 0, 1);
            break;
    }
}

int selectSpecies(void)
{
    printf("Jenis hewan:\n 1. Anjing\n 2. Kucing\n 3. Burung\n 4. Kelinci\n");
    return readInt("Pilih jenis [1-4]: ", 1, 4);
}

/* ================= MEMORI & DATABASE ================= */

void initDatabase(Database *db)
{
    db->capacity = INIT_CAP;
    db->count    = 0;
    db->nextId   = 1;
    db->data     = (Pet *)malloc(db->capacity * sizeof(Pet));   /* malloc */
    if (db->data == NULL) {
        printf("Gagal mengalokasikan memori!\n");
        exit(1);
    }
}

/* Perbesar array 2x lipat (realloc) bila sudah penuh */
void ensureCapacity(Database *db)
{
    if (db->count >= db->capacity) {
        int newCap = db->capacity * 2;
        Pet *tmp = (Pet *)realloc(db->data, newCap * sizeof(Pet));
        if (tmp == NULL) {
            printf("Gagal memperbesar memori!\n");
            saveData(db);
            exit(1);
        }
        db->data = tmp;
        db->capacity = newCap;
    }
}

void freeDatabase(Database *db)
{
    free(db->data);
    db->data = NULL;
    db->count = db->capacity = 0;
}

/* Linear search internal berdasarkan ID, return index atau -1 */
int findIndexById(const Database *db, int id)
{
    const Pet *p = db->data;
    int i;
    for (i = 0; i < db->count; i++, p++)
        if (p->id == id) return i;
    return -1;
}

/* ================= FILE PROCESSING ================= */

/* Memecah baris berdasarkan '|' (in-place) */
static int splitFields(char *line, char *fields[], int maxFields)
{
    int n = 0;
    char *p = line;
    fields[n++] = p;
    while (*p) {
        if (*p == '|' && n < maxFields) {
            *p = '\0';
            fields[n++] = p + 1;
        }
        p++;
    }
    return n;
}

/* Format baris file:
 * id|nama|jenis|ras|umurBulan|vaksin|detail|adopted|adopter|telp|tanggal|biaya */
void loadData(Database *db)
{
    FILE *fp = fopen(DATA_FILE, "r");
    char line[512];
    char *f[MAX_FIELDS];
    int loaded = 0;
    Pet *p;

    if (fp == NULL) {
        printf("File %s belum ada. Mulai dengan data kosong.\n", DATA_FILE);
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;
        if (splitFields(line, f, MAX_FIELDS) < MAX_FIELDS) continue;  /* baris rusak */

        ensureCapacity(db);
        p = &db->data[db->count];
        memset(p, 0, sizeof(Pet));

        p->id = atoi(f[0]);
        strncpy(p->name, f[1], STR_LEN - 1);
        p->species = atoi(f[2]);
        if (p->species < DOG || p->species > RABBIT) continue;
        strncpy(p->breed, f[3], STR_LEN - 1);
        p->ageMonths  = atoi(f[4]);
        p->vaccinated = atoi(f[5]);

        switch (p->species) {
            case DOG:  p->detail.trainingLevel = atoi(f[6]); break;
            case CAT:  strncpy(p->detail.furType, f[6], sizeof(p->detail.furType) - 1); break;
            case BIRD: p->detail.wingspanCm = (float)atof(f[6]); break;
            default:   p->detail.litterTrained = atoi(f[6]); break;
        }

        p->adopted = atoi(f[7]);
        strncpy(p->adopterName,  f[8],  STR_LEN - 1);
        strncpy(p->adopterPhone, f[9],  PHONE_LEN - 1);
        strncpy(p->adoptDate,    f[10], DATE_LEN - 1);
        p->feePaid = atof(f[11]);

        if (p->id >= db->nextId) db->nextId = p->id + 1;
        db->count++;
        loaded++;
    }
    fclose(fp);
    printf("%d data hewan berhasil dimuat dari %s.\n", loaded, DATA_FILE);
}

void saveData(const Database *db)
{
    FILE *fp = fopen(DATA_FILE, "w");
    char detail[32];
    int i;
    const Pet *p;
    if (fp == NULL) {
        printf("[!] Gagal membuka %s untuk menulis.\n", DATA_FILE);
        return;
    }
    for (i = 0; i < db->count; i++) {
        p = &db->data[i];
        detailToString(p, detail, sizeof(detail));
        fprintf(fp, "%d|%s|%d|%s|%d|%d|%s|%d|%s|%s|%s|%.0f\n",
                p->id, p->name, p->species, p->breed, p->ageMonths,
                p->vaccinated, detail, p->adopted,
                p->adopterName[0]  ? p->adopterName  : "-",
                p->adopterPhone[0] ? p->adopterPhone : "-",
                p->adoptDate[0]    ? p->adoptDate    : "-",
                p->feePaid);
    }
    fclose(fp);
}

/* Tambahkan catatan ke file log (mode append) */
void appendLog(const char *type, const Pet *p, double fee)
{
    FILE *fp = fopen(LOG_FILE, "a");
    char today[DATE_LEN];
    if (fp == NULL) return;
    getToday(today, sizeof(today));
    fprintf(fp, "%s|%s|%d|%s|%s|%s|%.0f\n", today, type, p->id, p->name,
            p->adopterName, p->adopterPhone, fee);
    fclose(fp);
}

void showHistory(void)
{
    FILE *fp = fopen(LOG_FILE, "r");
    char line[256];
    char *f[7];
    int no = 0;

    printf("\n--- RIWAYAT ADOPSI ---\n");
    if (fp == NULL) {
        printf("Belum ada riwayat adopsi.\n");
        return;
    }
    printf("%-3s %-11s %-8s %-4s %-15s %-18s %-14s %s\n",
           "No", "Tanggal", "Tipe", "ID", "Hewan", "Adopter", "Telepon", "Biaya");
    printf("------------------------------------------------------------------------------------\n");
    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (splitFields(line, f, 7) < 7) continue;
        printf("%-3d %-11s %-8s %-4s %-15s %-18s %-14s Rp%s\n",
               ++no, f[0], f[1], f[2], f[3], f[4], f[5], f[6]);
    }
    if (no == 0) printf("Belum ada riwayat adopsi.\n");
    fclose(fp);
}

/* ================= CRUD ================= */

void printTableHeader(void)
{
    printf("\n%-4s %-15s %-8s %-15s %-10s %-7s %-12s %-10s\n",
           "ID", "Nama", "Jenis", "Ras", "Umur", "Vaksin", "Biaya (Rp)", "Status");
    printf("--------------------------------------------------------------------------------------\n");
}

void printTableRow(const Pet *p)
{
    char age[24];
    formatAge(p->ageMonths, age, sizeof(age));
    printf("%-4d %-15.15s %-8s %-15.15s %-10s %-7s %-12.0f %-10s\n",
           p->id, p->name, speciesName(p->species), p->breed, age,
           p->vaccinated ? "Ya" : "Belum",
           p->adopted ? p->feePaid : calculateFee(p),
           p->adopted ? "Diadopsi" : "Tersedia");
}

void printPetDetail(const Pet *p)
{
    char age[24];
    formatAge(p->ageMonths, age, sizeof(age));

    printf("\n+---------------- DETAIL HEWAN ----------------\n");
    printf("| ID            : %d\n", p->id);
    printf("| Nama          : %s\n", p->name);
    printf("| Jenis         : %s\n", speciesName(p->species));
    printf("| Ras           : %s\n", p->breed);
    printf("| Umur          : %s (%d bulan)\n", age, p->ageMonths);
    printf("| Vaksinasi     : %s\n", p->vaccinated ? "Sudah" : "Belum");
    switch (p->species) {
        case DOG:  printf("| Level Latihan : %d / 5\n", p->detail.trainingLevel); break;
        case CAT:  printf("| Tipe Bulu     : %s\n", p->detail.furType); break;
        case BIRD: printf("| Rentang Sayap : %.1f cm\n", p->detail.wingspanCm); break;
        default:   printf("| Litter-train  : %s\n", p->detail.litterTrained ? "Ya" : "Tidak"); break;
    }
    if (p->adopted) {
        printf("| Status        : DIADOPSI\n");
        printf("| Adopter       : %s (%s)\n", p->adopterName, p->adopterPhone);
        printf("| Tgl Adopsi    : %s\n", p->adoptDate);
        printf("| Biaya Dibayar : Rp%.0f\n", p->feePaid);
    } else {
        printf("| Status        : TERSEDIA\n");
        printf("| Biaya Adopsi  : Rp%.0f\n", calculateFee(p));
    }
    printf("+----------------------------------------------\n");
}

void addPet(Database *db)
{
    Pet *p;

    ensureCapacity(db);
    p = &db->data[db->count];
    memset(p, 0, sizeof(Pet));

    printf("\n--- TAMBAH HEWAN BARU ---\n");
    p->id = db->nextId;
    readLine("Nama hewan          : ", p->name, STR_LEN);
    p->species = selectSpecies();
    readLine("Ras / breed         : ", p->breed, STR_LEN);
    p->ageMonths  = readInt("Umur (bulan) [0-300]: ", 0, 300);
    p->vaccinated = readInt("Sudah vaksin? (1=Ya, 0=Belum): ", 0, 1);
    inputDetail(p);
    p->adopted = 0;
    strcpy(p->adopterName, "");
    strcpy(p->adopterPhone, "");
    strcpy(p->adoptDate, "");
    p->feePaid = 0;

    db->count++;
    db->nextId++;
    saveData(db);

    printf("\n[OK] Hewan berhasil ditambahkan dengan ID %d.\n", p->id);
    printf("     Biaya adopsi: Rp%.0f\n", calculateFee(p));
}

void viewPets(const Database *db)
{
    int filter;
    int shown = 0;
    int i;
    const Pet *p;

    printf("\n--- DAFTAR HEWAN ---\n");
    if (db->count == 0) {
        printf("Belum ada data hewan.\n");
        return;
    }
    printf("Tampilkan: 1. Semua  2. Tersedia  3. Sudah Diadopsi\n");
    filter = readInt("Pilih [1-3]: ", 1, 3);

    printTableHeader();
    p = db->data;
    for (i = 0; i < db->count; i++, p++) {
        if (filter == 1 || (filter == 2 && !p->adopted) || (filter == 3 && p->adopted)) {
            printTableRow(p);
            shown++;
        }
    }
    if (shown == 0) printf("(tidak ada data)\n");
    printf("\nTotal ditampilkan: %d hewan\n", shown);
}

void updatePet(Database *db)
{
    int id, idx, opt;
    Pet *p;

    printf("\n--- UBAH DATA HEWAN ---\n");
    if (db->count == 0) { printf("Belum ada data hewan.\n"); return; }

    id  = readInt("Masukkan ID hewan: ", 1, 999999);
    idx = findIndexById(db, id);
    if (idx < 0) { printf("[!] Hewan dengan ID %d tidak ditemukan.\n", id); return; }

    p = &db->data[idx];
    printPetDetail(p);

    printf("\nData yang ingin diubah:\n");
    printf(" 1. Nama\n 2. Ras\n 3. Umur\n 4. Status vaksin\n 5. Detail khusus (%s)\n 0. Batal\n",
           speciesName(p->species));
    opt = readInt("Pilih [0-5]: ", 0, 5);

    switch (opt) {
        case 1: readLine("Nama baru : ", p->name, STR_LEN); break;
        case 2: readLine("Ras baru  : ", p->breed, STR_LEN); break;
        case 3: p->ageMonths  = readInt("Umur baru (bulan): ", 0, 300); break;
        case 4: p->vaccinated = readInt("Sudah vaksin? (1=Ya, 0=Belum): ", 0, 1); break;
        case 5: inputDetail(p); break;
        case 0: printf("Perubahan dibatalkan.\n"); return;
    }
    saveData(db);
    printf("[OK] Data hewan ID %d berhasil diperbarui.\n", id);
}

void deletePet(Database *db)
{
    int id, idx, confirm;
    Pet *p;

    printf("\n--- HAPUS HEWAN ---\n");
    if (db->count == 0) { printf("Belum ada data hewan.\n"); return; }

    id  = readInt("Masukkan ID hewan: ", 1, 999999);
    idx = findIndexById(db, id);
    if (idx < 0) { printf("[!] Hewan dengan ID %d tidak ditemukan.\n", id); return; }

    printPetDetail(&db->data[idx]);
    confirm = readInt("Yakin hapus data ini? (1=Ya, 0=Tidak): ", 0, 1);
    if (!confirm) { printf("Penghapusan dibatalkan.\n"); return; }

    /* geser elemen setelahnya ke kiri (pointer) */
    for (p = db->data + idx; p < db->data + db->count - 1; p++)
        *p = *(p + 1);
    db->count--;
    saveData(db);
    printf("[OK] Data hewan ID %d berhasil dihapus.\n", id);
}

/* ================= ADOPSI ================= */

static int isValidPhone(const char *s)
{
    size_t len = strlen(s);
    if (len < 8 || len > 15) return 0;
    for (; *s; s++)
        if (!isdigit((unsigned char)*s)) return 0;
    return 1;
}

void adoptPet(Database *db)
{
    int id, idx, confirm, available = 0;
    int i;
    double fee;
    Pet *p;
    char phone[PHONE_LEN];

    printf("\n--- ADOPSI HEWAN ---\n");

    printTableHeader();
    for (i = 0; i < db->count; i++) {
        if (!db->data[i].adopted) {
            printTableRow(&db->data[i]);
            available++;
        }
    }
    if (available == 0) {
        printf("(tidak ada hewan yang tersedia untuk diadopsi)\n");
        return;
    }

    id  = readInt("\nMasukkan ID hewan yang ingin diadopsi: ", 1, 999999);
    idx = findIndexById(db, id);
    if (idx < 0)                 { printf("[!] ID %d tidak ditemukan.\n", id); return; }
    p = &db->data[idx];
    if (p->adopted)              { printf("[!] %s sudah diadopsi.\n", p->name); return; }

    fee = calculateFee(p);
    printPetDetail(p);

    /* rincian biaya */
    printf("\nRincian biaya: Rp%.0f", fee);
    if (p->ageMonths < 12)       printf("  (termasuk +20%% hewan bayi)");
    else if (p->ageMonths >= 96) printf("  (diskon 50%% hewan senior)");
    if (!p->vaccinated)          printf("  (termasuk biaya vaksin Rp%.0f)", VACCINE_FEE);
    printf("\n");

    readLine("Nama adopter         : ", p->adopterName, STR_LEN);
    do {
        readLine("No. telepon (8-15 digit): ", phone, PHONE_LEN);
        if (!isValidPhone(phone))
            printf("  [!] Nomor telepon harus 8-15 digit angka.\n");
    } while (!isValidPhone(phone));
    strcpy(p->adopterPhone, phone);

    confirm = readInt("Konfirmasi adopsi? (1=Ya, 0=Batal): ", 0, 1);
    if (!confirm) {
        p->adopterName[0] = p->adopterPhone[0] = '\0';
        printf("Adopsi dibatalkan.\n");
        return;
    }

    p->adopted = 1;
    p->feePaid = fee;
    getToday(p->adoptDate, DATE_LEN);
    appendLog("ADOPT", p, fee);
    saveData(db);
    printf("\n[OK] Selamat! %s resmi diadopsi oleh %s pada %s.\n",
           p->name, p->adopterName, p->adoptDate);
}

void returnPet(Database *db)
{
    int id, idx, confirm;
    Pet *p;

    printf("\n--- PENGEMBALIAN ADOPSI ---\n");
    id  = readInt("Masukkan ID hewan: ", 1, 999999);
    idx = findIndexById(db, id);
    if (idx < 0) { printf("[!] ID %d tidak ditemukan.\n", id); return; }
    p = &db->data[idx];
    if (!p->adopted) { printf("[!] %s belum berstatus diadopsi.\n", p->name); return; }

    printPetDetail(p);
    confirm = readInt("Kembalikan hewan ini ke shelter? (1=Ya, 0=Tidak): ", 0, 1);
    if (!confirm) { printf("Dibatalkan.\n"); return; }

    appendLog("RETURN", p, p->feePaid);
    p->adopted = 0;
    p->feePaid = 0;
    p->adopterName[0] = p->adopterPhone[0] = p->adoptDate[0] = '\0';
    saveData(db);
    printf("[OK] %s kembali berstatus tersedia.\n", p->name);
}

/* ================= SEARCHING ================= */

/* Binary Search REKURSIF - array harus terurut naik berdasarkan ID */
int binarySearchId(const Pet *arr, int low, int high, int target)
{
    int mid;
    if (low > high) return -1;                   /* base case: tidak ketemu */
    mid = low + (high - low) / 2;
    if (arr[mid].id == target) return mid;       /* base case: ketemu */
    if (target < arr[mid].id)
        return binarySearchId(arr, low, mid - 1, target);
    return binarySearchId(arr, mid + 1, high, target);
}

void searchMenu(Database *db)
{
    int opt, found = 0;
    int i, id, idx, sp;
    const char *target;
    const Pet *p;
    char key[STR_LEN];

    printf("\n--- CARI HEWAN ---\n");
    if (db->count == 0) { printf("Belum ada data hewan.\n"); return; }

    printf(" 1. Berdasarkan ID    (Binary Search)\n");
    printf(" 2. Berdasarkan Nama  (Linear Search)\n");
    printf(" 3. Berdasarkan Jenis (Linear Search)\n");
    printf(" 4. Berdasarkan Ras   (Linear Search)\n");
    opt = readInt("Pilih [1-4]: ", 1, 4);

    if (opt == 1) {
        id = readInt("Masukkan ID: ", 1, 999999);
        /* syarat binary search: data terurut berdasarkan ID */
        quickSort(db->data, 0, db->count - 1, 4, 1);
        idx = binarySearchId(db->data, 0, db->count - 1, id);
        if (idx < 0) printf("[!] Hewan dengan ID %d tidak ditemukan.\n", id);
        else         printPetDetail(&db->data[idx]);
    }
    else if (opt == 2 || opt == 4) {
        readLine(opt == 2 ? "Masukkan nama (sebagian juga boleh): "
                          : "Masukkan ras (sebagian juga boleh): ", key, STR_LEN);
        printTableHeader();
        p = db->data;
        for (i = 0; i < db->count; i++, p++) {
            target = (opt == 2) ? p->name : p->breed;
            if (containsIgnoreCase(target, key)) { printTableRow(p); found++; }
        }
        if (!found) printf("(tidak ada hasil untuk \"%s\")\n", key);
        else        printf("\nDitemukan: %d hewan\n", found);
    }
    else {
        sp = selectSpecies();
        printTableHeader();
        p = db->data;
        for (i = 0; i < db->count; i++, p++)
            if (p->species == sp) { printTableRow(p); found++; }
        if (!found) printf("(tidak ada %s)\n", speciesName(sp));
        else        printf("\nDitemukan: %d hewan\n", found);
    }
}

/* ================= SORTING ================= */

/* key: 1=Nama, 2=Umur, 3=Biaya, 4=ID ; asc: 1=naik, 0=turun
 * return > 0 jika a harus berada SETELAH b                      */
int comparePets(const Pet *a, const Pet *b, int key, int asc)
{
    double diff = 0;
    switch (key) {
        case 1: diff = (double)strcmp(a->name, b->name); break;
        case 2: diff = (double)(a->ageMonths - b->ageMonths); break;
        case 3: diff = calculateFee(a) - calculateFee(b); break;
        default: diff = (double)(a->id - b->id); break;
    }
    if (!asc) diff = -diff;
    return (diff > 0) ? 1 : (diff < 0 ? -1 : 0);
}

void swapPets(Pet *a, Pet *b)
{
    Pet tmp = *a;
    *a = *b;
    *b = tmp;
}

void bubbleSort(Pet *arr, int n, int key, int asc)
{
    int i, j;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (comparePets(&arr[j], &arr[j + 1], key, asc) > 0)
                swapPets(&arr[j], &arr[j + 1]);
}

void selectionSort(Pet *arr, int n, int key, int asc)
{
    int i, j, best;
    for (i = 0; i < n - 1; i++) {
        best = i;
        for (j = i + 1; j < n; j++)
            if (comparePets(&arr[j], &arr[best], key, asc) < 0)
                best = j;
        if (best != i) swapPets(&arr[i], &arr[best]);
    }
}

int partition(Pet *arr, int low, int high, int key, int asc)
{
    Pet pivot = arr[high];
    int i = low - 1;
    int j;
    for (j = low; j < high; j++) {
        if (comparePets(&arr[j], &pivot, key, asc) <= 0) {
            i++;
            swapPets(&arr[i], &arr[j]);
        }
    }
    swapPets(&arr[i + 1], &arr[high]);
    return i + 1;
}

/* Quick Sort REKURSIF */
void quickSort(Pet *arr, int low, int high, int key, int asc)
{
    int pi;
    if (low < high) {
        pi = partition(arr, low, high, key, asc);
        quickSort(arr, low, pi - 1, key, asc);
        quickSort(arr, pi + 1, high, key, asc);
    }
}

void sortMenu(Database *db)
{
    int key, order, algo, asc, i;
    clock_t t0, t1;
    const char *keyName[] = {"", "Nama", "Umur", "Biaya", "ID"};

    printf("\n--- URUTKAN HEWAN ---\n");
    if (db->count == 0) { printf("Belum ada data hewan.\n"); return; }

    printf("Urutkan berdasarkan:\n 1. Nama\n 2. Umur\n 3. Biaya adopsi\n 4. ID\n");
    key   = readInt("Pilih [1-4]: ", 1, 4);
    printf("Urutan: 1. Naik (A-Z / kecil-besar)  2. Turun\n");
    order = readInt("Pilih [1-2]: ", 1, 2);
    printf("Algoritma: 1. Bubble Sort  2. Selection Sort  3. Quick Sort (rekursif)\n");
    algo  = readInt("Pilih [1-3]: ", 1, 3);

    asc = (order == 1);
    t0 = clock();
    switch (algo) {
        case 1: bubbleSort(db->data, db->count, key, asc);        break;
        case 2: selectionSort(db->data, db->count, key, asc);     break;
        case 3: quickSort(db->data, 0, db->count - 1, key, asc);  break;
    }
    t1 = clock();

    saveData(db);
    printf("\nData diurutkan berdasarkan %s (%s) - waktu: %.4f ms\n",
           keyName[key], asc ? "naik" : "turun",
           1000.0 * (double)(t1 - t0) / CLOCKS_PER_SEC);

    printTableHeader();
    for (i = 0; i < db->count; i++)
        printTableRow(&db->data[i]);
}

/* ================= STATISTIK ================= */

/* Penjumlahan biaya terbayar secara REKURSIF dengan pointer */
double sumFeePaid(const Pet *p, int n)
{
    if (n == 0) return 0.0;
    return (p->adopted ? p->feePaid : 0.0) + sumFeePaid(p + 1, n - 1);
}

void showStatistics(const Database *db)
{
    int speciesCount[5] = {0};       /* index 1..4 = jenis hewan */
    int adoptedCount = 0, vaccinatedCount = 0;
    long totalAge = 0;
    int total, available, s, k;
    double avgAge, rate;
    const Pet *p;

    printf("\n--- STATISTIK SHELTER ---\n");
    if (db->count == 0) { printf("Belum ada data hewan.\n"); return; }

    for (p = db->data; p < db->data + db->count; p++) {
        speciesCount[p->species]++;
        totalAge += p->ageMonths;
        if (p->adopted)    adoptedCount++;
        if (p->vaccinated) vaccinatedCount++;
    }

    total     = db->count;
    available = total - adoptedCount;
    avgAge    = (double)totalAge / total;
    rate      = 100.0 * adoptedCount / total;

    printf("Total hewan          : %d\n", total);
    printf("Tersedia             : %d\n", available);
    printf("Sudah diadopsi       : %d\n", adoptedCount);
    printf("Tingkat adopsi       : %.1f%%\n", rate);
    printf("Sudah vaksin         : %d dari %d\n", vaccinatedCount, total);
    printf("Rata-rata umur       : %.1f bulan (%.1f tahun)\n", avgAge, avgAge / 12.0);
    printf("Total pendapatan     : Rp%.0f\n", sumFeePaid(db->data, db->count));

    printf("\nJumlah per jenis:\n");
    for (s = DOG; s <= RABBIT; s++) {
        printf("  %-8s : %d  ", speciesName(s), speciesCount[s]);
        for (k = 0; k < speciesCount[s]; k++) printf("#");
        printf("\n");
    }
}
