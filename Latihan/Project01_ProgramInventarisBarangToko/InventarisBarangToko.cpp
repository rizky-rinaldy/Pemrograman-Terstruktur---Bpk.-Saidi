// 2510010102 - M. Rizky Rinaldy

/*
Ketentuan program:
1. Minimal satu struct dengan minimal 4 anggota berbeda tipe, dan minimal satu struct bersarang.
2. Data disimpan dalam array of struct berkapasitas maksimal 50 elemen, dengan pencatat jumlah data yang terisi.
3. Menu diulang dengan do-while dan minimal memuat: tambah data, tampilkan semua data (dalam tabel), cari data, ubah data, urutkan data, dan keluar.
4. Program dipecah menjadi minimal 6 fungsi/prosedur. Gunakan const & untuk struct yang hanya dibaca, & atau pointer untuk struct yang diubah.
5. Validasi masukan: kapasitas penuh, data tidak ditemukan, dan nilai di luar batas wajar (misalnya stok negatif).
6. Isi program dengan minimal 5 data awal agar langsung dapat didemonstrasikan. 

Pengembangan opsional (nilai tambah): menu hapus data, statistik (total, rata-rata, maksimum), atau penyimpanan data ke file. Materi penyimpanan ke file dibahas pada pertemuan 15.

Contoh anggota struct : kode, nama barang, kategori, stok, harga
*/

#include <cctype>       // tolower(), isspace() untuk normalisasi input menu & trim spasi
#include <cstdlib>      // system("cls" / "clear") di bersihkanLayar()
#include <ctime>        // time(), localtime_s/r untuk tanggal otomatis di tanggalHariIni()
#include <iomanip>      // setw(), left, right, fixed, setprecision() pada tabel stok
#include <iostream>     // cin, cout, endl untuk I/O CLI
#include <limits>       // numeric_limits<streamsize>::max() untuk bersihkan buffer cin
#include <string>       // tipe string, getline(), stoi(), stod(), stoll()
#include <type_traits>  // is_floating_point_v, decay_t pada template bacaAngkaAman
#include <fstream>      // ofstream untuk export laporan stok & penjualan

using namespace std;

struct Tanggal {
    int hari, bulan, tahun;
};

struct InfoHarga {
    double modal, jual;
    int garansiHari;
};

struct Sparepart {
    string kode, nama, kategori, kompatibilitas;
    int stok, stokMinimum;
    InfoHarga harga;
    Tanggal terakhirUpdate;
};

const int MAX_SPAREPART = 50;
Sparepart daftarSparepart[MAX_SPAREPART];
int jumlahData = 0;

struct TransaksiPenjualan {
    string kodeSparepart;
    string namaSparepart;
    int jumlah;
    double hargaSatuan;
    double total;
    Tanggal tanggal;
};

const int MAX_TRANSAKSI = 200;
TransaksiPenjualan riwayatPenjualan[MAX_TRANSAKSI];
int jumlahTransaksi = 0;


// Utility
void bersihkanLayar() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

string potongTeks(const string& teks, size_t lebarMaks) {
    if (teks.size() <= lebarMaks) return teks;
    if (lebarMaks <= 3) return teks.substr(0, lebarMaks);
    return teks.substr(0, lebarMaks - 3) + "...";
}

Tanggal tanggalHariIni() {
    time_t sekarang = time(nullptr);
    tm waktuLokal{};

    #ifdef _WIN32
        localtime_s(&waktuLokal, &sekarang);
    #else
        localtime_r(&sekarang, &waktuLokal);
    #endif

    return {
        waktuLokal.tm_mday,
        waktuLokal.tm_mon + 1,
        waktuLokal.tm_year + 1900
    };
}

string trimSpasi(const string& s) {
    size_t awal = 0;
    while (awal < s.size() && isspace(static_cast<unsigned char>(s[awal]))) ++awal;
    size_t akhir = s.size();
    while (akhir > awal && isspace(static_cast<unsigned char>(s[akhir - 1]))) --akhir;
    return s.substr(awal, akhir - awal);
}

string keHurufKecil(const string& teks) {
    string hasil = teks;
    for (char& ch : hasil) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return hasil;
}

//Validasi
string bacaTeks(const string& label, const string& nilaiLama = "", bool wajib = true) {
    string input;
    while (true) {
        cout << label;
        if (!nilaiLama.empty()) cout << " [" << nilaiLama << "]";
        cout << ": ";
        getline(cin, input);

        string bersih = trimSpasi(input);
        if (!bersih.empty()) return bersih;
        if (!wajib) return nilaiLama;
        cout << "  [!] Field tidak boleh kosong.\n";
    }
}

template <typename T>
T bacaAngkaAman(const string& label, T minVal, T maxVal, bool bolehKosong = false, T nilaiLama = T{}) {
    string input;
    while (true) {
        cout << label;
        if (bolehKosong) cout << " [" << nilaiLama << "]";
        cout << ": ";
        getline(cin, input);

        string bersih = trimSpasi(input);
        if (bersih.empty()) {
            if (bolehKosong) return nilaiLama;
            cout << "  [!] Input tidak boleh kosong.\n";
            continue;
        }

        try {
            size_t idx = 0;
            if constexpr (is_floating_point_v<T>) {
                double v = stod(bersih, &idx);
                if (idx == bersih.size() && v >= static_cast<double>(minVal) && v <= static_cast<double>(maxVal)) {
                    return static_cast<T>(v);
                }
            } else {
                long long v = stoll(bersih, &idx);
                if (idx == bersih.size() && v >= static_cast<long long>(minVal) && v <= static_cast<long long>(maxVal)) {
                    return static_cast<T>(v);
                }
            }
        } catch (...) {
        }

        cout << "  [!] Input harus angka di rentang " << minVal << " - " << maxVal << ".\n";
    }
}

bool kodeSudahAda(const Sparepart daftar[], int jumlahData, const string& kode) {
    for (int i = 0; i < jumlahData; ++i) {
        if (daftar[i].kode == kode) return true;
    }
    return false;
}

int cariIndeksByKode(const Sparepart daftar[], int jumlahData, const string& kode) {
    for (int i = 0; i < jumlahData; ++i) {
        if (daftar[i].kode == kode) return i;
    }
    return -1;
}


//Prosedure
void isiDataAwal(Sparepart daftar[], int kapasitas, int& jumlahData) {
    Sparepart dummy[] = {
        {"LC-IP13", "LCD iPhone 13 OLED"     , "LCD"     , "iPhone 13 / 13 Mini", 16, 5, {650000.0, 950000.0, 30}, {12, 12, 2026}},
        {"BT-SA54", "BT Original Samsung A54", "Baterai" , "Galaxy A54 5G"      ,  4, 5, {145000.0, 230000.0, 90}, {18, 12, 2026}},
        {"FC-RM12", "Flex Charge RM Note 12" , "Flexibel", "Redmi Note 12 4G"   , 24, 6, { 28000.0,  650000.0, 0 }, {20, 12, 2026}},
        {"IC-IP11", "IC Charging 1610A3"     , "IC"      , "iPhone X / XS / 11" ,  3, 4, { 55000.0, 135000.0, 14}, {22, 12, 2026}},
        {"BC-OPR8", "Backdoor Oppo Reno 8T"  , "Casing"  , "Oppo Reno 8T 4G"    , 18, 4, { 42000.0,  95000.0, 0 }, {26, 12, 2026}},
        {"LC-SA34", "LCD Amoled Galaxy A34"  , "LCD"     , "Galaxy A34 5G"      , 12, 5, {480000.0, 720000.0, 30}, {27, 12, 2026}},
        {"BT-IP12", "BT High Cap iPhone 12"  , "Baterai" , "iPhone 12 / 12 Pro" , 15, 6, {165000.0, 275000.0, 90}, {27, 12, 2026}},
        {"CN-IP14", "Connector Charger IP14" , "Flexibel", "iPhone 14 / 14 Plus", 20, 5, { 75000.0, 150000.0, 14}, {27, 12, 2026}},
        {"CM-RM13", "Kamera Belakang RM 13"  , "Kamera"  , "Redmi Note 13 5G"   ,  6, 4, { 95000.0, 185000.0, 7 }, {27, 12, 2026}},
        {"SP-OPR9", "Speaker Buzzer Reno 9"  , "Audio"   , "Oppo Reno 9 / 9 Pro", 22, 5, { 25000.0,  60000.0, 0 }, {27, 12, 2026}}
    };

    const int JUMLAH_DUMMY = sizeof(dummy) / sizeof(dummy[0]);
    jumlahData = 0;

    for (int i = 0; i < JUMLAH_DUMMY && jumlahData < kapasitas; ++i) {
        daftar[jumlahData] = dummy[i];
        ++jumlahData;
    }
}

void tampilkanStok(const Sparepart daftar[], int jumlahData, bool jeda = true) {
    bersihkanLayar();
    const int widths[] = {6, 12, 33, 13, 8, 7, 14, 15};
    const int nKolom = 8;
    cout << "+===================================================================================================================+" << endl;
    cout << "|                                         DATA STOK SPAREPART DAN AKSESORIS                                         |" << endl;
    cout << "+===================================================================================================================+" << endl;
    if (jumlahData == 0) {
        cout << "|                   Data masih kosong (0 baris). Tekan [#] untuk data dummy atau [C] tambah item.                   |" << endl;
        cout << "+===================================================================================================================+" << endl;
    } else {
        cout << "|" << left  << setw(widths[0]) << " No"
             << "|" << left  << setw(widths[1]) << " Kode"
             << "|" << left  << setw(widths[2]) << " Nama Sparepart"
             << "|" << left  << setw(widths[3]) << " Kategori"
             << "|" << right << setw(widths[4] - 1) << "Stok" << " "
             << "|" << right << setw(widths[5] - 1) << "Min" << " "
             << "|" << right << setw(widths[6] - 1) << "Harga Jual" << " "
             << "|" << left  << setw(widths[7]) << " Update"
             << "|\n";
        cout << "+-------------------------------------------------------------------------------------------------------------------+" << endl;
        for (int i = 0; i < jumlahData; ++i) {
            const Sparepart& item = daftar[i];

            string tgl = (item.terakhirUpdate.hari < 10 ? "0" : "") + to_string(item.terakhirUpdate.hari) + "-" +
                         (item.terakhirUpdate.bulan < 10 ? "0" : "") + to_string(item.terakhirUpdate.bulan) + "-" +
                         to_string(item.terakhirUpdate.tahun);

            cout << "|" << right << setw(widths[0] - 2) << (i + 1) << "  "
                 << "|" << left  << setw(widths[1]) << (" " + potongTeks(item.kode, widths[1] - 2))
                 << "|" << left  << setw(widths[2]) << (" " + potongTeks(item.nama, widths[2] - 2))
                 << "|" << left  << setw(widths[3]) << (" " + potongTeks(item.kategori, widths[3] - 2))
                 << "|" << right << setw(widths[4] - 2) << item.stok << "  "
                 << "|" << right << setw(widths[5] - 2) << item.stokMinimum << "  "
                 << "|" << right << setw(widths[6] - 2) << fixed << setprecision(0) << item.harga.jual << "  "
                 << "|" << left  << setw(widths[7]) << (" " + tgl)
                 << "|\n";
        }
        cout << "+===================================================================================================================+" << endl;
        cout << "| \t\t\t\tMenampilkan " << to_string(jumlahData) << " data dari kapasitas " << to_string(MAX_SPAREPART) << " data (tersisa " << to_string(MAX_SPAREPART - jumlahData) << " slot)\t\t\t    |" << endl;
        cout << "+===================================================================================================================+" << endl;
    }
    if (jeda) {
        cout << "  Tekan [Enter]...";
        cin.get();
    }
}

void tambahItemBaru(Sparepart daftar[], int kapasitas, int& jumlahData) {
    tampilkanStok(daftar, jumlahData, false);
    cout << "+======================================================+" << endl;
    cout << "|           TAMBAH ITEM BARU - RNLD SPAREPART          |" << endl;
    cout << "+======================================================+" << endl;

    if (jumlahData >= kapasitas) {
        cout << "| [!] Kapasitas penuh (" << kapasitas << "/" << kapasitas << " item).       |" << endl;
        cout << "+======================================================+" << endl;
        cout << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    Sparepart itemBaru;
    while (true) {
        itemBaru.kode = bacaTeks("| ==> Kode Sparepart\t");
        if (kodeSudahAda(daftar, jumlahData, itemBaru.kode)) {
            cout << "  [!] Kode sudah terdaftar. Gunakan kode lain.\n";
        } else {
            break;
        }
    }

    itemBaru.nama               = bacaTeks("| ==> Nama Sparepart\t");
    itemBaru.kategori           = bacaTeks("| ==> Kategori\t\t");
    itemBaru.kompatibilitas     = bacaTeks("| ==> Kompatibilitas HP\t");
    itemBaru.stok               = bacaAngkaAman<int>("| ==> Stok Awal   \t", 0, 100000);
    itemBaru.stokMinimum        = bacaAngkaAman<int>("| ==> Stok Minimum\t", 0, 100000);
    itemBaru.harga.modal        = bacaAngkaAman<double>("| ==> Harga Modal \t", 0.0, 1e12);
    itemBaru.harga.jual         = bacaAngkaAman<double>("| ==> Harga Jual  \t", 0.0, 1e12);
    itemBaru.harga.garansiHari  = bacaAngkaAman<int>("| ==> Garansi     \t", 0, 3650);
    itemBaru.terakhirUpdate     = tanggalHariIni();

    daftar[jumlahData] = itemBaru;
    ++jumlahData;

    cout << "+======================================================+" << endl;
    cout << "| [OK] Item " << itemBaru.kode << " berhasil ditambahkan (" << jumlahData << "/" << kapasitas << " terisi).|" << endl;
    cout << "+======================================================+" << endl;
    cout << "  Tekan [Enter] untuk kembali ke menu utama...";
    cin.get();
}

void ubahDeskItem(Sparepart daftar[], int jumlahData) {
    tampilkanStok(daftar, jumlahData, false);
    cout << "+======================================================+" << endl;
    cout << "|         UBAH ITEM SPAREPART - RNLD SPAREPART         |" << endl;
    cout << "+======================================================+" << endl;
    if (jumlahData == 0) {
        cout << "| [!] Belum ada data sparepart untuk diubah.           |" << endl;
        cout << "+======================================================+" << endl;
        cout << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    string kodeCari = bacaTeks("| ==> Kode Sparepart");
    int idx = cariIndeksByKode(daftar, jumlahData, kodeCari);

    if (idx == -1) {
        cout << "+======================================================+" << endl;
        cout << "| [!] Sparepart dengan kode '" << kodeCari << "' tidak ditemukan. |" << endl;
        cout << "+======================================================+" << endl;
        cout << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    Sparepart* item = &daftar[idx];

    cout << "|(Kosongkan lalu Enter untuk mempertahankan nilai lama)|" << endl;
    cout << "+------------------------------------------------------+" << endl;

    item->nama               = bacaTeks("| ==> Nama Sparepart", item->nama, false);
    item->kategori           = bacaTeks("| ==> Kategori", item->kategori, false);
    item->kompatibilitas     = bacaTeks("| ==> Kompatibilitas HP", item->kompatibilitas, false);
    item->stok               = bacaAngkaAman<int>("| ==> Stok Baru (0-100000)", 0, 100000, true, item->stok);
    item->stokMinimum        = bacaAngkaAman<int>("| ==> Stok Minimum (0-100000)", 0, 100000, true, item->stokMinimum);
    item->harga.modal        = bacaAngkaAman<double>("| ==> Harga Modal (>= 0)", 0.0, 1e12, true, item->harga.modal);
    item->harga.jual         = bacaAngkaAman<double>("| ==> Harga Jual (>= 0)", 0.0, 1e12, true, item->harga.jual);
    item->harga.garansiHari  = bacaAngkaAman<int>("| ==> Garansi Hari (0-3650)", 0, 3650, true, item->harga.garansiHari);
    item->terakhirUpdate     = tanggalHariIni();

    cout << "+======================================================+" << endl;
    cout << "|     [OK] Item " << item->kode << " berhasil diperbarui.           |" << endl;
    cout << "+======================================================+" << endl;
    cout << "  Tekan [Enter] untuk kembali ke menu utama...";
    cin.get();
}

void hapusItem(Sparepart daftar[], int& jumlahData) {
    tampilkanStok(daftar, jumlahData, false);

    cout << "+======================================================+" << endl;
    cout << "|         HAPUS ITEM SPAREPART - RNLD SPAREPART        |" << endl;
    cout << "+======================================================+" << endl;

    if (jumlahData == 0) {
        cout << "| [!] Belum ada data sparepart untuk dihapus.          |" << endl;
        cout << "+======================================================+" << endl;
        cout << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    string kodeCari = bacaTeks("| ==> Kode Sparepart");
    int idx = cariIndeksByKode(daftar, jumlahData, kodeCari);

    if (idx == -1) {
        cout << "+======================================================+" << endl;
        cout << "| [!] Sparepart dengan kode '" << kodeCari << "' tidak ditemukan. |" << endl;
        cout << "+======================================================+" << endl;
        cout << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    const Sparepart& target = daftar[idx];

    cout << "+------------------------------------------------------+" << endl;
    cout << "| Kode      : " << target.kode << endl;
    cout << "| Nama      : " << target.nama << endl;
    cout << "| Kategori  : " << target.kategori << endl;
    cout << "| Sisa Stok : " << target.stok << " unit (Min: " << target.stokMinimum << ")" << endl;
    cout << "+------------------------------------------------------+\n";

    if (target.stok > 0) {
        cout << "[!] PERINGATAN: Masih ada sisa stok " << target.stok << " unit yang akan ikut terhapus!" << endl;
    }

    string konfirmasi = bacaTeks("| ==> Yakin hapus item ini? (y/n)");
    if (konfirmasi.empty() || tolower(static_cast<unsigned char>(konfirmasi[0])) != 'y') {
        cout << "+======================================================+" << endl;
        cout << "| [i] Penghapusan dibatalkan.                          |" << endl;
        cout << "+======================================================+" << endl;
        cout << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    for (int i = idx; i < jumlahData - 1; ++i) {
        daftar[i] = daftar[i + 1];
    }
    --jumlahData;

    cout << "+======================================================+" << endl;
    cout << "| [OK] Item " << kodeCari << " berhasil dihapus. Sisa data: " << jumlahData << endl;
    cout << "+======================================================+" << endl;
    cout << "  Tekan [Enter] untuk kembali ke menu utama...";
    cin.get();
}

void tampilkanTabelHasilCari(const Sparepart daftar[], int jumlahData, const string& judul) {
    bersihkanLayar();
    const int widths[] = {6, 12, 28, 12, 22, 8, 7, 13, 13};

    cout << "+=================================================================================================================================+\n"
         << "| " << left << setw(128) << potongTeks(judul, 125) << "|\n"
         << "+=================================================================================================================================+\n";

    if (jumlahData == 0) {
        cout << "| " << left << setw(128) << "Tidak ada data sparepart yang cocok." << "|\n"
             << "+=================================================================================================================================+\n";
        return;
    }

    cout << "|" << left  << setw(widths[0]) << " No"
         << "|" << left  << setw(widths[1]) << " Kode"
         << "|" << left  << setw(widths[2]) << " Nama Sparepart"
         << "|" << left  << setw(widths[3]) << " Kategori"
         << "|" << left  << setw(widths[4]) << " Kompatibilitas"
         << "|" << right << setw(widths[5] - 1) << "Stok" << " "
         << "|" << right << setw(widths[6] - 1) << "Min" << " "
         << "|" << right << setw(widths[7] - 1) << "Harga Jual" << " "
         << "|" << left  << setw(widths[8]) << " Update"
         << "|\n"
         << "+---------------------------------------------------------------------------------------------------------------------------------+\n";

    for (int i = 0; i < jumlahData; ++i) {
        const Sparepart& item = daftar[i];
        string tgl = (item.terakhirUpdate.hari < 10 ? "0" : "") + to_string(item.terakhirUpdate.hari) + "-" +
                     (item.terakhirUpdate.bulan < 10 ? "0" : "") + to_string(item.terakhirUpdate.bulan) + "-" +
                     to_string(item.terakhirUpdate.tahun);

        cout << "|" << right << setw(widths[0] - 2) << (i + 1) << "  "
             << "|" << left  << setw(widths[1]) << (" " + potongTeks(item.kode, widths[1] - 2))
             << "|" << left  << setw(widths[2]) << (" " + potongTeks(item.nama, widths[2] - 2))
             << "|" << left  << setw(widths[3]) << (" " + potongTeks(item.kategori, widths[3] - 2))
             << "|" << left  << setw(widths[4]) << (" " + potongTeks(item.kompatibilitas, widths[4] - 2))
             << "|" << right << setw(widths[5] - 2) << item.stok << "  "
             << "|" << right << setw(widths[6] - 2) << item.stokMinimum << "  "
             << "|" << right << setw(widths[7] - 2) << fixed << setprecision(0) << item.harga.jual << "  "
             << "|" << left  << setw(widths[8]) << (" " + tgl)
             << "|\n";
    }

    cout << "+=================================================================================================================================+\n"
         << "| " << left << setw(118) << ("Ditemukan " + to_string(jumlahData) + " item sparepart.") << "\t  |\n"
         << "+=================================================================================================================================+\n";
}

void cariSparepart(const Sparepart daftar[], int jumlahData) {
    tampilkanStok(daftar, jumlahData, false);

    cout << "+======================================================+\n"
         << "|          CARI SPAREPART - RNLD SPAREPART             |\n"
         << "+======================================================+\n";

    if (jumlahData == 0) {
        cout << "| [!] Belum ada data sparepart untuk dicari.            |\n"
             << "+======================================================+\n"
             << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    cout << "| [1] Cari berdasarkan Kode Sparepart                  |\n"
         << "| [2] Cari Hotkey (Nama / Kompatibilitas HP)           |\n"
         << "+======================================================+\n";

    int mode = bacaAngkaAman<int>("| ==> Pilih mode (1/2)", 1, 2);
    string kataKunci = keHurufKecil(
        bacaTeks(mode == 1 ? "| ==> Masukkan Kode" : "| ==> Hotkey (Nama/HP)")
    );

    Sparepart hasil[MAX_SPAREPART];
    int jumlahHasil = 0;

    for (int i = 0; i < jumlahData; ++i) {
        const Sparepart& item = daftar[i];
        bool cocok = false;

        if (mode == 1) {
            cocok = (keHurufKecil(item.kode) == kataKunci);
        } else {
            string namaKecil = keHurufKecil(item.nama);
            string kompKecil = keHurufKecil(item.kompatibilitas);
            cocok = (namaKecil.find(kataKunci) != string::npos) ||
                    (kompKecil.find(kataKunci) != string::npos);
        }

        if (cocok && jumlahHasil < MAX_SPAREPART) {
            hasil[jumlahHasil++] = item;
        }
    }

    string judul = (mode == 1)
        ? ("HASIL PENCARIAN KODE: " + kataKunci)
        : ("HASIL PENCARIAN HOTKEY (NAMA / KOMPATIBILITAS): " + kataKunci);

    tampilkanTabelHasilCari(hasil, jumlahHasil, judul);

    cout << "  Tekan [Enter] untuk kembali ke menu utama...";
    cin.get();
}

void tambahStok(Sparepart daftar[], int jumlahData) {
    tampilkanStok(daftar, jumlahData, false);

    cout << "+======================================================+\n"
         << "|         TAMBAH STOK SPAREPART - RNLD SPAREPART       |\n"
         << "+======================================================+\n";

    if (jumlahData == 0) {
        cout << "| [!] Belum ada data sparepart.                        |\n"
             << "+======================================================+\n"
             << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    string kodeCari = bacaTeks("| ==> Kode Sparepart\t");
    int idx = -1;
    for (int i = 0; i < jumlahData; ++i) {
        if (keHurufKecil(daftar[i].kode) == keHurufKecil(kodeCari)) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        cout << "+======================================================+\n"
             << "| [!] Sparepart dengan kode '" << kodeCari << "' tidak ditemukan. |\n"
             << "+======================================================+\n"
             << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    Sparepart* item = &daftar[idx];
    const int BATAS_STOK = 100000;
    int stokLama = item->stok;

    cout << "+------------------------------------------------------+\n"
         << "| Kode         : " << item->kode << "\n"
         << "| Nama         : " << item->nama << "\n"
         << "| Stok Saat Ini: " << item->stok << " (Min: " << item->stokMinimum << ")\n"
         << "+------------------------------------------------------+\n";

    int tambah = bacaAngkaAman<int>("| ==> Jumlah Tambah Stok", 1, BATAS_STOK);
    if (item->stok > BATAS_STOK - tambah) {
        cout << "+======================================================+\n"
             << "| [!] Total stok melebihi batas wajar (" << BATAS_STOK << ").      |\n"
             << "+======================================================+\n"
             << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    item->stok += tambah;
    item->terakhirUpdate = tanggalHariIni();

    cout << "+======================================================+\n"
         << "| [OK] Stok " << item->kode << " bertambah: " << stokLama << " -> " << item->stok << "\n"
         << "+======================================================+\n"
         << "  Tekan [Enter] untuk kembali ke menu utama...";
    cin.get();
}

void stokMinimum(const Sparepart daftar[], int jumlahData) {
    bersihkanLayar();
    const int widths[] = {6, 12, 33, 13, 8, 7, 14, 15};

    cout << "+===================================================================================================================+" << endl;
    cout << "|                                      TOP 5 STOK TERENDAH (STATISTIK MINIMUM)                                      |" << endl;
    cout << "+===================================================================================================================+" << endl;

    if (jumlahData == 0) {
        cout << "|                   Data masih kosong (0 baris). Tekan [#] untuk data dummy atau [C] tambah item.                   |" << endl;
        cout << "+===================================================================================================================+" << endl;
        cout << "  Tekan [Enter]...";
        cin.get();
        return;
    }

    Sparepart salinan[MAX_SPAREPART];
    for (int i = 0; i < jumlahData; ++i) {
        salinan[i] = daftar[i];
    }

    for (int i = 0; i < jumlahData - 1; ++i) {
        for (int j = 0; j < jumlahData - 1 - i; ++j) {
            bool tukar = false;
            if (salinan[j].stok != salinan[j + 1].stok) {
                tukar = salinan[j].stok > salinan[j + 1].stok;
            } else if (salinan[j].stokMinimum != salinan[j + 1].stokMinimum) {
                tukar = salinan[j].stokMinimum > salinan[j + 1].stokMinimum;
            } else {
                tukar = keHurufKecil(salinan[j].kode) > keHurufKecil(salinan[j + 1].kode);
            }

            if (tukar) {
                Sparepart temp = salinan[j];
                salinan[j] = salinan[j + 1];
                salinan[j + 1] = temp;
            }
        }
    }

    int jumlahTop = (jumlahData < 5) ? jumlahData : 5;

    cout << "|" << left  << setw(widths[0]) << " No"
         << "|" << left  << setw(widths[1]) << " Kode"
         << "|" << left  << setw(widths[2]) << " Nama Sparepart"
         << "|" << left  << setw(widths[3]) << " Kategori"
         << "|" << right << setw(widths[4] - 1) << "Stok" << " "
         << "|" << right << setw(widths[5] - 1) << "Min" << " "
         << "|" << right << setw(widths[6] - 1) << "Harga Beli" << " "
         << "|" << left  << setw(widths[7]) << " Update"
         << "|\n";
    cout << "+-------------------------------------------------------------------------------------------------------------------+" << endl;

    for (int i = 0; i < jumlahTop; ++i) {
        const Sparepart& item = salinan[i];

        string tgl = (item.terakhirUpdate.hari < 10 ? "0" : "") + to_string(item.terakhirUpdate.hari) + "-" +
                     (item.terakhirUpdate.bulan < 10 ? "0" : "") + to_string(item.terakhirUpdate.bulan) + "-" +
                     to_string(item.terakhirUpdate.tahun);

        cout << "|" << right << setw(widths[0] - 2) << (i + 1) << "  "
             << "|" << left  << setw(widths[1]) << (" " + potongTeks(item.kode, widths[1] - 2))
             << "|" << left  << setw(widths[2]) << (" " + potongTeks(item.nama, widths[2] - 2))
             << "|" << left  << setw(widths[3]) << (" " + potongTeks(item.kategori, widths[3] - 2))
             << "|" << right << setw(widths[4] - 2) << item.stok << "  "
             << "|" << right << setw(widths[5] - 2) << item.stokMinimum << "  "
             << "|" << right << setw(widths[6] - 2) << fixed << setprecision(0) << item.harga.modal << "  "
             << "|" << left  << setw(widths[7]) << (" " + tgl)
             << "|\n";
    }

    cout << "+===================================================================================================================+" << endl;
    cout << "| \t\t\t\tMenampilkan " << to_string(jumlahTop) << " data terendah dari "
         << to_string(jumlahData) << " data tersimpan\t\t\t\t    |" << endl;
    cout << "+===================================================================================================================+" << endl;
    cout << "  Tekan [Enter]...";
    cin.get();
}

void transaksiPenjualan(Sparepart daftar[], int jumlahData,
                        TransaksiPenjualan riwayat[], int& jumlahTrx) {
    struct BarisKeranjang {
        int indeksSparepart;
        int qty;
        double subtotal;
    };

    const int MAX_KERANJANG = 20;
    BarisKeranjang keranjang[MAX_KERANJANG];
    int jumlahItem = 0;

    if (jumlahData == 0) {
        bersihkanLayar();
        cout << "+======================================================+\n"
             << "|        TRANSAKSI PENJUALAN - RNLD SPAREPART          |\n"
             << "+======================================================+\n"
             << "| [!] Belum ada stok sparepart untuk dijual.           |\n"
             << "+======================================================+\n"
             << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    while (true) {
        tampilkanStok(daftar, jumlahData, false);

        cout << "+======================================================+\n"
             << "|        KERANJANG PENJUALAN (" << jumlahItem << "/" << MAX_KERANJANG << " baris)            |\n"
             << "+======================================================+\n";

        if (jumlahItem > 0) {
            double totalSementara = 0.0;
            for (int i = 0; i < jumlahItem; ++i) {
                const Sparepart& sp = daftar[keranjang[i].indeksSparepart];
                cout << "| " << (i + 1) << ". " << potongTeks(sp.kode, 8)
                     << " x" << keranjang[i].qty
                     << " = " << fixed << setprecision(0) << keranjang[i].subtotal << "\n";
                totalSementara += keranjang[i].subtotal;
            }
            cout << "+------------------------------------------------------+\n"
                 << "| Subtotal sementara: " << fixed << setprecision(0) << totalSementara << "\n"
                 << "+======================================================+\n";
        }

        if (jumlahItem >= MAX_KERANJANG) {
            cout << "| [!] Keranjang penuh, lanjut ke pembayaran.           |\n";
            break;
        }

        string kodeCari = bacaTeks("| ==> Kode Sparepart (atau 'selesai' / 'batal')", "", true);
        string kodeKecil = keHurufKecil(kodeCari);

        if (kodeKecil == "selesai") {
            break;
        }
        if (kodeKecil == "batal") {
            cout << "+======================================================+\n"
                 << "| [i] Transaksi dibatalkan (stok tidak berubah).       |\n"
                 << "+======================================================+\n"
                 << "  Tekan [Enter] untuk kembali ke menu utama...";
            cin.get();
            return;
        }

        int idx = cariIndeksByKode(daftar, jumlahData, kodeCari);
        if (idx == -1) {
            for (int i = 0; i < jumlahData; ++i) {
                if (keHurufKecil(daftar[i].kode) == kodeKecil) {
                    idx = i;
                    break;
                }
            }
        }

        if (idx == -1) {
            cout << "  [!] Kode '" << kodeCari << "' tidak ditemukan.\n";
            cout << "  Tekan [Enter]...";
            cin.get();
            continue;
        }

        Sparepart* item = &daftar[idx];
        int sudahDiKeranjang = 0;
        int barisSama = -1;
        for (int i = 0; i < jumlahItem; ++i) {
            if (keranjang[i].indeksSparepart == idx) {
                sudahDiKeranjang += keranjang[i].qty;
                barisSama = i;
            }
        }

        int sisaBolehJual = item->stok - sudahDiKeranjang;
        if (sisaBolehJual <= 0) {
            cout << "  [!] Stok " << item->kode << " di keranjang sudah mencapai batas (" << item->stok << ").\n";
            cout << "  Tekan [Enter]...";
            cin.get();
            continue;
        }

        cout << "| Item: " << item->nama << " | Harga: " << fixed << setprecision(0) << item->harga.jual
             << " | Sisa bisa dijual: " << sisaBolehJual << "\n";

        int qty = bacaAngkaAman<int>("| ==> Jumlah Beli", 1, sisaBolehJual);
        double sub = qty * item->harga.jual;

        if (barisSama != -1) {
            keranjang[barisSama].qty += qty;
            keranjang[barisSama].subtotal += sub;
        } else {
            keranjang[jumlahItem] = {idx, qty, sub};
            ++jumlahItem;
        }

        string lagi = bacaTeks("| ==> Tambah item lain? (y/n)");
        if (lagi.empty() || tolower(static_cast<unsigned char>(lagi[0])) != 'y') {
            break;
        }
    }

    if (jumlahItem == 0) {
        cout << "+======================================================+\n"
             << "| [i] Keranjang kosong, transaksi dibatalkan.          |\n"
             << "+======================================================+\n"
             << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    double grandTotal = 0.0;
    for (int i = 0; i < jumlahItem; ++i) {
        grandTotal += keranjang[i].subtotal;
    }

    bersihkanLayar();
    cout << "+======================================================+\n"
         << "|                 RINGKASAN PEMBAYARAN                 |\n"
         << "+======================================================+\n"
         << "| Total Tagihan : Rp " << fixed << setprecision(0) << grandTotal << "\n";

    double bayar = bacaAngkaAman<double>("| ==> Uang Tunai Diterima", grandTotal, 1e12);
    double kembalian = bayar - grandTotal;

    string konfirmasi = bacaTeks("| ==> Proses & cetak struk? (y/n)");
    if (konfirmasi.empty() || tolower(static_cast<unsigned char>(konfirmasi[0])) != 'y') {
        cout << "+======================================================+\n"
             << "| [i] Transaksi dibatalkan (stok tidak berubah).       |\n"
             << "+======================================================+\n"
             << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    Tanggal tglNow = tanggalHariIni();
    int noNota = jumlahTrx + 1;

    for (int i = 0; i < jumlahItem; ++i) {
        Sparepart* item = &daftar[keranjang[i].indeksSparepart];
        item->stok -= keranjang[i].qty;
        item->terakhirUpdate = tglNow;

        if (jumlahTrx < MAX_TRANSAKSI) {
            riwayat[jumlahTrx] = {
                item->kode,
                item->nama,
                keranjang[i].qty,
                item->harga.jual,
                keranjang[i].subtotal,
                tglNow
            };
            ++jumlahTrx;
        }
    }

    string tglStr = (tglNow.hari < 10 ? "0" : "") + to_string(tglNow.hari) + "-" +
                    (tglNow.bulan < 10 ? "0" : "") + to_string(tglNow.bulan) + "-" +
                    to_string(tglNow.tahun);

    bersihkanLayar();
    cout << "+======================================================+\n"
         << "|            RNLD SERVICE AND SPAREPART                |\n"
         << "|              STRUK PENJUALAN MINIMALIS               |\n"
         << "+------------------------------------------------------+\n"
         << "| No. Nota : INV-" << setw(4) << setfill('0') << noNota << setfill(' ')
         << "          Tanggal : " << tglStr << " |\n"
         << "+------------------------------------------------------+\n";

    for (int i = 0; i < jumlahItem; ++i) {
        const Sparepart& sp = daftar[keranjang[i].indeksSparepart];
        cout << "| " << potongTeks(sp.kode, 8) << " | " << potongTeks(sp.nama, 21) << "\n"
             << "|   " << keranjang[i].qty << " x " << fixed << setprecision(0) << sp.harga.jual
             << " = Rp " << keranjang[i].subtotal
             << " (Garansi: " << sp.harga.garansiHari << " hr)\n";
    }

    cout << "+------------------------------------------------------+\n"
         << "| TOTAL      : Rp " << fixed << setprecision(0) << grandTotal << "\n"
         << "| TUNAI      : Rp " << fixed << setprecision(0) << bayar << "\n"
         << "| KEMBALI    : Rp " << fixed << setprecision(0) << kembalian << "\n"
         << "+======================================================+\n"
         << "|       Terima kasih telah berbelanja di RNLD          |\n"
         << "+======================================================+\n"
         << "  Tekan [Enter] untuk kembali ke menu utama...";
    cin.get();
}

void dummyTransaksi(TransaksiPenjualan riwayat[], int kapasitas, int& jumlahTrx) {
    Tanggal hariIni = tanggalHariIni();

    TransaksiPenjualan dummyTrx[] = {
        {"LC-IP13", "LCD iPhone 13 OLED"     , 2, 950000.0, 2 * 950000.0, hariIni},
        {"BT-SA54", "BT Original Samsung A54", 1, 230000.0, 1 * 230000.0, hariIni},
        {"FC-RM12", "Flex Charge RM Note 12" , 3,  65000.0, 3 *  65000.0, hariIni},
        {"BC-OPR8", "Backdoor Oppo Reno 8T"  , 2,  95000.0, 2 *  95000.0, hariIni},
        {"BT-IP12", "BT High Cap iPhone 12"  , 2, 275000.0, 2 * 275000.0, hariIni}
    };

    const int JUMLAH_DUMMY = sizeof(dummyTrx) / sizeof(dummyTrx[0]);
    jumlahTrx = 0;

    for (int i = 0; i < JUMLAH_DUMMY && jumlahTrx < kapasitas; ++i) {
        riwayat[jumlahTrx] = dummyTrx[i];
        ++jumlahTrx;
    }
}

void statistikLaporanHarian(const TransaksiPenjualan riwayat[], int jumlahTrx) {
    bersihkanLayar();
    Tanggal hariIni = tanggalHariIni();

    string tglStr = (hariIni.hari < 10 ? "0" : "") + to_string(hariIni.hari) + "-" +
                    (hariIni.bulan < 10 ? "0" : "") + to_string(hariIni.bulan) + "-" +
                    to_string(hariIni.tahun);

    cout << "+=======================================================================================+\n"
         << "|                 STATISTIK LAPORAN HARIAN - RNLD SPAREPART (" << tglStr << ")                |\n"
         << "+=======================================================================================+\n";

    int jumlahTrxHariIni = 0;
    long long totalUnitTerjual = 0;
    double totalOmzet = 0.0;
    double transaksiTerbesar = 0.0;
    string kodeTerlaris = "-";
    int qtyTerlaris = 0;

    // Rekap per kode sparepart untuk hari ini (maksimal sesuai jumlahTrx)
    string kodeRekap[MAX_TRANSAKSI];
    string namaRekap[MAX_TRANSAKSI];
    int qtyRekap[MAX_TRANSAKSI] = {0};
    double omzetRekap[MAX_TRANSAKSI] = {0.0};
    int jumlahRekap = 0;

    for (int i = 0; i < jumlahTrx; ++i) {
        const TransaksiPenjualan& trx = riwayat[i];
        bool samaTanggal = (trx.tanggal.hari == hariIni.hari) &&
                           (trx.tanggal.bulan == hariIni.bulan) &&
                           (trx.tanggal.tahun == hariIni.tahun);

        if (!samaTanggal) continue;

        ++jumlahTrxHariIni;
        totalUnitTerjual += trx.jumlah;
        totalOmzet += trx.total;
        if (trx.total > transaksiTerbesar) {
            transaksiTerbesar = trx.total;
        }

        int idxRekap = -1;
        for (int r = 0; r < jumlahRekap; ++r) {
            if (keHurufKecil(kodeRekap[r]) == keHurufKecil(trx.kodeSparepart)) {
                idxRekap = r;
                break;
            }
        }

        if (idxRekap == -1 && jumlahRekap < MAX_TRANSAKSI) {
            kodeRekap[jumlahRekap] = trx.kodeSparepart;
            namaRekap[jumlahRekap] = trx.namaSparepart;
            qtyRekap[jumlahRekap] = trx.jumlah;
            omzetRekap[jumlahRekap] = trx.total;
            ++jumlahRekap;
        } else if (idxRekap != -1) {
            qtyRekap[idxRekap] += trx.jumlah;
            omzetRekap[idxRekap] += trx.total;
        }
    }

    for (int r = 0; r < jumlahRekap; ++r) {
        if (qtyRekap[r] > qtyTerlaris) {
            qtyTerlaris = qtyRekap[r];
            kodeTerlaris = kodeRekap[r];
        }
    }

    if (jumlahTrxHariIni == 0) {
        cout << "| [!] Belum ada transaksi penjualan pada tanggal " << tglStr << ".                         |\n"
             << "+=======================================================================================+\n"
             << "  Tekan [Enter] untuk kembali ke menu utama...";
        cin.get();
        return;
    }

    double rataRataPerBaris = totalOmzet / jumlahTrxHariIni;

    cout << "| Total Baris Transaksi Hari Ini : " << left << setw(51) << jumlahTrxHariIni << "  |\n"
         << "| Total Unit Sparepart Terjual   : " << left << setw(51) << totalUnitTerjual << "  |\n"
         << "| Total Omzet Hari Ini           : Rp " << left << setw(48) << fixed << setprecision(0) << totalOmzet << "  |\n"
         << "| Rata-rata Nilai / Baris Trx    : Rp " << left << setw(48) << fixed << setprecision(0) << rataRataPerBaris << "  |\n"
         << "| Nilai Baris Tertinggi          : Rp " << left << setw(48) << fixed << setprecision(0) << transaksiTerbesar << "  |\n"
         << "| Item Terlaris (Qty)            : " << left << setw(51) << (kodeTerlaris + " (" + to_string(qtyTerlaris) + " unit)") << "  |\n"
         << "+---------------------------------------------------------------------------------------+\n"
         << "| " << left << setw(12) << "Kode"
         << "| " << left << setw(34) << "Nama Sparepart"
         << "| " << right << setw(8) << "Qty"
         << " | " << right << setw(24) << "Subtotal Omzet" << " |\n"
         << "+---------------------------------------------------------------------------------------+\n";

    for (int r = 0; r < jumlahRekap; ++r) {
        cout << "| " << left << setw(12) << potongTeks(kodeRekap[r], 12)
             << "| " << left << setw(34) << potongTeks(namaRekap[r], 34)
             << "| " << right << setw(8) << qtyRekap[r]
             << " | Rp " << right << setw(21) << fixed << setprecision(0) << omzetRekap[r] << " |\n";
    }

    cout << "+========================================================================================\n"
         << "| " << left << setw(48) << "TOTAL OMZET HARIAN" << "| " << right << setw(8) << totalUnitTerjual
         << " | Rp " << right << setw(21) << fixed << setprecision(0) << totalOmzet << " |\n"
         << "+=======================================================================================+\n"
         << "  Tekan [Enter] untuk kembali ke menu utama...";
    cin.get();
}

void exportLaporan(const Sparepart daftar[], int jumlahData, const TransaksiPenjualan riwayat[], int jumlahTrx) {
    bersihkanLayar();

    cout << "+======================================================+\n"
         << "|          EXPORT LAPORAN - RNLD SPAREPART             |\n"
         << "+======================================================+\n"
         << "| [1] Export Laporan Lengkap (.txt)                    |\n"
         << "| [2] Export CSV Stok & Penjualan (.csv)               |\n"
         << "+======================================================+\n";

    int mode = bacaAngkaAman<int>("| ==> Pilih format (1/2)", 1, 2);
    Tanggal tgl = tanggalHariIni();
    string stamp = to_string(tgl.tahun) +
                   (tgl.bulan < 10 ? "0" : "") + to_string(tgl.bulan) +
                   (tgl.hari < 10 ? "0" : "") + to_string(tgl.hari);

    if (mode == 1) {
        string namaFile = "laporan_rnld_" + stamp + ".txt";
        ofstream out(namaFile);

        if (!out.is_open()) {
            cout << "| [!] Gagal membuat file '" << namaFile << "'.        |\n"
                 << "+======================================================+\n"
                 << "  Tekan [Enter] untuk kembali ke menu utama...";
            cin.get();
            return;
        }

        out << "====================================================================\n";
        out << "          RNLD SERVICE AND SPAREPART - LAPORAN STOK & PENJUALAN    \n";
        out << "          Tanggal Cetak : "
            << (tgl.hari < 10 ? "0" : "") << tgl.hari << "-"
            << (tgl.bulan < 10 ? "0" : "") << tgl.bulan << "-"
            << tgl.tahun << "\n";
        out << "====================================================================\n\n";

        out << "[DATA STOK SPAREPART] (" << jumlahData << " item)\n";
        out << left << setw(10) << "Kode"
            << setw(28) << "Nama Sparepart"
            << setw(12) << "Kategori"
            << right << setw(7) << "Stok"
            << setw(7) << "Min"
            << setw(14) << "Harga Beli"
            << setw(14) << "Harga Jual" << "\n";
        out << "--------------------------------------------------------------------\n";

        double totalNilaiModal = 0.0;
        double totalNilaiJual = 0.0;
        for (int i = 0; i < jumlahData; ++i) {
            const Sparepart& item = daftar[i];
            totalNilaiModal += item.stok * item.harga.modal;
            totalNilaiJual += item.stok * item.harga.jual;

            out << left << setw(10) << potongTeks(item.kode, 9)
                << setw(28) << potongTeks(item.nama, 27)
                << setw(12) << potongTeks(item.kategori, 11)
                << right << setw(7) << item.stok
                << setw(7) << item.stokMinimum
                << setw(14) << fixed << setprecision(0) << item.harga.modal
                << setw(14) << fixed << setprecision(0) << item.harga.jual << "\n";
        }
        out << "--------------------------------------------------------------------\n";
        out << "Total Nilai Stok (Modal) : Rp " << fixed << setprecision(0) << totalNilaiModal << "\n";
        out << "Total Nilai Stok (Jual)  : Rp " << fixed << setprecision(0) << totalNilaiJual << "\n\n";

        out << "[RIWAYAT PENJUALAN] (" << jumlahTrx << " baris)\n";
        out << left << setw(12) << "Tanggal"
            << setw(10) << "Kode"
            << setw(26) << "Nama Sparepart"
            << right << setw(6) << "Qty"
            << setw(13) << "Harga"
            << setw(15) << "Total" << "\n";
        out << "--------------------------------------------------------------------\n";

        double totalOmzet = 0.0;
        for (int i = 0; i < jumlahTrx; ++i) {
            const TransaksiPenjualan& trx = riwayat[i];
            totalOmzet += trx.total;
            string tglTrx = (trx.tanggal.hari < 10 ? "0" : "") + to_string(trx.tanggal.hari) + "-" +
                            (trx.tanggal.bulan < 10 ? "0" : "") + to_string(trx.tanggal.bulan) + "-" +
                            to_string(trx.tanggal.tahun);

            out << left << setw(12) << tglTrx
                << setw(10) << potongTeks(trx.kodeSparepart, 9)
                << setw(26) << potongTeks(trx.namaSparepart, 25)
                << right << setw(6) << trx.jumlah
                << setw(13) << fixed << setprecision(0) << trx.hargaSatuan
                << setw(15) << fixed << setprecision(0) << trx.total << "\n";
        }
        out << "--------------------------------------------------------------------\n";
        out << "Total Omzet Tercatat     : Rp " << fixed << setprecision(0) << totalOmzet << "\n";
        out.close();

        cout << "| [OK] Berhasil export ke '" << namaFile << "'.     |\n";
    } else {
        string fileStok = "stok_rnld_" + stamp + ".csv";
        string fileTrx = "penjualan_rnld_" + stamp + ".csv";

        ofstream outStok(fileStok);
        ofstream outTrx(fileTrx);

        if (!outStok.is_open() || !outTrx.is_open()) {
            cout << "| [!] Gagal membuat salah satu file CSV.               |\n"
                 << "+======================================================+\n"
                 << "  Tekan [Enter] untuk kembali ke menu utama...";
            cin.get();
            return;
        }

        outStok << "Kode,Nama,Kategori,Kompatibilitas,Stok,StokMinimum,HargaModal,HargaJual,GaransiHari\n";
        for (int i = 0; i < jumlahData; ++i) {
            const Sparepart& item = daftar[i];
            outStok << item.kode << ",\"" << item.nama << "\"," << item.kategori
                    << ",\"" << item.kompatibilitas << "\"," << item.stok << ","
                    << item.stokMinimum << "," << fixed << setprecision(0)
                    << item.harga.modal << "," << item.harga.jual << ","
                    << item.harga.garansiHari << "\n";
        }
        outStok.close();

        outTrx << "Tanggal,Kode,Nama,Qty,HargaSatuan,Total\n";
        for (int i = 0; i < jumlahTrx; ++i) {
            const TransaksiPenjualan& trx = riwayat[i];
            string tglTrx = (trx.tanggal.hari < 10 ? "0" : "") + to_string(trx.tanggal.hari) + "-" +
                            (trx.tanggal.bulan < 10 ? "0" : "") + to_string(trx.tanggal.bulan) + "-" +
                            to_string(trx.tanggal.tahun);
            outTrx << tglTrx << "," << trx.kodeSparepart << ",\"" << trx.namaSparepart
                   << "\"," << trx.jumlah << "," << fixed << setprecision(0)
                   << trx.hargaSatuan << "," << trx.total << "\n";
        }
        outTrx.close();

        cout << "| [OK] Export CSV selesai:                             |\n"
             << "|      - " << fileStok << "                           |\n"
             << "|      - " << fileTrx << "                      |\n";
    }

    cout << "+======================================================+\n"
         << "  Tekan [Enter] untuk kembali ke menu utama...";
    cin.get();
}



int main() {
    char pilihan;
    bool keluar = false;
    do {
        bersihkanLayar();
        cout << "+================================================+" << endl;
        cout << "|           RNLD Service and Sparepart           |" << endl;
        cout << "|     Pusat Perbaikan dan Sparepart Handphone    |" << endl;
        cout << "+================================================+" << endl;
        cout << "|                 Manajemen Stok                 |" << endl;
        cout << "|                ----------------                |" << endl;
        cout << "| ==> ( C ). Tambah Item Baru Sparepart          |" << endl;
        cout << "| ==> ( R ). Tampilkan Semua Stok Sparepart      |" << endl;
        cout << "| ==> ( U ). Ubah Item Sparepart                 |" << endl;
        cout << "| ==> ( D ). Hapus Item Sparepart                |" << endl;
        cout << "|                                                |" << endl;
        cout << "| ==> ( S ). Cari Sparepart                      |" << endl;
        cout << "| ==> ( I ). Tambah Stock Sparepart              |" << endl;
        cout << "| ==> ( M ). Statistik Stok Minimum              |" << endl;
        cout << "+------------------------------------------------|" << endl;
        cout << "|               Penjualan Sparepart              |" << endl;
        cout << "|              ---------------------             |" << endl;
        cout << "| ==> ( P ). Transaksi Penjualan                 |" << endl;
        cout << "| ==> ( E ). Export Laporan Penjualan dan Stok   |" << endl;
        cout << "| ==> ( L ). Statistik Laporan Harian            |" << endl;
        cout << "+------------------------------------------------|" << endl;
        cout << "| ==> ( # ). Isi Data Dummy                      |" << endl;
        cout << "| ==> ( Q ). Quit                                |" << endl;
        cout << "+================================================+" << endl;
        cout << "  ==> Masukkan Pilihan Menu : ";
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (static_cast<char>(tolower(static_cast<unsigned char>(pilihan)))) {
            case 'c':  tambahItemBaru(daftarSparepart, MAX_SPAREPART, jumlahData); break;
            case 'r':  tampilkanStok(daftarSparepart, jumlahData); break;
            case 'u':  ubahDeskItem(daftarSparepart, jumlahData); break;
            case 'd':  hapusItem(daftarSparepart, jumlahData); break;
            case 's':  cariSparepart(daftarSparepart, jumlahData); break;
            case 'i':  tambahStok(daftarSparepart, jumlahData); break;
            case 'm':  stokMinimum(daftarSparepart, jumlahData); break;
            case 'p':  transaksiPenjualan(daftarSparepart, jumlahData, riwayatPenjualan, jumlahTransaksi); break;
            case 'e':  exportLaporan(daftarSparepart, jumlahData, riwayatPenjualan, jumlahTransaksi); break;
            case 'l':  statistikLaporanHarian(riwayatPenjualan, jumlahTransaksi); break;
            case '#':  isiDataAwal(daftarSparepart, MAX_SPAREPART, jumlahData); 
                       dummyTransaksi(riwayatPenjualan, MAX_TRANSAKSI, jumlahTransaksi); 
                       break;
            case 'q': {
                bersihkanLayar();
                char yakin;
                cout << "+================================================+\n"
                    << "|       Apakah Anda Yakin keluar? (y/n): ";
                cin >> yakin;
                cout << "+================================================+\n";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (tolower(static_cast<unsigned char>(yakin)) == 'y') {
                    cout << "|          Terimakasih dan Sampai Jumpa          |\n"
                         << "+================================================+\n";
                    keluar = true;
                }
                break;
            }

            default:
                cout << "+================================================+" << endl;
                cout << "|  Input tidak valid, Pastikan Input sesuai Menu |" << endl;
                cout << "+================================================+" << endl;
                cout << "  Tekan [Enter]...";
                cin.get();
                break;

        }
    } while (!keluar);
    
    return 0;
}