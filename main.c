#include <stdio.h>
#include <string.h>

#define MAX_DATA 25

typedef struct {
    int id;
    long tanggal;          /* Format YYYYMMDD, contoh: 20261125 */
    char jenis_bbm[20];
    double liter;
    long biaya;
    double jarak_km;
    double km_per_liter;
    char status[16];       /* "Hemat", "Normal", "Boros" */
} LogBBM;

/* Deklarasi fungsi (minimal 4 fungsi di luar main) */
void muat_data_contoh(LogBBM data[], int *jumlah);
void perbarui_analisis(LogBBM data[], int jumlah, double *rata_efisiensi, long *total_biaya, double *total_jarak);
int tambah_data(LogBBM data[], int *jumlah, int kapasitas);
void tampilkan_data(const LogBBM data[], int jumlah);
void urutkan_data(LogBBM data[], int jumlah);
void cari_data(const LogBBM data[], int jumlah);
int baca_int_rentang(const char *prompt, int min, int max);
double baca_double_min(const char *prompt, double min);

int main(void) {
    LogBBM daftar_log[MAX_DATA];
    int jumlah_data = 0;
    int pilihan;

    muat_data_contoh(daftar_log, &jumlah_data);

    do {
        printf("\n=== PENCATAT & ANALISIS KONSUMSI BBM KOMUTER ===\n");
        printf("Data tersimpan: %d / %d\n", jumlah_data, MAX_DATA);
        printf("1. Tambah data pengisian & jarak tempuh\n");
        printf("2. Tampilkan data & ringkasan analisis\n");
        printf("3. Urutkan data (algoritma sorting mandiri)\n");
        printf("4. Cari data (algoritma searching mandiri)\n");
        printf("0. Keluar\n");

        pilihan = baca_int_rentang("Pilih menu: ", 0, 4);

        switch (pilihan) {
            case 1:
                if (!tambah_data(daftar_log, &jumlah_data, MAX_DATA)) {
                    printf("Kapasitas data penuh (%d entri).\n", MAX_DATA);
                }
                break;
            case 2:
                if (jumlah_data == 0) {
                    printf("Belum ada data untuk ditampilkan.\n");
                } else {
                    tampilkan_data(daftar_log, jumlah_data);
                }
                break;
            case 3:
                if (jumlah_data == 0) {
                    printf("Belum ada data untuk diurutkan.\n");
                } else {
                    urutkan_data(daftar_log, jumlah_data);
                }
                break;
            case 4:
                if (jumlah_data == 0) {
                    printf("Belum ada data untuk dicari.\n");
                } else {
                    cari_data(daftar_log, jumlah_data);
                }
                break;
            case 0:
                printf("Program selesai. Terima kasih.\n");
                break;
        }
    } while (pilihan != 0);

    return 0;
}

/* 1. Memuat minimal 5 data contoh awal */
void muat_data_contoh(LogBBM data[], int *jumlah) {

    int i;
    for (i = 0; i < 5; i++) {
        data[i] = awal[i];
        data[i].km_per_liter = data[i].jarak_km / data[i].liter;
    }
    *jumlah = 5;

    double rata;
    long total_biaya;
    double total_jarak;
    perbarui_analisis(data, *jumlah, &rata, &total_biaya, &total_jarak);
}

/* 2. Pengolahan data bermakna: rata-rata km/L, total biaya/jarak, & status efisiensi */
void perbarui_analisis(LogBBM data[], int jumlah, double *rata_efisiensi, long *total_biaya, double *total_jarak) {
    int i;
    double sum_rasio = 0.0;
    *total_biaya = 0;
    *total_jarak = 0.0;

    for (i = 0; i < jumlah; i++) {
        if (data[i].liter > 0.0) {
            data[i].km_per_liter = data[i].jarak_km / data[i].liter;
        } else {
            data[i].km_per_liter = 0.0;
        }
        sum_rasio += data[i].km_per_liter;
        *total_biaya += data[i].biaya;
        *total_jarak += data[i].jarak_km;
    }

    *rata_efisiensi = (jumlah > 0) ? (sum_rasio / jumlah) : 0.0;

    for (i = 0; i < jumlah; i++) {
        if (data[i].km_per_liter >= (*rata_efisiensi) * 1.08) {
            strcpy(data[i].status, "Hemat");
        } else if (data[i].km_per_liter <= (*rata_efisiensi) * 0.92) {
            strcpy(data[i].status, "Boros");
        } else {
            strcpy(data[i].status, "Normal");
        }
    }
}

/* 3. Tambah data baru dengan validasi rentang */
int tambah_data(LogBBM data[], int *jumlah, int kapasitas) {
    if (*jumlah >= kapasitas) {
        return 0;
    }

    LogBBM baru;
    baru.id = (int)baca_double_min("Masukkan ID Log (min 1): ", 1.0);
    baru.tanggal = (long)baca_double_min("Masukkan Tanggal (YYYYMMDD, misal 20261125): ", 20000101.0);

    printf("Masukkan Jenis BBM (misal Pertalite / Pertamax): ");
    scanf(" %19s", baru.jenis_bbm);

    baru.liter = baca_double_min("Masukkan jumlah liter (> 0.1): ", 0.1);
    baru.biaya = (long)baca_double_min("Masukkan total biaya Rp (>= 1000): ", 1000.0);
    baru.jarak_km = baca_double_min("Masukkan jarak tempuh km (> 1.0): ", 1.0);

    data[*jumlah] = baru;
    (*jumlah)++;

    double rata;
    long total_biaya;
    double total_jarak;
    perbarui_analisis(data, *jumlah, &rata, &total_biaya, &total_jarak);

    printf("Data berhasil ditambahkan (%.2f km/L).\n", data[*jumlah - 1].km_per_liter);
    return 1;
}

/* 4. Tampilkan seluruh data beserta ringkasan analisis */
void tampilkan_data(const LogBBM data[], int jumlah) {
    LogBBM salinan[MAX_DATA];
    int i;
    for (i = 0; i < jumlah; i++) {
        salinan[i] = data[i];
    }

    double rata_efisiensi;
    long total_biaya;
    double total_jarak;
    perbarui_analisis(salinan, jumlah, &rata_efisiensi, &total_biaya, &total_jarak);

    printf("\n%-5s | %-8s | %-10s | %-6s | %-8s | %-8s | %-7s | %-6s\n",
           "ID", "Tanggal", "BBM", "Liter", "Biaya", "Jarak", "km/L", "Status");
    printf("--------------------------------------------------------------------------------\n");
    for (i = 0; i < jumlah; i++) {
        printf("%-5d | %-8ld | %-10s | %-6.2f | %-8ld | %-8.1f | %-7.2f | %-6s\n",
               salinan[i].id, salinan[i].tanggal, salinan[i].jenis_bbm,
               salinan[i].liter, salinan[i].biaya, salinan[i].jarak_km,
               salinan[i].km_per_liter, salinan[i].status);
    }

    printf("\n--- Ringkasan Analisis ---\n");
    printf("Total jarak tempuh : %.1f km\n", total_jarak);
    printf("Total biaya BBM    : Rp %ld\n", total_biaya);
    printf("Rata-rata efisiensi: %.2f km/L\n", rata_efisiensi);
}

/* 5. Sorting mandiri (Selection Sort) berdasarkan biaya atau efisiensi */
void urutkan_data(LogBBM data[], int jumlah) {
    int kriteria = baca_int_rentang("Urutkan berdasarkan (1 = Biaya Tertinggi, 2 = Efisiensi km/L Tertinggi): ", 1, 2);
    int i, j, idx_terbaik;
    LogBBM temp;

    for (i = 0; i < jumlah - 1; i++) {
        idx_terbaik = i;
        for (j = i + 1; j < jumlah; j++) {
            int lebih_baik = 0;
            if (kriteria == 1 && data[j].biaya > data[idx_terbaik].biaya) {
                lebih_baik = 1;
            } else if (kriteria == 2 && data[j].km_per_liter > data[idx_terbaik].km_per_liter) {
                lebih_baik = 1;
            }

            if (lebih_baik) {
                idx_terbaik = j;
            }
        }
        if (idx_terbaik != i) {
            temp = data[i];
            data[i] = data[idx_terbaik];
            data[idx_terbaik] = temp;
        }
    }

    printf("Data berhasil diurutkan.\n");
    tampilkan_data(data, jumlah);
}

/* 6. Searching mandiri (Linear Search) berdasarkan ID atau Jenis BBM */
void cari_data(const LogBBM data[], int jumlah) {
    int mode = baca_int_rentang("Cari berdasarkan (1 = ID Log, 2 = Jenis BBM): ", 1, 2);
    int i, ditemukan = 0;

    if (mode == 1) {
        int cari_id = (int)baca_double_min("Masukkan ID Log yang dicari: ", 1.0);
        for (i = 0; i < jumlah; i++) {
            if (data[i].id == cari_id) {
                printf("Ditemukan -> ID: %d | Tgl: %ld | BBM: %s | %.2f km/L | Status: %s\n",
                       data[i].id, data[i].tanggal, data[i].jenis_bbm,
                       data[i].km_per_liter, data[i].status);
                ditemukan = 1;
                break;
            }
        }
    } else {
        char cari_bbm[20];
        printf("Masukkan Jenis BBM yang dicari: ");
        scanf(" %19s", cari_bbm);
        for (i = 0; i < jumlah; i++) {
            if (strcmp(data[i].jenis_bbm, cari_bbm) == 0) {
                printf("Ditemukan -> ID: %d | Tgl: %ld | BBM: %s | %.2f km/L | Status: %s\n",
                       data[i].id, data[i].tanggal, data[i].jenis_bbm,
                       data[i].km_per_liter, data[i].status);
                ditemukan = 1;
            }
        }
    }

    if (!ditemukan) {
        printf("Data yang dicari tidak ditemukan.\n");
    }
}

/* Fungsi bantu validasi input integer dalam rentang */
int baca_int_rentang(const char *prompt, int min, int max) {
    int nilai;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &nilai) == 1 && nilai >= min && nilai <= max) {
            return nilai;
        }
        printf("Input tidak ngentot. Masukkan angka antara %d hingga %d.\n", min, max);
        while (getchar() != '\n') {
            /* bersihkan buffer input */
        }
    }
}

/* Fungsi bantu validasi input angka minimal */
double baca_double_min(const char *prompt, double min) {
    double nilai;
    while (1) {
        printf("%s", prompt);
        if (scanf("%lf", &nilai) == 1 && nilai >= min) {
            return nilai;
        }
        printf("Input tidak valid. Masukkan nilai minimal %.2f.\n", min);
        while (getchar() != '\n') {
            /* bersihkan buffer input */
        }
    }
}