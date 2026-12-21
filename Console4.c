#ifdef _WIN32
#include <windows.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define JML_SOAL       26
#define JML_SUBSKALA   6
#define MAX_RESPONDEN  200
#define NAMA_LEN       50
#define TEKS_LEN       200
static int LEBAR = 80;         
static int TINGGI_LAYAR = 25;  
#define NAMA_FILE      "data_welas_diri.dat"

/* Indeks subskala */
enum { KASIH, HAKIM, KEMANUSIAAN, ISOLASI, KEWAWASAN, OVERIDENT };


#define NEGATIF(s) ((s) == HAKIM || (s) == ISOLASI || (s) == OVERIDENT)

static const char *NAMA_SUBSKALA[JML_SUBSKALA] = {
    "Mengasihi Diri",
    "Menghakimi Diri",
    "Kemanusiaan Universal",
    "Isolasi",
    "Kewawasan",
    "Overidentifikasi"
};

static const char *LABEL_SKALA[6] = {
    "",
    "Hampir Tidak Pernah",
    "Jarang",
    "Kadang-kadang",
    "Sering",
    "Hampir Selalu"
};
/* ---------- STRUCT ---------- */

typedef struct {
    char teks[TEKS_LEN];   
    int  subskala;         
} Pertanyaan;

typedef struct {
    int    id;
    char   nama[NAMA_LEN];
    int    jawaban[JML_SOAL];         
    double skor_sub[JML_SUBSKALA];    
    double skor_total;                
} Responden;

/* Bank 26 pertanyaan (array of struct)*/
static const Pertanyaan bank[JML_SOAL] = {
    { "Saya tidak menerima dan menghakimi kelemahan dan kekurangan saya", HAKIM },
    { "Ketika saya sedang terpuruk, saya cenderung terobsesi dan terus terpaku pada segala hal yang salah", OVERIDENT },
    { "Ketika hal-hal buruk terjadi pada saya, saya melihat kesulitan hidup sebagai bagian hidup yang dilewati semua orang", KEMANUSIAAN },
    { "Ketika saya memikirkan kekurangan saya, hal tersebut akan membuat diri saya terkucil dari seisi dunia", ISOLASI },
    { "Saya mencoba untuk mencintai diri saya ketika saya merasakan sakit secara emosional", KASIH },
    { "Ketika saya gagal pada suatu hal yang penting bagi saya, saya larut dalam perasaan tidak mampu", OVERIDENT },
    { "Ketika saya merasa sedih, saya mengingatkan diri saya bahwa ada banyak orang di dunia ini yang mengalami hal yang sama dengan saya", KEMANUSIAAN },
    { "Di waktu-waktu yang sangat sulit, saya cenderung bersikap keras pada diri saya", HAKIM },
    { "Ketika sesuatu membuat saya kesal, saya berusaha menjaga emosi saya tetap stabil", KEWAWASAN },
    { "Ketika saya merasa tidak mampu pada beberapa hal, saya mengingatkan diri saya bahwa perasaan tidak mampu juga dirasakan oleh sebagian besar orang", KEMANUSIAAN },
    { "Saya tidak toleran dan tidak sabar terhadap beberapa aspek kepribadian saya yang tidak saya sukai", HAKIM },
    { "Ketika saya mengalami waktu sulit, saya akan memberikan kepedulian dan kelembutan yang saya butuhkan", KASIH },
    { "Ketika saya merasa sedih, saya cenderung merasa orang lain mungkin lebih bahagia dibandingkan saya", ISOLASI },
    { "Ketika suatu hal menyakitkan terjadi, saya mencoba untuk melihat situasi secara berimbang", KEWAWASAN },
    { "Saya mencoba untuk melihat kegagalan saya sebagai bagian dari kondisi yang dialami manusia pada umumnya", KEMANUSIAAN },
    { "Ketika saya melihat aspek-aspek diri saya yang tidak saya sukai, saya merasa sedih pada diri saya", HAKIM },
    { "Ketika saya gagal pada suatu hal yang penting bagi saya, saya berusaha untuk melihatnya sebagai sesuatu yang wajar", KEWAWASAN },
    { "Ketika saya sungguh menderita, saya cenderung merasa bahwa orang lain lebih mudah dalam menjalani hidup", ISOLASI },
    { "Saya baik terhadap diri saya saat mengalami penderitaan", KASIH },
    { "Ketika suatu hal menjengkelkan terjadi, saya terbawa perasaan", OVERIDENT },
    { "Saya bisa bersikap tidak berperasaan pada diri saya saat mengalami penderitaan", HAKIM },
    { "Ketika saya sedang terpuruk, saya mencoba menanggapi perasaan saya dengan rasa ingin tahu dan keterbukaan", KEWAWASAN },
    { "Saya bersikap toleran terhadap kelemahan dan kekurangan saya", KASIH },
    { "Ketika sesuatu yang menyakitkan terjadi, saya cenderung membesar-besarkan hal tersebut", OVERIDENT },
    { "Ketika saya gagal pada hal yang penting bagi saya, saya cenderung merasa sendiri di tengah-tengah kegagalan tersebut", ISOLASI },
    { "Saya mencoba untuk memahami dan bersabar pada aspek-aspek kepribadian saya yang tidak saya sukai", KASIH }
};

/* Data responden (array of struct) */
static Responden db[MAX_RESPONDEN];
static int jml = 0;

/* ---------- UTILITAS TAMPILAN ---------- */

/* Membaca ukuran jendela konsol yang sebenarnya */
static void ukur_layar(void) {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (GetConsoleScreenBufferInfo(h, &info)) {
        LEBAR = info.srWindow.Right - info.srWindow.Left + 1;
        TINGGI_LAYAR = info.srWindow.Bottom - info.srWindow.Top + 1;
        if (LEBAR < 40) LEBAR = 40;
        if (TINGGI_LAYAR < 15) TINGGI_LAYAR = 15;
        return;
    }
#endif
    LEBAR = 80;
    TINGGI_LAYAR = 25;
}

static void bersihkan_layar(void) {
    ukur_layar();   /* ukuran diperbarui setiap kali layar dibersihkan */
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void baca_baris(char *buf, size_t n) {
    if (fgets(buf, (int)n, stdin))
        buf[strcspn(buf, "\n")] = '\0';
    else
        buf[0] = '\0';
}

static int baca_int(const char *prompt, int min, int max) {
    char buf[64];
    int v;
    for (;;) {
        printf("%s", prompt);
        baca_baris(buf, sizeof buf);
        if (sscanf(buf, "%d", &v) == 1 && v >= min && v <= max)
            return v;
        printf("  Input tidak valid, masukkan angka %d sampai %d.\n", min, max);
    }
}

static void garis(char c) {
    for (int i = 0; i < LEBAR; i++) putchar(c);
    putchar('\n');
}

/* Mencetak teks di tengah lebar layar secara horizontal */
static void cetak_tengah(const char *s) {
    int pad = ((int)LEBAR - (int)strlen(s)) / 2;
    if (pad < 0) pad = 0;
    printf("%*s%s\n", pad, "", s);
}

/* Mencetak baris kosong agar konten berada di tengah layar secara vertikal */
static void spasi_atas(int jumlah_baris_konten) {
    int atas = (TINGGI_LAYAR - jumlah_baris_konten) / 2;
    for (int i = 0; i < atas; i++) putchar('\n');
}

/* Menunggu input 0 untuk kembali ke menu sebelumnya */
static void jeda(void) {
    char b[16];
    for (;;) {
        printf("\nKetik 0 lalu Enter untuk kembali: ");
        baca_baris(b, sizeof b);
        if (strcmp(b, "0") == 0) return;
        printf("Input tidak valid. Ketik 0 untuk kembali.\n");
    }
} 


/* ---------- FILE PROCESSING ---------- */

static int muat_file(void) {
    FILE *f = fopen(NAMA_FILE, "rb");
    int n = 0;
    if (!f) return 0;                       /* file belum ada: mulai kosong */
    if (fread(&n, sizeof n, 1, f) == 1 && n >= 0 && n <= MAX_RESPONDEN)
        jml = (int)fread(db, sizeof(Responden), (size_t)n, f);
    fclose(f);
    return 1;
}

static int simpan_file(void) {
    FILE *f = fopen(NAMA_FILE, "wb");
    if (!f) {
        printf("Gagal menyimpan ke file %s\n", NAMA_FILE);
        return 0;
    }
    fwrite(&jml, sizeof jml, 1, f);
    fwrite(db, sizeof(Responden), (size_t)jml, f);
    fclose(f);
    return 1;
}

/* ---------- PERHITUNGAN SKOR ---------- */

static void hitung_skor(Responden *r) {
    double sum[JML_SUBSKALA] = {0};
    int    cnt[JML_SUBSKALA] = {0};

    for (int i = 0; i < JML_SOAL; i++) {
        int s = bank[i].subskala;
        sum[s] += r->jawaban[i];
        cnt[s]++;
    }
    for (int k = 0; k < JML_SUBSKALA; k++)
        r->skor_sub[k] = sum[k] / cnt[k];          /* mean per subskala */

    /* Total: subskala negatif dibalik (1=5, 2=4, 3=3, 4=2, 5=1) */
    double tot = 0;
    for (int k = 0; k < JML_SUBSKALA; k++) {
        double m = r->skor_sub[k];
        tot += NEGATIF(k) ? (6.0 - m) : m;
    }
    r->skor_total = tot / JML_SUBSKALA;
}

/* Kategori ini adalah asumsi umum; sesuaikan dengan acuan yang dipakai */
static const char *kategori(double t) {
    if (t < 2.5)  return "Rendah";
    if (t < 3.5)  return "Sedang";
    return "Tinggi";
}

/* ---------- PENCARIAN & COMPARATOR ---------- */

static int cmp_total(const void *a, const void *b) {
    const Responden *x = a, *y = b;
    if (x->skor_total < y->skor_total) return 1;   /* turun */
    if (x->skor_total > y->skor_total) return -1;
    return 0;
}

static int cmp_nama(const void *a, const void *b) {
    const Responden *x = a, *y = b;
    return strcmp(x->nama, y->nama);
}

static int cmp_id(const void *a, const void *b) {
    const Responden *x = a, *y = b;
    return x->id - y->id;
}

/* Pencarian ID dengan bsearch (data diurutkan dulu berdasarkan ID) */
static Responden *cari_id(int id) {
    Responden key;
    memset(&key, 0, sizeof key);
    key.id = id;
    qsort(db, (size_t)jml, sizeof(Responden), cmp_id);
    return bsearch(&key, db, (size_t)jml, sizeof(Responden), cmp_id);
}

/* Pencarian nama (sebagian, tidak peka huruf besar/kecil) */
static int mengandung_ci(const char *hay, const char *needle) {
    size_t n = strlen(needle);
    if (n == 0) return 1;
    for (; *hay; hay++) {
        size_t i = 0;
        while (i < n && hay[i] &&
               tolower((unsigned char)hay[i]) == tolower((unsigned char)needle[i]))
            i++;
        if (i == n) return 1;
    }
    return 0;
}

static int max_id(void) {
    int m = 0;
    for (int i = 0; i < jml; i++)
        if (db[i].id > m) m = db[i].id;
    return m;
}


/* ---------- CREATE: mengisi kuesioner ---------- */

/* Mengembalikan 1 jika selesai, 0 jika dibatalkan dengan input 0 */
static int isi_jawaban(Responden *r) {
    printf("\nPetunjuk: pilih angka 1 (%s) sampai 5 (%s).\n", LABEL_SKALA[1], LABEL_SKALA[5]);
    printf("Ketik 0 kapan saja untuk membatalkan.\n\n");
    for (int i = 0; i < JML_SOAL; i++) {
        printf("%2d. %s\n", i + 1, bank[i].teks);
        printf("    1=%s | 2=%s | 3=%s | 4=%s | 5=%s\n",
               LABEL_SKALA[1], LABEL_SKALA[2], LABEL_SKALA[3],
               LABEL_SKALA[4], LABEL_SKALA[5]);
        r->jawaban[i] = baca_int("    Jawaban: ", 0, 5);
        if (r->jawaban[i] == 0) return 0;
        printf("\n");
    }
    return 1;
}

static void tambah_responden(void) {
    Responden r;
    char nama[NAMA_LEN];

    if (jml >= MAX_RESPONDEN) {
        printf("Data sudah penuh (maksimum %d).\n", MAX_RESPONDEN);
        jeda();
        return;
    }

    bersihkan_layar();
    cetak_tengah("== ISI KUESIONER SKALA WELAS DIRI ==");
    garis('-');
    printf("\nNama responden (ketik 0 untuk kembali): ");
    baca_baris(nama, sizeof nama);
    if (strcmp(nama, "0") == 0) return;
    if (nama[0] == '\0') strcpy(nama, "(tanpa nama)");

    memset(&r, 0, sizeof r);
    r.id = max_id() + 1;
    strcpy(r.nama, nama);

    if (!isi_jawaban(&r)) {
        printf("\nPengisian dibatalkan. Data tidak disimpan.\n");
        jeda();
        return;
    }
    hitung_skor(&r);

    db[jml++] = r;
    if (simpan_file())
        printf("Data berhasil disimpan dengan ID %d.\n", r.id);
    jeda();
}
