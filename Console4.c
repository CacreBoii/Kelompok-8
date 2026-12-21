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
