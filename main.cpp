/ ---------- READ: menampilkan data ---------- /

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

static void tampilkan_tabel(const Responden *list
