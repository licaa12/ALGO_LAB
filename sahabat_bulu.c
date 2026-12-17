#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define DATA_FILE   "pets.txt"
#define LOG_FILE    "adoption_log.txt"
#define STR_LEN     50
#define PHONE_LEN   20
#define DATE_LEN    16
#define INIT_CAP    4
#define MAX_FIELDS  12
#define VACCINE_FEE 150000.0


#define CLR_DEFAULT  7
#define CLR_MUTED    8
#define CLR_TEAL     3
#define CLR_GREEN    10
#define CLR_CYAN     11
#define CLR_RED      12
#define CLR_YELLOW   14
#define CLR_WHITE    15


enum Species { DOG = 1, CAT, BIRD, RABBIT, SNAKE, FISH };

typedef union {
    int   trainingLevel;
    char  furType[16];
    float wingspanCm;
    int   litterTrained;
    float lengthCm;
    int   waterType;
} PetDetail;

typedef struct {
    int       id;
    char      name[STR_LEN];
    int       species;
    char      breed[STR_LEN];
    int       ageMonths;
    int       vaccinated;
    PetDetail detail;
    int       adopted;
    char      adopterName[STR_LEN];
    char      adopterPhone[PHONE_LEN];
    char      adoptDate[DATE_LEN];
    double    feePaid;
} Pet;

typedef struct {
    Pet *data;
    int  count;
    int  capacity;
    int  nextId;
} Database;

#ifdef _WIN32
static HANDLE gConsole = NULL;
static WORD   gBaseAttr = 7;
#endif


void   initConsole(void);
void   setColor(int color);
void   resetColor(void);
void   clearScreen(void);
void   printBanner(const Database *db);
void   printPageHeader(const char *title, const char *subtitle);
void   printLine(char ch, int len, int color);
void   printNotice(int isSuccess, const char *msg);

void   readLine(const char *prompt, char *buf, int size);
int    readInt(const char *prompt, int min, int max);
double readDouble(const char *prompt, double min, double max);
void   pressEnter(void);
void   getToday(char *out, int size);
int    containsIgnoreCase(const char *text, const char *key);

const char *speciesName(int s);
double getBaseFee(int s);
double calculateFee(const Pet *p);
void   formatRupiah(double amount, char *out, size_t size);
void   formatAge(int months, char *out, size_t size);
void   detailToString(const Pet *p, char *out, size_t size);
void   detailFriendly(const Pet *p, char *out, size_t size);
void   inputDetail(Pet *p);
int    selectSpecies(void);

void   initDatabase(Database *db);
void   ensureCapacity(Database *db);
void   freeDatabase(Database *db);
int    findIndexById(const Database *db, int id);

void   loadData(Database *db);
void   saveData(const Database *db);
void   appendLog(const char *type, const Pet *p, double fee);
void   showHistory(void);

void   addPet(Database *db);
void   viewPets(const Database *db);
void   updatePet(Database *db);
void   deletePet(Database *db);
void   printTableHeader(void);
void   printTableRow(const Pet *p);
void   printPetDetail(const Pet *p);

void   adoptPet(Database *db);
void   returnPet(Database *db);

int    binarySearchId(const Pet *arr, int low, int high, int target);
void   searchMenu(Database *db);

int    comparePets(const Pet *a, const Pet *b, int key, int asc);
void   swapPets(Pet *a, Pet *b);
void   quickSort(Pet *arr, int low, int high, int key, int asc);
void   sortMenu(Database *db);

double sumFeePaid(const Pet *p, int n);
void   showStatistics(const Database *db);


int main(void)
{
    Database db;
    int choice;

    initConsole();
    initDatabase(&db);
    loadData(&db);

    do {
        clearScreen();
        printBanner(&db);

        setColor(CLR_RED);
        printf("  +-- JELAJAHI & ADOPSI ------------------------------------------------+\n");
        resetColor();
        printf("  |  ");
        setColor(CLR_YELLOW); printf("[1]"); resetColor(); printf(" Lihat Daftar Sahabat        ");
        setColor(CLR_YELLOW); printf("[4]"); resetColor(); printf(" Ajukan Adopsi                  |\n");
        printf("  |  ");
        setColor(CLR_YELLOW); printf("[2]"); resetColor(); printf(" Cari Sahabat Baru           ");
        setColor(CLR_YELLOW); printf("[5]"); resetColor(); printf(" Kembalikan ke Shelter          |\n");
        printf("  |  ");
        setColor(CLR_YELLOW); printf("[3]"); resetColor(); printf(" Urutkan Daftar Sahabat                                         |\n");
        setColor(CLR_RED);
        printf("  +---------------------------------------------------------------------+\n");
        printf("  +-- KELOLA DATA & CATATAN --------------------------------------------+\n");
        resetColor();
        printf("  |  ");
        setColor(CLR_CYAN); printf("[6]"); resetColor(); printf(" Tambah Sahabat Baru         ");
        setColor(CLR_CYAN); printf("[9]"); resetColor(); printf(" Ringkasan Shelter              |\n");
        printf("  |  ");
        setColor(CLR_CYAN); printf("[7]"); resetColor(); printf(" Edit Profil Sahabat        ");
        setColor(CLR_CYAN); printf("[10]"); resetColor(); printf(" Catatan Adopsi                 |\n");
        printf("  |  ");
        setColor(CLR_CYAN); printf("[8]"); resetColor(); printf(" Hapus Profil Sahabat                                           |\n");
        setColor(CLR_RED);
        printf("  +---------------------------------------------------------------------+\n");
        resetColor();
        printf("  |  ");
        setColor(CLR_MUTED); printf("[0]"); resetColor(); printf(" Simpan & Keluar                                                |\n");
        setColor(CLR_RED);
        printf("  +---------------------------------------------------------------------+\n\n");
        resetColor();

        choice = readInt("  Mau ke menu nomor berapa? [0-10]: ", 0, 10);

        switch (choice) {
            case 1:  viewPets(&db);       break;
            case 2:  searchMenu(&db);     break;
            case 3:  sortMenu(&db);       break;
            case 4:  adoptPet(&db);       break;
            case 5:  returnPet(&db);      break;
            case 6:  addPet(&db);         break;
            case 7:  updatePet(&db);      break;
            case 8:  deletePet(&db);      break;
            case 9:  showStatistics(&db); break;
            case 10: showHistory();       break;
            case 0:
                saveData(&db);
                clearScreen();
                printLine('=', 69, CLR_RED);
                printf("\n");
                setColor(CLR_WHITE);
                printf("      ,-~~-.___.     ");
                setColor(CLR_YELLOW);
                printf("Sampai jumpa lagi di Rumah Sahabat Bulu!\n");
                setColor(CLR_WHITE);
                printf("     / |  '     \\    ");
                resetColor();
                printf("Semua data sahabatmu sudah tersimpan rapi.\n");
                setColor(CLR_WHITE);
                printf("    (  )         0\n");
                printf("     \\_/-, ,----'\n");
                printf("        ");
                setColor(CLR_RED);
                printf("====\n\n");
                resetColor();
                printLine('=', 69, CLR_RED);
                break;
        }
        if (choice != 0) pressEnter();
    } while (choice != 0);

    freeDatabase(&db);
    return 0;
}



void initConsole(void)
{
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    gConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (gConsole != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(gConsole, &csbi)) {
        gBaseAttr = csbi.wAttributes;
    }
    SetConsoleTitleA("Rumah Sahabat Bulu - Pusat Adopsi Hewan");
#endif
}

void setColor(int color)
{
#ifdef _WIN32
    if (gConsole != NULL && gConsole != INVALID_HANDLE_VALUE) {
        SetConsoleTextAttribute(gConsole, (WORD)((gBaseAttr & 0xF0) | (color & 0x0F)));
    }
#else
    (void)color;
#endif
}

void resetColor(void)
{
#ifdef _WIN32
    if (gConsole != NULL && gConsole != INVALID_HANDLE_VALUE) {
        SetConsoleTextAttribute(gConsole, gBaseAttr);
    }
#endif
}

void clearScreen(void)
{
#ifdef _WIN32
    system("cls");
#else
    printf("\n");
#endif
}

void printLine(char ch, int len, int color)
{
    int i;
    setColor(color);
    printf("  ");
    for (i = 0; i < len; i++) putchar(ch);
    putchar('\n');
    resetColor();
}

void printBanner(const Database *db)
{
    int i;
    int available = 0;
    int adopted = 0;

    for (i = 0; i < db->count; i++) {
        if (db->data[i].adopted) adopted++;
        else available++;
    }

    printf("\n");
    setColor(CLR_RED);
    printf("  +=====================================================================+\n");
    printf("  |");
    setColor(CLR_WHITE);
    printf("    ,-~~-.___.     ");
    setColor(CLR_YELLOW);
    printf("RUMAH SAHABAT BULU                                ");
    setColor(CLR_RED);
    printf("|\n");

    printf("  |");
    setColor(CLR_WHITE);
    printf("   / |  '     \\    ");
    setColor(CLR_CYAN);
    printf("Pusat Adopsi Hewan Peliharaan                     ");
    setColor(CLR_RED);
    printf("|\n");

    printf("  |");
    setColor(CLR_WHITE);
    printf("  (  )         0   ");
    setColor(CLR_MUTED);
    printf("-----------------------------------------         ");
    setColor(CLR_RED);
    printf("|\n");

    printf("  |");
    setColor(CLR_WHITE);
    printf("   \\_/-, ,----'    ");
    printf("Temukan sahabat baru untuk menemani harimu.       ");
    setColor(CLR_RED);
    printf("|\n");

    printf("  |");
    printf("      ");
    setColor(CLR_RED);
    printf("====");
    setColor(CLR_WHITE);
    printf("                                                           ");
    setColor(CLR_RED);
    printf("|\n");

    printf("  +=====================================================================+\n");
    printf("  |  ");
    setColor(CLR_GREEN);
    printf("Siap Diadopsi: %-3d sahabat", available);
    setColor(CLR_MUTED);
    printf("  |  ");
    setColor(CLR_CYAN);
    printf("Sudah Punya Rumah: %-3d sahabat", adopted);
    setColor(CLR_RED);
    printf("      |\n");
    printf("  +=====================================================================+\n\n");
    resetColor();
}

void printPageHeader(const char *title, const char *subtitle)
{
    clearScreen();
    printf("\n");
    setColor(CLR_RED);
    printf("  +=====================================================================+\n");
    printf("  |  ");
    setColor(CLR_YELLOW);
    printf("%-67s", title);
    setColor(CLR_RED);
    printf("|\n");
    if (subtitle != NULL && subtitle[0] != '\0') {
        printf("  |  ");
        setColor(CLR_WHITE);
        printf("%-67s", subtitle);
        setColor(CLR_RED);
        printf("|\n");
    }
    printf("  +=====================================================================+\n\n");
    resetColor();
}

void printNotice(int isSuccess, const char *msg)
{
    printf("\n  ");
    if (isSuccess) {
        setColor(CLR_GREEN);
        printf("[Yay!] ");
    } else {
        setColor(CLR_RED);
        printf("[Oops!] ");
    }
    setColor(CLR_WHITE);
    printf("%s\n", msg);
    resetColor();
}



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

        start = buf;
        while (*start == ' ') start++;
        if (start != buf) memmove(buf, start, strlen(start) + 1);

        if (buf[0] == '\0') {
            setColor(CLR_RED);
            printf("  Bagian ini tidak boleh kosong, coba isi lagi ya.\n");
            resetColor();
            continue;
        }
        for (p = buf; *p; p++)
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
            setColor(CLR_RED);
            printf("  Mohon masukkan angka yang valid.\n");
            resetColor();
        } else if (v < min || v > max) {
            setColor(CLR_RED);
            printf("  Pilihan harus di antara %d sampai %d.\n", min, max);
            resetColor();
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
        if (end == buf || (*end != '\n' && *end != '\0')) {
            setColor(CLR_RED);
            printf("  Mohon masukkan angka yang valid.\n");
            resetColor();
        } else if (v < min || v > max) {
            setColor(CLR_RED);
            printf("  Nilainya harus di antara %.1f sampai %.1f.\n", min, max);
            resetColor();
        } else {
            return v;
        }
    }
}

void pressEnter(void)
{
    char buf[8];
    setColor(CLR_MUTED);
    printf("\n  Tekan ENTER untuk kembali ke menu utama...");
    resetColor();
    fgets(buf, sizeof(buf), stdin);
}

void getToday(char *out, int size)
{
    time_t t = time(NULL);
    struct tm *tmv = localtime(&t);
    strftime(out, size, "%Y-%m-%d", tmv);
}

int containsIgnoreCase(const char *text, const char *key)
{
    size_t klen = strlen(key);
    if (klen == 0) return 1;
    for (; *text; text++) {
        size_t i = 0;
        while (i < klen && text[i] &&
               tolower((unsigned char)text[i]) == tolower((unsigned char)key[i]))
            i++;
        if (i == klen) return 1;
    }
    return 0;
}



const char *speciesName(int s)
{
    switch (s) {
        case DOG:    return "Anjing";
        case CAT:    return "Kucing";
        case BIRD:   return "Burung";
        case RABBIT: return "Kelinci";
        case SNAKE:  return "Ular";
        case FISH:   return "Ikan";
        default:     return "Lainnya";
    }
}

double getBaseFee(int s)
{
    switch (s) {
        case DOG:    return 500000.0;
        case CAT:    return 400000.0;
        case BIRD:   return 300000.0;
        case RABBIT: return 250000.0;
        case SNAKE:  return 350000.0;
        case FISH:   return 150000.0;
        default:     return 250000.0;
    }
}

double calculateFee(const Pet *p)
{
    double fee = getBaseFee(p->species);

    if (p->ageMonths < 12)
        fee = fee * 120.0 / 100.0;
    else if (p->ageMonths >= 96)
        fee = fee * 50.0 / 100.0;

    if (!p->vaccinated)
        fee += VACCINE_FEE;

    return fee;
}


void formatRupiah(double amount, char *out, size_t size)
{
    char raw[32];
    char buf[32];
    int len, i, j = 0, count = 0;

    snprintf(raw, sizeof(raw), "%.0f", amount < 0 ? -amount : amount);
    len = (int)strlen(raw);

    for (i = len - 1; i >= 0; i--) {
        if (count > 0 && count % 3 == 0 && j < (int)sizeof(buf) - 1) {
            buf[j++] = '.';
        }
        if (j < (int)sizeof(buf) - 1) {
            buf[j++] = raw[i];
        }
        count++;
    }
    buf[j] = '\0';

    if (size < 4) {
        if (size > 0) out[0] = '\0';
        return;
    }

    snprintf(out, size, "Rp");
    len = (int)strlen(buf);
    for (i = len - 1; i >= 0 && strlen(out) + 1 < size; i--) {
        size_t pos = strlen(out);
        out[pos] = buf[i];
        out[pos + 1] = '\0';
    }
}

void formatAge(int months, char *out, size_t size)
{
    int years = months / 12;
    int rest  = months % 12;
    if (years > 0 && rest > 0)
        snprintf(out, size, "%dth %dbln", years, rest);
    else if (years > 0)
        snprintf(out, size, "%d tahun", years);
    else
        snprintf(out, size, "%d bulan", rest);
}

void detailToString(const Pet *p, char *out, size_t size)
{
    switch (p->species) {
        case DOG:   snprintf(out, size, "%d", p->detail.trainingLevel); break;
        case CAT:   snprintf(out, size, "%s", p->detail.furType);       break;
        case BIRD:  snprintf(out, size, "%.1f", p->detail.wingspanCm);  break;
        case SNAKE: snprintf(out, size, "%.1f", p->detail.lengthCm);    break;
        case FISH:  snprintf(out, size, "%d", p->detail.waterType);     break;
        default:    snprintf(out, size, "%d", p->detail.litterTrained); break;
    }
}

void detailFriendly(const Pet *p, char *out, size_t size)
{
    switch (p->species) {
        case DOG:
            if (p->detail.trainingLevel >= 4)
                snprintf(out, size, "Sangat patuh (%d/5)", p->detail.trainingLevel);
            else if (p->detail.trainingLevel >= 2)
                snprintf(out, size, "Terlatih dasar (%d/5)", p->detail.trainingLevel);
            else
                snprintf(out, size, "Perlu bimbingan (%d/5)", p->detail.trainingLevel);
            break;
        case CAT:
            if (containsIgnoreCase(p->detail.furType, "long") ||
                containsIgnoreCase(p->detail.furType, "panjang"))
                snprintf(out, size, "Bulu Panjang");
            else
                snprintf(out, size, "Bulu Pendek");
            break;
        case BIRD:
            snprintf(out, size, "Lebar sayap %.1f cm", p->detail.wingspanCm);
            break;
        case SNAKE:
            snprintf(out, size, "Panjang tubuh %.1f cm", p->detail.lengthCm);
            break;
        case FISH:
            snprintf(out, size, "%s",
                     (p->detail.waterType == 2) ? "Ikan Air Laut" : "Ikan Air Tawar");
            break;
        default:
            snprintf(out, size, "%s",
                     p->detail.litterTrained ? "Sudah terbiasa kotak pasir" : "Belum terbiasa kotak pasir");
            break;
    }
}

void inputDetail(Pet *p)
{
    int opt;
    switch (p->species) {
        case DOG:
            p->detail.trainingLevel = readInt("  Tingkat kepatuhan anjing (0 = pemula, 5 = sangat patuh) [0-5]: ", 0, 5);
            break;
        case CAT:
            opt = readInt("  Jenis bulu kucing (1 = Pendek, 2 = Panjang): ", 1, 2);
            strcpy(p->detail.furType, (opt == 1) ? "Pendek" : "Panjang");
            break;
        case BIRD:
            p->detail.wingspanCm = (float)readDouble("  Lebar sayap burung (cm) [1-300]: ", 1, 300);
            break;
        case SNAKE:
            p->detail.lengthCm = (float)readDouble("  Panjang tubuh ular (cm) [10-600]: ", 10, 600);
            break;
        case FISH:
            p->detail.waterType = readInt("  Jenis air ikan (1 = Air Tawar, 2 = Air Laut): ", 1, 2);
            break;
        default:
            p->detail.litterTrained = readInt("  Sudah terbiasa pakai kotak pasir? (1 = Ya, 0 = Belum): ", 0, 1);
            break;
    }
}

int selectSpecies(void)
{
    printf("  Pilih jenis hewan:\n");
    printf("    1. Anjing    2. Kucing    3. Burung\n");
    printf("    4. Kelinci   5. Ular      6. Ikan\n");
    return readInt("  Pilihan [1-6]: ", 1, 6);
}



void initDatabase(Database *db)
{
    db->capacity = INIT_CAP;
    db->count    = 0;
    db->nextId   = 1;
    db->data     = (Pet *)malloc(db->capacity * sizeof(Pet));
    if (db->data == NULL) {
        printf("Gagal menyiapkan ruang penyimpanan sementara.\n");
        exit(1);
    }
}

void ensureCapacity(Database *db)
{
    if (db->count >= db->capacity) {
        int newCap = db->capacity * 2;
        Pet *tmp = (Pet *)realloc(db->data, newCap * sizeof(Pet));
        if (tmp == NULL) {
            saveData(db);
            printf("Penyimpanan penuh. Data sudah diamankan.\n");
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

int findIndexById(const Database *db, int id)
{
    const Pet *p = db->data;
    int i;
    for (i = 0; i < db->count; i++, p++)
        if (p->id == id) return i;
    return -1;
}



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

void loadData(Database *db)
{
    FILE *fp = fopen(DATA_FILE, "r");
    char line[512];
    char *f[MAX_FIELDS];
    Pet *p;

    if (fp == NULL) return;

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;
        if (splitFields(line, f, MAX_FIELDS) < MAX_FIELDS) continue;

        ensureCapacity(db);
        p = &db->data[db->count];
        memset(p, 0, sizeof(Pet));

        p->id = atoi(f[0]);
        strncpy(p->name, f[1], STR_LEN - 1);
        p->species = atoi(f[2]);
        if (p->species < DOG || p->species > FISH) continue;
        strncpy(p->breed, f[3], STR_LEN - 1);
        p->ageMonths  = atoi(f[4]);
        p->vaccinated = atoi(f[5]);

        switch (p->species) {
            case DOG:   p->detail.trainingLevel = atoi(f[6]); break;
            case CAT:   strncpy(p->detail.furType, f[6], sizeof(p->detail.furType) - 1); break;
            case BIRD:  p->detail.wingspanCm = (float)atof(f[6]); break;
            case SNAKE: p->detail.lengthCm = (float)atof(f[6]); break;
            case FISH:  p->detail.waterType = atoi(f[6]); break;
            default:    p->detail.litterTrained = atoi(f[6]); break;
        }

        p->adopted = atoi(f[7]);
        strncpy(p->adopterName,  f[8],  STR_LEN - 1);
        strncpy(p->adopterPhone, f[9],  PHONE_LEN - 1);
        strncpy(p->adoptDate,    f[10], DATE_LEN - 1);
        p->feePaid = atof(f[11]);

        if (p->id >= db->nextId) db->nextId = p->id + 1;
        db->count++;
    }
    fclose(fp);
}

void saveData(const Database *db)
{
    FILE *fp = fopen(DATA_FILE, "w");
    char detail[32];
    int i;
    const Pet *p;
    if (fp == NULL) {
        printNotice(0, "Maaf, perubahan belum berhasil disimpan.");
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
    char feeStr[32];
    int no = 0;

    printPageHeader("CATATAN ADOPSI", "Jejak sahabat yang menemukan rumah baru atau kembali ke shelter");

    if (fp == NULL) {
        printf("  Belum ada catatan adopsi yang tersimpan.\n");
        return;
    }

    setColor(CLR_CYAN);
    printf("  %-3s %-11s %-13s %-14s %-16s %-13s %s\n",
           "No", "Tanggal", "Keterangan", "Nama Hewan", "Nama Adopter", "Telepon", "Biaya");
    resetColor();
    printLine('-', 78, CLR_MUTED);

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (splitFields(line, f, 7) < 7) continue;

        formatRupiah(atof(f[6]), feeStr, sizeof(feeStr));
        printf("  %-3d %-11s ", ++no, f[0]);

        if (strcmp(f[1], "ADOPT") == 0) {
            setColor(CLR_GREEN);
            printf("%-13s ", "Diadopsi");
        } else {
            setColor(CLR_YELLOW);
            printf("%-13s ", "Dikembalikan");
        }
        resetColor();

        printf("%-14.14s %-16.16s %-13.13s %s\n", f[3], f[4], f[5], feeStr);
    }
    if (no == 0) printf("  Belum ada catatan adopsi.\n");
    fclose(fp);
}



void printTableHeader(void)
{
    printf("\n");
    setColor(CLR_CYAN);
    printf("  %-3s %-13s %-7s %-13s %-9s %-6s %-11s %-10s\n",
           "No", "Nama", "Jenis", "Ras", "Umur", "Vaksin", "Biaya", "Status");
    resetColor();
    printLine('-', 76, CLR_MUTED);
}

void printTableRow(const Pet *p)
{
    char age[24];
    char feeStr[24];
    formatAge(p->ageMonths, age, sizeof(age));
    formatRupiah(p->adopted ? p->feePaid : calculateFee(p), feeStr, sizeof(feeStr));

    printf("  %-3d %-13.13s %-7s %-13.13s %-9.9s ",
           p->id, p->name, speciesName(p->species), p->breed, age);

    if (p->vaccinated) {
        setColor(CLR_GREEN);
        printf("%-6s ", "Sudah");
    } else {
        setColor(CLR_YELLOW);
        printf("%-6s ", "Belum");
    }
    resetColor();

    printf("%-11s ", feeStr);

    if (p->adopted) {
        setColor(CLR_MUTED);
        printf("%-10s\n", "Diadopsi");
    } else {
        setColor(CLR_GREEN);
        printf("%-10s\n", "Tersedia");
    }
    resetColor();
}

void printPetDetail(const Pet *p)
{
    char age[24];
    char trait[48];
    char feeStr[24];

    formatAge(p->ageMonths, age, sizeof(age));
    detailFriendly(p, trait, sizeof(trait));
    formatRupiah(p->adopted ? p->feePaid : calculateFee(p), feeStr, sizeof(feeStr));

    printf("\n");
    setColor(CLR_RED);
    printf("  +-------------------- KARTU PROFIL SAHABAT ---------------------+\n");
    resetColor();

    printf("  | Nomor Hewan    : #%d\n", p->id);
    printf("  | Nama           : ");
    setColor(CLR_WHITE); printf("%s\n", p->name); resetColor();
    printf("  | Jenis & Ras    : %s (%s)\n", speciesName(p->species), p->breed);
    printf("  | Umur           : %s (%d bulan)\n", age, p->ageMonths);
    printf("  | Vaksinasi      : ");
    if (p->vaccinated) {
        setColor(CLR_GREEN); printf("Sudah divaksin\n");
    } else {
        setColor(CLR_YELLOW); printf("Belum divaksin (termasuk vaksinasi saat adopsi)\n");
    }
    resetColor();
    printf("  | Karakteristik  : %s\n", trait);

    if (p->adopted) {
        printf("  | Status         : ");
        setColor(CLR_YELLOW); printf("SUDAH PUNYA RUMAH\n"); resetColor();
        printf("  | Adopter        : %s (%s)\n", p->adopterName, p->adopterPhone);
        printf("  | Tanggal Adopsi : %s\n", p->adoptDate);
        printf("  | Biaya Terbayar : %s\n", feeStr);
    } else {
        printf("  | Status         : ");
        setColor(CLR_GREEN); printf("SIAP DIADOPSI\n"); resetColor();
        printf("  | Biaya Adopsi   : ");
        setColor(CLR_WHITE); printf("%s\n", feeStr); resetColor();
    }

    setColor(CLR_RED);
    printf("  +---------------------------------------------------------------+\n");
    resetColor();
}



void addPet(Database *db)
{
    Pet *p;
    char feeStr[24];

    printPageHeader("TAMBAH SAHABAT BARU", "Kenalkan teman baru yang siap tinggal di Rumah Sahabat Bulu");

    ensureCapacity(db);
    p = &db->data[db->count];
    memset(p, 0, sizeof(Pet));

    p->id = db->nextId;
    readLine("  Nama hewan                         : ", p->name, STR_LEN);
    p->species = selectSpecies();
    readLine("  Ras hewan                          : ", p->breed, STR_LEN);
    p->ageMonths  = readInt("  Umur dalam bulan [0-300]           : ", 0, 300);
    p->vaccinated = readInt("  Sudah divaksin? (1 = Ya, 0 = Belum): ", 0, 1);
    inputDetail(p);

    p->adopted = 0;
    strcpy(p->adopterName, "");
    strcpy(p->adopterPhone, "");
    strcpy(p->adoptDate, "");
    p->feePaid = 0;

    db->count++;
    db->nextId++;
    saveData(db);

    formatRupiah(calculateFee(p), feeStr, sizeof(feeStr));
    printNotice(1, "Profil hewan baru berhasil ditambahkan!");
    printf("  Nomor #%d | Estimasi biaya adopsi: %s\n", p->id, feeStr);
}

void viewPets(const Database *db)
{
    int filter;
    int shown = 0;
    int i;
    const Pet *p;

    printPageHeader("DAFTAR SAHABAT BULU", "Pilih tampilan sahabat yang ingin kamu lihat");

    if (db->count == 0) {
        printf("  Belum ada hewan yang terdaftar saat ini.\n");
        return;
    }

    printf("  Tampilkan:\n");
    printf("    1. Semua hewan    2. Siap diadopsi    3. Sudah punya rumah\n\n");
    filter = readInt("  Pilihanmu [1-3]: ", 1, 3);

    printTableHeader();
    p = db->data;
    for (i = 0; i < db->count; i++, p++) {
        if (filter == 1 || (filter == 2 && !p->adopted) || (filter == 3 && p->adopted)) {
            printTableRow(p);
            shown++;
        }
    }
    if (shown == 0) printf("  (Belum ada hewan untuk kategori ini)\n");
    setColor(CLR_MUTED);
    printf("\n  Menampilkan %d hewan.\n", shown);
    resetColor();
}

void updatePet(Database *db)
{
    int id, idx, opt;
    Pet *p;

    printPageHeader("EDIT PROFIL HEWAN", "Perbarui informasi hewan agar selalu akurat");
    if (db->count == 0) { printf("  Belum ada hewan yang terdaftar.\n"); return; }

    id  = readInt("  Masukkan nomor hewan yang ingin diubah: ", 1, 999999);
    idx = findIndexById(db, id);
    if (idx < 0) {
        printNotice(0, "Hewan dengan nomor tersebut tidak ditemukan.");
        return;
    }

    p = &db->data[idx];
    printPetDetail(p);

    printf("\n  Bagian mana yang ingin diubah?\n");
    printf("    1. Nama          4. Status vaksinasi\n");
    printf("    2. Ras           5. Detail khusus (%s)\n", speciesName(p->species));
    printf("    3. Umur          0. Batal\n\n");
    opt = readInt("  Pilihan [0-5]: ", 0, 5);

    switch (opt) {
        case 1: readLine("  Nama baru : ", p->name, STR_LEN); break;
        case 2: readLine("  Ras baru  : ", p->breed, STR_LEN); break;
        case 3: p->ageMonths  = readInt("  Umur baru (bulan) [0-300]: ", 0, 300); break;
        case 4: p->vaccinated = readInt("  Sudah divaksin? (1 = Ya, 0 = Belum): ", 0, 1); break;
        case 5: inputDetail(p); break;
        case 0: printf("\n  Perubahan dibatalkan.\n"); return;
    }
    saveData(db);
    printNotice(1, "Profil hewan berhasil diperbarui!");
}

void deletePet(Database *db)
{
    int id, idx, confirm;
    Pet *p;

    printPageHeader("HAPUS PROFIL HEWAN", "Hapus data hewan yang sudah tidak lagi terdaftar");
    if (db->count == 0) { printf("  Belum ada hewan yang terdaftar.\n"); return; }

    id  = readInt("  Masukkan nomor hewan yang ingin dihapus: ", 1, 999999);
    idx = findIndexById(db, id);
    if (idx < 0) {
        printNotice(0, "Hewan dengan nomor tersebut tidak ditemukan.");
        return;
    }

    printPetDetail(&db->data[idx]);
    confirm = readInt("\n  Yakin ingin menghapus profil ini? (1 = Ya, 0 = Batal): ", 0, 1);
    if (!confirm) {
        printf("\n  Penghapusan dibatalkan.\n");
        return;
    }

    for (p = db->data + idx; p < db->data + db->count - 1; p++)
        *p = *(p + 1);
    db->count--;
    saveData(db);
    printNotice(1, "Profil hewan berhasil dihapus.");
}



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
    double fee, baseFee, vacFee;
    Pet *p;
    char phone[PHONE_LEN];
    char feeStr[24], baseStr[24], vacStr[24];

    printPageHeader("AJUKAN ADOPSI HEWAN", "Pilih sahabat yang siap kamu bawa pulang hari ini");

    for (i = 0; i < db->count; i++) {
        if (!db->data[i].adopted) available++;
    }
    if (available == 0) {
        printf("  Saat ini belum ada hewan yang siap diadopsi.\n");
        return;
    }

    printTableHeader();
    for (i = 0; i < db->count; i++) {
        if (!db->data[i].adopted)
            printTableRow(&db->data[i]);
    }

    id  = readInt("\n  Masukkan nomor hewan yang ingin diadopsi: ", 1, 999999);
    idx = findIndexById(db, id);
    if (idx < 0) {
        printNotice(0, "Nomor hewan tidak ditemukan.");
        return;
    }
    p = &db->data[idx];
    if (p->adopted) {
        printNotice(0, "Hewan ini sudah memiliki rumah baru.");
        return;
    }

    fee = calculateFee(p);
    baseFee = getBaseFee(p->species);
    vacFee = p->vaccinated ? 0.0 : VACCINE_FEE;

    printPetDetail(p);

    formatRupiah(baseFee, baseStr, sizeof(baseStr));
    formatRupiah(vacFee, vacStr, sizeof(vacStr));
    formatRupiah(fee, feeStr, sizeof(feeStr));

    setColor(CLR_RED);
    printf("\n  +-- RINCIAN BIAYA ADOPSI -------------------------------------+\n");
    resetColor();
    printf("  | Biaya perawatan dasar       : %-29s |\n", baseStr);
    if (p->ageMonths < 12)
        printf("  | Perawatan khusus usia bayi  : +20%%                          |\n");
    else if (p->ageMonths >= 96)
        printf("  | Keringanan sayang senior    : Diskon 50%%                    |\n");
    if (!p->vaccinated)
        printf("  | Vaksinasi sebelum pulang    : +%-28s |\n", vacStr);
    printf("  |-------------------------------------------------------------|\n");
    printf("  | Total Biaya Adopsi          : ");
    setColor(CLR_YELLOW); printf("%-29s", feeStr); resetColor();
    printf(" |\n");
    setColor(CLR_RED);
    printf("  +-------------------------------------------------------------+\n\n");
    resetColor();

    readLine("  Nama lengkap adopter         : ", p->adopterName, STR_LEN);
    do {
        readLine("  No. WhatsApp / Telepon       : ", phone, PHONE_LEN);
        if (!isValidPhone(phone)) {
            setColor(CLR_RED);
            printf("  Gunakan 8-15 digit angka tanpa spasi atau tanda baca ya.\n");
            resetColor();
        }
    } while (!isValidPhone(phone));
    strcpy(p->adopterPhone, phone);

    confirm = readInt("\n  Konfirmasi adopsi sekarang? (1 = Ya, 0 = Batal): ", 0, 1);
    if (!confirm) {
        p->adopterName[0] = p->adopterPhone[0] = '\0';
        printf("\n  Pengajuan adopsi dibatalkan.\n");
        return;
    }

    p->adopted = 1;
    p->feePaid = fee;
    getToday(p->adoptDate, DATE_LEN);
    appendLog("ADOPT", p, fee);
    saveData(db);

    printNotice(1, "Selamat! Adopsi berhasil dikonfirmasi.");
    printf("  %s resmi bergabung dengan keluarga %s pada %s.\n",
           p->name, p->adopterName, p->adoptDate);
}

void returnPet(Database *db)
{
    int id, idx, confirm;
    Pet *p;

    printPageHeader("KEMBALIKAN KE SHELTER", "Ubah status sahabat agar siap menerima keluarga baru");
    id  = readInt("  Masukkan nomor hewan: ", 1, 999999);
    idx = findIndexById(db, id);
    if (idx < 0) {
        printNotice(0, "Nomor hewan tidak ditemukan.");
        return;
    }
    p = &db->data[idx];
    if (!p->adopted) {
        printNotice(0, "Hewan ini saat ini masih berstatus siap diadopsi.");
        return;
    }

    printPetDetail(p);
    confirm = readInt("\n  Yakin ingin mengembalikan hewan ini ke shelter? (1 = Ya, 0 = Batal): ", 0, 1);
    if (!confirm) {
        printf("\n  Pengembalian dibatalkan.\n");
        return;
    }

    appendLog("RETURN", p, p->feePaid);
    p->adopted = 0;
    p->feePaid = 0;
    p->adopterName[0] = p->adopterPhone[0] = p->adoptDate[0] = '\0';
    saveData(db);
    printNotice(1, "Hewan kini kembali siap menyambut keluarga baru di shelter.");
}



int binarySearchId(const Pet *arr, int low, int high, int target)
{
    int mid;
    if (low > high) return -1;
    mid = low + (high - low) / 2;
    if (arr[mid].id == target) return mid;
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

    printPageHeader("CARI SAHABAT BARU", "Temukan hewan peliharaan berdasarkan kriteria pilihanmu");
    if (db->count == 0) { printf("  Belum ada hewan yang terdaftar.\n"); return; }

    printf("  Cari berdasarkan:\n");
    printf("    1. Nomor hewan    3. Jenis hewan\n");
    printf("    2. Nama hewan     4. Ras hewan\n\n");
    opt = readInt("  Pilihan [1-4]: ", 1, 4);

    if (opt == 1) {
        id = readInt("  Masukkan nomor hewan: ", 1, 999999);
        quickSort(db->data, 0, db->count - 1, 4, 1);
        idx = binarySearchId(db->data, 0, db->count - 1, id);
        if (idx < 0)
            printNotice(0, "Hewan dengan nomor tersebut tidak ditemukan.");
        else
            printPetDetail(&db->data[idx]);
    }
    else if (opt == 2 || opt == 4) {
        readLine(opt == 2 ? "  Ketik nama hewan (sebagian kata juga bisa): "
                          : "  Ketik ras hewan (sebagian kata juga bisa): ", key, STR_LEN);
        printTableHeader();
        p = db->data;
        for (i = 0; i < db->count; i++, p++) {
            target = (opt == 2) ? p->name : p->breed;
            if (containsIgnoreCase(target, key)) { printTableRow(p); found++; }
        }
        if (!found) printf("  Tidak ada hasil yang cocok untuk \"%s\".\n", key);
        else        printf("\n  Ditemukan %d hewan yang cocok.\n", found);
    }
    else {
        sp = selectSpecies();
        printTableHeader();
        p = db->data;
        for (i = 0; i < db->count; i++, p++)
            if (p->species == sp) { printTableRow(p); found++; }
        if (!found) printf("  Saat ini belum ada %s di shelter.\n", speciesName(sp));
        else        printf("\n  Ditemukan %d %s.\n", found, speciesName(sp));
    }
}



int comparePets(const Pet *a, const Pet *b, int key, int asc)
{
    double diff = 0;
    switch (key) {
        case 1:  diff = (double)strcmp(a->name, b->name); break;
        case 2:  diff = (double)(a->ageMonths - b->ageMonths); break;
        case 3:  diff = calculateFee(a) - calculateFee(b); break;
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

static int partitionPets(Pet *arr, int low, int high, int key, int asc)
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

void quickSort(Pet *arr, int low, int high, int key, int asc)
{
    int pi;
    if (low < high) {
        pi = partitionPets(arr, low, high, key, asc);
        quickSort(arr, low, pi - 1, key, asc);
        quickSort(arr, pi + 1, high, key, asc);
    }
}

void sortMenu(Database *db)
{
    int key, order, asc, i;
    const char *keyName[] = {"", "Nama", "Umur", "Biaya Adopsi", "Nomor Hewan"};

    printPageHeader("URUTKAN DAFTAR HEWAN", "Atur tampilan daftar agar lebih nyaman dilihat");
    if (db->count == 0) { printf("  Belum ada hewan yang terdaftar.\n"); return; }

    printf("  Urutkan berdasarkan:\n");
    printf("    1. Nama    2. Umur    3. Biaya adopsi    4. Nomor hewan\n\n");
    key = readInt("  Pilihan [1-4]: ", 1, 4);

    printf("\n  Arah urutan:\n");
    printf("    1. Dari kecil / A ke Z    2. Dari besar / Z ke A\n\n");
    order = readInt("  Pilihan [1-2]: ", 1, 2);

    asc = (order == 1);
    quickSort(db->data, 0, db->count - 1, key, asc);
    saveData(db);

    printf("\n  Daftar diurutkan berdasarkan %s (%s):\n",
           keyName[key], asc ? "menaik" : "menurun");
    printTableHeader();
    for (i = 0; i < db->count; i++)
        printTableRow(&db->data[i]);
}



double sumFeePaid(const Pet *p, int n)
{
    if (n == 0) return 0.0;
    return (p->adopted ? p->feePaid : 0.0) + sumFeePaid(p + 1, n - 1);
}

void showStatistics(const Database *db)
{
    int speciesCount[7] = {0};
    int barColors[7] = {
        CLR_DEFAULT, CLR_YELLOW, CLR_CYAN, CLR_GREEN, CLR_WHITE, CLR_RED, CLR_TEAL
    };
    int adoptedCount = 0, vaccinatedCount = 0;
    long totalAge = 0;
    int total, available, s, k, barLen;
    double avgAge, rate;
    const Pet *p;
    char revStr[32];

    printPageHeader("RINGKASAN RUMAH SAHABAT BULU", "Kondisi sahabat, vaksinasi, dan capaian adopsi saat ini");
    if (db->count == 0) { printf("  Belum ada hewan yang terdaftar.\n"); return; }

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
    formatRupiah(sumFeePaid(db->data, db->count), revStr, sizeof(revStr));

    setColor(CLR_RED);
    printf("  +---------------------------------------------------------------------+\n");
    resetColor();
    printf("  |  Total Hewan Terdaftar : %-4d         Sudah Divaksin : %-3d / %-3d    |\n",
           total, vaccinatedCount, total);
    printf("  |  Siap Diadopsi         : ");
    setColor(CLR_GREEN); printf("%-4d", available); resetColor();
    printf("         Rata-rata Umur : %5.1f bulan  |\n", avgAge);
    printf("  |  Sudah Punya Rumah     : ");
    setColor(CLR_CYAN); printf("%-3d (%3.0f%%)", adoptedCount, rate); resetColor();
    printf("   Dana Perawatan : %-13s |\n", revStr);
    setColor(CLR_RED);
    printf("  +---------------------------------------------------------------------+\n\n");
    resetColor();

    setColor(CLR_WHITE);
    printf("  Sebaran Sahabat per Jenis:\n\n");
    resetColor();

    for (s = DOG; s <= FISH; s++) {
        barLen = total > 0 ? (speciesCount[s] * 24) / total : 0;
        if (speciesCount[s] > 0 && barLen == 0) barLen = 1;

        printf("  %-8s [", speciesName(s));
        setColor(barColors[s]);
        for (k = 0; k < 24; k++) {
            putchar(k < barLen ? '#' : '.');
        }
        resetColor();
        printf("] %d hewan\n", speciesCount[s]);
    }
}
