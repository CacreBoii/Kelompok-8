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
