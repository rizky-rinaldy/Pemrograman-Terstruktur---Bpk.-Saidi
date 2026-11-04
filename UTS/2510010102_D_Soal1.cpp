//2510010102 - M. Rizky Rinaldy

//Soal: Buatlah program untuk menghitung biaya fotokopi dan penjilidan seorang pelanggan!

#include <iostream>
#include <string>

using namespace std;

int main() {
    string nama_pelanggan;
    string keterangan;
    int jumlah_lembar;
    long biaya_fotocopy;
    long biaya_jilid = 5000;
    long int total_bayar;

    cout << "+========================================+" << endl;
    cout << "|             RNLD PRINTING              |" << endl;
    cout << "|    Melayani Fotokopi dan Penjilidan    |" << endl;
    cout << "+========================================+" << endl;
    cout << "\n   Nama Pelanggan   : ";
    getline(cin, nama_pelanggan);
    cout << "   Jumlah Lembar    : ";
    cin >> jumlah_lembar;

    if (jumlah_lembar < 1) {
        cout << "+========================================+" << endl;
        cout << "|     Error: jumlah lembar minimal 1     |" << endl;
        cout << "+========================================+" << endl;
        cout << "" << endl;
        return 0;
    } else {
        biaya_fotocopy = jumlah_lembar * 300;
        total_bayar    = biaya_fotocopy + biaya_jilid;
        if (jumlah_lembar > 100) {
            keterangan = "Pesanan BESAR, selesai besok";
        } else {
            keterangan = "Pesanan KECIL, bisa ditunggu";
        }
    }

    cout << "\n+----------------------------------------+" << endl;
    cout << "   Biaya Fotocopy   : " << "Rp. " << biaya_fotocopy << endl;
    cout << "   Biaya Jilid      : " << "Rp. " << biaya_jilid << endl;
    cout << "   Total Bayar      : " << "Rp. " << total_bayar << endl;
    cout << "   Keterangan       : " << keterangan << endl;
    cout << "+----------------------------------------+" << endl;


    return 0;
}