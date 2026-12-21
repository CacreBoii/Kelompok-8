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
