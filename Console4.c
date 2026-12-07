#include <stdio.h>

// ==========================================
// FUNCTION UNTUK MENGHITUNG RATA-RATA SUBSKALA
// ==========================================

double hitung_subskala(const int skor[],
                       const int daftar_item[],
                       int jumlah_item,
                       int reverse) {

    double total = 0.0;
    int i, nilai;

    for (i = 0; i < jumlah_item; i++) {

        nilai = skor[daftar_item[i]];

        if (reverse == 1) {
            nilai = 6 - nilai;
        }

        total += nilai;
    }

    return total / jumlah_item;
}

// ==========================================
// MAIN PROGRAM
// ==========================================

int main() {

    int skor[27];
    int i;

    // Daftar pertanyaan
    char soal[26][300] = {

        "saya tidak menerima dan menghakimi kelemahan dan kekurangan saya.",
        "ketika saya sedang terpuruk, saya cenderung terobsesi dan terus terpaku pada segala hal yang salah.",
        "ketika hal-hal buruk terjadi pada saya, saya melihat kesulitan hidup sebagai bagian hidup yang dilewati semua orang .",
        "ketika saya memikirkan kekurangan saya, hal tersebut akan membuat diri saya terkucil dari seisi dunia.",
        "Saya merasa perlu mengetahui informasi terbaru.",
        "Saya mencoba untuk mencintai diri saya ketika saya merasakan sakit secara emosional",
		"Ketika saya gagal pada suatu hal yang penting bagi saya, saya larut dalam perasaan tidak mampu",
		"Ketika saya merasa sedih, saya mengingatkan diri saya bahwa ada banyak orang di dunia ini yang mengalami hal yang sama dengan saya",
		"Di waktu-waktu yang sangat sulit, saya cenderung bersikap keras pada diri saya"
		"Ketika sesuatu membuat saya kesal, saya berusaha menjaga emosi saya tetap stabil",
		"Ketika saya merasa merasa tidak mampu pada beberapa hal, saya mengingatkan diri saya bahwa perasaan tidak mampu juga dirasakan oleh sebagian besar orang",
		"Saya tidak toleran dan tidak sabar terhadap beberapa aspek kepribadian saya yang tidak saya sukai",
		"Ketika saya mengalami waktu sulit, saya akan memberikan kepedulian dan kelembutan yang saya butuhkan",
		"Ketika saya merasa sedih, saya cenderung merasa orang lain mungkin lebih bahagia dibandingkan saya",
		"Ketika suatu hal menyakitkan terjadi, saya mencoba untuk melihat situasi secara berimbang",
		"Saya mencoba untuk melihat kegagalan saya sebagai bagian dari kondisi yang dialami manusia pada umumnya",
		"Ketika saya melihat aspek-aspek diri saya yang tidak saya sukai, saya merasa sedih pada diri saya",
		"Ketika saya gagal pada suatu hal yang penting bagi saya, saya berusaha untuk melihatnya sebagai sesuatu yang wajar",
		"Ketika saya sungguh menderita, saya cenderung merasa bahwa orang lain lebih mudah dalam menjalani hidup",
		"Saya baik terhadap diri saya saat mengalami penderitaan",
		"Ketika suatu hal menjengkelkan terjadi, saya terbawa perasaan",
		"Saya bisa bersikap tidak berperasaan pada diri saya saat mengalami penderitaan",
		"Ketika saya sedang terpuruk, saya mencoba menanggapi perasaan saya dengan rasa ingin tahu dan keterbukaan",
		"Saya bersikap toleran terhadap kelemahan dan kekurangan saya",
		"Ketika sesuatu yang menyakitkan terjadi, saya cenderung membesar-besarkan hal tersebut",
		"Ketika saya gagal pada hal yang penting bagi saya, saya cenderung merasa sendiri di tengah-tengah kegagalan tersebut",
		"Saya mencoba untuk memahami dan bersabar pada aspek-aspek kepribadian saya yang tidak saya sukai",

    };

    // ======================================
    // INPUT KUESIONER
    // ======================================

    printf("========================================\n");
    printf("       KUESIONER SELF-COMPASSION\n");
    printf("========================================\n");

    printf("Pilih jawaban berdasarkan kesesuaian:\n\n");

    for (i = 1; i <= 26; i++) {

        printf("\n----------------------------------------\n");
        printf("Pertanyaan %d:\n", i);
        printf("%s\n\n", soal[i - 1]);

        printf("1. Sangat Tidak Sesuai\n");
        printf("2. Tidak Sesuai\n");
        printf("3. Netral\n");
        printf("4. Sesuai\n");
        printf("5. Sangat Sesuai\n");

        do {

            printf("\nMasukkan pilihan (1-5): ");

            if (scanf("%d", &skor[i]) != 1) {

                int c;

                while ((c = getchar()) != '\n' && c != EOF);

                skor[i] = 0;
            }

            if (skor[i] < 1 || skor[i] > 5) {
                printf("Pilihan tidak valid! Masukkan angka 1-5.\n");
            }

        } while (skor[i] < 1 || skor[i] > 5);
    }

    // ======================================
    // DAFTAR ITEM SETIAP SUBSKALA
    // ======================================

    int item_sk[] = {5, 12, 19, 23, 26};
    int item_ch[] = {3, 7, 10, 15};
    int item_mi[] = {9, 14, 17, 22};
    int item_sj[] = {1, 8, 11, 16, 21};
    int item_is[] = {4, 13, 18, 25};
    int item_oi[] = {2, 6, 20, 24};

    // ======================================
    // PERHITUNGAN ENAM SUBSKALA
    // ======================================

    double self_kindness =
        hitung_subskala(skor, item_sk, 5, 0);

    double common_humanity =
        hitung_subskala(skor, item_ch, 4, 0);

    double mindfulness =
        hitung_subskala(skor, item_mi, 4, 0);

    double self_judgment =
        hitung_subskala(skor, item_sj, 5, 1);

    double isolation =
        hitung_subskala(skor, item_is, 4, 1);

    double over_identification =
        hitung_subskala(skor, item_oi, 4, 1);

    // ======================================
    // PERHITUNGAN SKOR TOTAL
    // ======================================

    double total_sc =
        (self_kindness +
         common_humanity +
         mindfulness +
         self_judgment +
         isolation +
         over_identification) / 6.0;

    // ======================================
    // MENAMPILKAN HASIL JAWABAN
    // ======================================

    printf("\n\n========================================\n");
    printf("           HASIL JAWABAN\n");
    printf("========================================\n");

    for (i = 1; i <= 26; i++) {
        printf("Pertanyaan %2d : %d\n", i, skor[i]);
    }

    // ======================================
    // MENAMPILKAN HASIL PERHITUNGAN
    // ======================================

    printf("\n========================================\n");
    printf("     HASIL PERHITUNGAN SELF-COMPASSION\n");
    printf("========================================\n");

    printf("1. Self-Kindness       : %.2f\n", self_kindness);
    printf("2. Common Humanity     : %.2f\n", common_humanity);
    printf("3. Mindfulness         : %.2f\n", mindfulness);
    printf("4. Self-Judgment (R)   : %.2f\n", self_judgment);
    printf("5. Isolation (R)       : %.2f\n", isolation);
    printf("6. Over-Identification : %.2f\n", over_identification);

    printf("----------------------------------------\n");

    printf("SKOR TOTAL             : %.2f\n", total_sc);

    if (total_sc < 2.50) {
        printf("Kategori               : RENDAH\n");
    }
    else if (total_sc <= 3.50) {
        printf("Kategori               : SEDANG\n");
    }
    else {
        printf("Kategori               : TINGGI\n");
    }

    printf("========================================\n");

    return 0;
}
