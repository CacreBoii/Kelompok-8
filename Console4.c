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
static int LEBAR = 80;         /* lebar konsol, diisi otomatis */
static int TINGGI_LAYAR = 25;  /* tinggi konsol, diisi otomatis */
#define NAMA_FILE      "data_welas_diri.dat"
#define MERAH "\033[1;31m"
#define RESET "\033[0m"

/* Indeks subskala */
enum { KASIH, HAKIM, KEMANUSIAAN, ISOLASI, KEWAWASAN, OVERIDENT };

/* Subskala negatif: skor butirnya dibalik (6 - x) saat menghitung total */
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

/* Bank 26 pertanyaan (array of struct), sesuai urutan file */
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

/* Membaca jawaban 0-5. Jika salah, pesan merah muncul di baris bawah
   dan kursor kembali ke baris "Jawaban:" yang sama tanpa menulis ulang soal. */
static int baca_jawaban(int min, int max) {
    char buf[64];
    int v;
    int ada_error = 0;

    printf("    Jawaban: ");
    for (;;) {
        baca_baris(buf, sizeof buf);   /* kursor sekarang berada di baris bawah */
        if (sscanf(buf, "%d", &v) == 1 && v >= min && v <= max) {
            if (ada_error) printf("\r\033[2K");   /* hapus pesan error */
            return v;
        }
        /* tulis pesan merah di baris bawah, lalu naik 2 baris ke "Jawaban:" */
        printf("\r\033[2K" MERAH "  Input tidak valid, masukkan angka %d sampai %d." RESET "\n", min, max);
        printf("\033[2A\r\033[2K    Jawaban: ");
        ada_error = 1;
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
        r->jawaban[i] = baca_jawaban(0, 5);
        if (r->jawaban[i] == 0) return 0;
        printf("\n");
    }
    return 1;
}

static void tampilkan_detail(const Responden *r);
/* Halaman setelah kuesioner selesai: 1. Lihat hasil, 2. Exit */
static void halaman_selesai(int idx, int ok) {
    char buf[128];
    for (;;) {
        bersihkan_layar();
        spasi_atas(10);
        cetak_tengah("== KUESIONER SELESAI ==");
        garis('-');
        snprintf(buf, sizeof buf, "Responden: %s (ID %d)", db[idx].nama, db[idx].id);
        cetak_tengah(buf);
        if (ok) cetak_tengah("Data berhasil disimpan.");
        else    cetak_tengah("Peringatan: data gagal disimpan ke file.");
        putchar('\n');
        cetak_tengah("1. Lihat hasil");
        cetak_tengah("2. Exit");
        putchar('\n');

        int pilih = baca_int("Pilihan: ", 1, 2);
        if (pilih == 2) return;

        tampilkan_detail(&db[idx]);   /* membersihkan layar dan menampilkan skor */
        jeda();                       /* ketik 0 untuk kembali ke halaman ini */
    }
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
    int idx = jml - 1;
    int ok = simpan_file();

    halaman_selesai(idx, ok);
}

/* ---------- READ: menampilkan data ---------- */

static void tampilkan_detail(const Responden *r) {
    char buf[128];
    int lines = 22;

    bersihkan_layar();
    spasi_atas(lines);
    cetak_tengah("== HASIL KUESIONER SKALA WELAS DIRI ==");
    garis('-');

    snprintf(buf, sizeof buf, "ID: %d", r->id);           cetak_tengah(buf);
    snprintf(buf, sizeof buf, "Nama: %s", r->nama);       cetak_tengah(buf);
    putchar('\n');
    cetak_tengah("Skor per Subskala (mean 1-5)");
    for (int k = 0; k < JML_SUBSKALA; k++) {
        snprintf(buf, sizeof buf, "%-22s : %.2f%s", NAMA_SUBSKALA[k],
                 r->skor_sub[k], NEGATIF(k) ? "  (negatif)" : "");
        cetak_tengah(buf);
    }
    putchar('\n');
    snprintf(buf, sizeof buf, "SKOR TOTAL WELAS DIRI : %.2f", r->skor_total);
    cetak_tengah(buf);
    snprintf(buf, sizeof buf, "KATEGORI             : %s", kategori(r->skor_total));
    cetak_tengah(buf);
    garis('-');
}

static void tampilkan_tabel(const Responden *list, int n) {
    int pad = ((int)LEBAR - 62) / 2;
    if (pad < 0) pad = 0;

    printf("%*s%-4s %-5s %-25s %-8s %-8s\n", pad, "",
           "No", "ID", "Nama", "Total", "Kategori");
    printf("%*s", pad, "");
    for (int i = 0; i < 58; i++) putchar('-');
    putchar('\n');

    for (int i = 0; i < n; i++) {
        printf("%*s%-4d %-5d %-25.25s %-8.2f %-8s\n", pad, "",
               i + 1, list[i].id, list[i].nama,
               list[i].skor_total, kategori(list[i].skor_total));
    }
}

static void lihat_semua(void) {
    bersihkan_layar();
    if (jml == 0) {
        spasi_atas(3);
        cetak_tengah("Belum ada data responden.");
    } else {
        spasi_atas(jml + 6 > TINGGI_LAYAR ? 2 : jml + 6);
        cetak_tengah("== DAFTAR SEMUA RESPONDEN ==");
        putchar('\n');
        tampilkan_tabel(db, jml);
    }
    jeda();
}

static void lihat_detail(void) {
    int id = baca_int("Masukkan ID responden: ", 1, 999999);
    Responden *p = cari_id(id);
    if (!p) {
        printf("Responden dengan ID %d tidak ditemukan.\n", id);
    } else {
        tampilkan_detail(p);
    }
    jeda();
}

static void lihat_pertanyaan(void) {
    bersihkan_layar();
    cetak_tengah("== DAFTAR 26 PERTANYAAN ==");
    garis('-');
    for (int i = 0; i < JML_SOAL; i++) {
        printf("%2d. %s\n", i + 1, bank[i].teks);
        printf("    [Subskala: %s%s]\n", NAMA_SUBSKALA[bank[i].subskala],
               NEGATIF(bank[i].subskala) ? ", negatif" : "");
    }
    jeda();
}

/* ---------- SORT ---------- */

static void urutkan_data(void) {
    if (jml == 0) { printf("Belum ada data.\n"); jeda(); return; }

    printf("\nUrutkan berdasarkan:\n");
    printf("  1. Total skor (tertinggi ke terendah)\n");
    printf("  2. Nama (A-Z)\n");
    printf("  3. ID\n");
    int pilih = baca_int("Pilihan: ", 1, 3);

    if (pilih == 1)      qsort(db, (size_t)jml, sizeof(Responden), cmp_total);
    else if (pilih == 2) qsort(db, (size_t)jml, sizeof(Responden), cmp_nama);
    else                 qsort(db, (size_t)jml, sizeof(Responden), cmp_id);

    simpan_file();
    lihat_semua();
}

/* ---------- SEARCH ---------- */

static void cari_data(void) {
    printf("\nCari berdasarkan:\n");
    printf("  1. ID (exact match, bsearch)\n");
    printf("  2. Nama (sebagian)\n");
    int pilih = baca_int("Pilihan: ", 1, 2);

    if (pilih == 1) {
        lihat_detail();
        return;
    }

    char key[NAMA_LEN];
    printf("Kata kunci nama: ");
    baca_baris(key, sizeof key);

    int ketemu = 0;
    bersihkan_layar();
    cetak_tengah("== HASIL PENCARIAN ==");
    putchar('\n');
    for (int i = 0; i < jml; i++) {
        if (mengandung_ci(db[i].nama, key)) {
            if (!ketemu) tampilkan_tabel(&db[i], 0); /* header */
            Responden tmp = db[i];
            tampilkan_tabel(&tmp, 1);
            ketemu++;
        }
    }
    if (!ketemu) cetak_tengah("Tidak ada responden yang cocok.");
    jeda();
}

/* ---------- UPDATE ---------- */

static void ubah_data(void) {
    int id = baca_int("ID responden yang akan diubah: ", 1, 999999);
    Responden *p = cari_id(id);
    if (!p) { printf("ID %d tidak ditemukan.\n", id); jeda(); return; }

    printf("\n1. Ubah nama\n");
    printf("2. Isi ulang seluruh jawaban\n");
    printf("0. Batal\n");
    int pilih = baca_int("Pilihan: ", 0, 2);

    if (pilih == 1) {
        printf("Nama baru: ");
        baca_baris(p->nama, NAMA_LEN);
        if (p->nama[0] == '\0') strcpy(p->nama, "(tanpa nama)");
    } else if (pilih == 2) {
        bersihkan_layar();
        cetak_tengah("== ISI ULANG KUESIONER ==");
        garis('-');
        isi_jawaban(p);
        hitung_skor(p);
    } else {
        return;
    }
    if (simpan_file()) printf("Data berhasil diperbarui.\n");
    jeda();
}

/* ---------- DELETE ---------- */

static void hapus_data(void) {
    int id = baca_int("ID responden yang akan dihapus: ", 1, 999999);
    Responden *p = cari_id(id);
    if (!p) { printf("ID %d tidak ditemukan.\n", id); jeda(); return; }

    int idx = (int)(p - db);
    printf("Yakin menghapus '%s' (ID %d)? (y/n): ", db[idx].nama, id);
    char c[8];
    baca_baris(c, sizeof c);
    if (c[0] == 'y' || c[0] == 'Y') {
        memmove(&db[idx], &db[idx + 1], sizeof(Responden) * (size_t)(jml - idx - 1));
        jml--;
        if (simpan_file()) printf("Data berhasil dihapus.\n");
    } else {
        printf("Penghapusan dibatalkan.\n");
    }
    jeda();
}

/* ---------- MENU UTAMA ---------- */

static void tampilkan_menu(void) {
    bersihkan_layar();
    spasi_atas(16);
    cetak_tengah("=====================================");
    cetak_tengah("   SKALA WELAS DIRI (SELF-COMPASSION)");
    cetak_tengah("=====================================");
    putchar('\n');
    cetak_tengah("1. Isi kuesioner baru        (Create)");
    cetak_tengah("2. Lihat semua responden     (Read)");
    cetak_tengah("3. Lihat detail responden    (Read)");
    cetak_tengah("4. Urutkan data              (Sort)");
    cetak_tengah("5. Cari responden            (Search)");
    cetak_tengah("6. Ubah data                 (Update)");
    cetak_tengah("7. Hapus data                (Delete)");
    cetak_tengah("8. Lihat daftar 26 pertanyaan");
    cetak_tengah("0. Keluar");
    putchar('\n');
}

#ifdef _WIN32
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif
static void aktifkan_warna(void) {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    if (GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}

int main(void) {
    muat_file();   /* membaca data tersimpan dari file */

    for (;;) {
        tampilkan_menu();
        int pilih = baca_int("Pilihan: ", 0, 8);
        switch (pilih) {
            case 1: tambah_responden(); break;
            case 2: lihat_semua();      break;
            case 3: lihat_detail();     break;
            case 4: urutkan_data();     break;
            case 5: cari_data();        break;
            case 6: ubah_data();        break;
            case 7: hapus_data();       break;
            case 8: lihat_pertanyaan(); break;
            case 0:
                simpan_file();
                printf("Terima kasih telah mengisi kuesioner.\n");
                return 0;
        }
    }
}
