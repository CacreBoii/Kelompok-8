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
