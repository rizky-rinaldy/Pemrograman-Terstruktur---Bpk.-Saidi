//2510010102 - M. Rizky Rinaldy

/*
Soal : Sebuah usaha catering di Banjarmasin membutuhkan program kasir untuk menghitung
biaya pesanan nasi kotak. Tarif pada soal ini adalah tarif fiktif.
Daftar paket (gunakan switch-case ):
1. Hemat   Rp20.000
2. Reguler Rp30.000
3. Spesial Rp45.000
4. Premium Rp60.000
*/

#include <iostream>

using namespace std;

int main() {
    int kode_paket, jumlah_porsi;
    char status_pengantaran, status_member;
    long harga_per_porsi, harga_akhir, subtotal, diskon, total_bayar;
    string nama_paket, ket_pengantaran, persentase;

    cout << "+========================================+" << endl;
    cout << "|            RNLD CATERING               |" << endl;
    cout << "|  Menerima Pesanan Hajatan ataupun MBG  |" << endl;
    cout << "+========================================+" << endl;
    cout << "|            DAFTAR PAKET                |" << endl;
    cout << "+----------------------------------------+" << endl;
    cout << "| Kode |  Paket  |Harga Per Porsi (Ambil)|" << endl;
    cout << "+----------------------------------------+" << endl;
    cout << "|  1.  |  HEMAT  |       Rp 20.000       |" << endl;
    cout << "|  2.  | REGULER |       Rp 30.000       |" << endl;
    cout << "|  3.  | SPESIAL |       Rp 45.000       |" << endl;
    cout << "|  4.  | PREMIUM |       Rp 60.000       |" << endl;
    cout << "+----------------------------------------+" << endl;

    cout << "\n ==> Kode Paket        : "; cin >> kode_paket;

    switch (kode_paket) {
        case 1:
            nama_paket = "Hemat"; 
            harga_per_porsi = 20000;
            break;
        case 2:
            nama_paket = "Reguler"; 
            harga_per_porsi = 30000;
            break;
        case 3:
            nama_paket = "Spesial"; 
            harga_per_porsi = 45000;
            break;
        case 4:
            nama_paket = "Premium"; 
            harga_per_porsi = 60000;
            break;
        default:
            cout << "+========================================+" << endl;
            cout << "|          Paket Tidak Tersedia          |" << endl;
            cout << "+========================================+" << endl;
            return 0;
    }

    cout << " ==> Jumlah Porsi      : "; cin >> jumlah_porsi;
    if (jumlah_porsi < 1) {
        cout << "+========================================+" << endl;
        cout << "|       Jumlah Porsi Tidak Valid         |" << endl;
        cout << "+========================================+" << endl;
        return 0;
    }

    cout << " ==> Pengambilan (A/K) : "; cin >> status_pengantaran;
    if (status_pengantaran != 'A' && status_pengantaran != 'a' && 
        status_pengantaran != 'K' && status_pengantaran != 'k') {
        cout << "+========================================+" << endl;
        cout << "|     Cara Pengambilan Tidak Valid       |" << endl;
        cout << "+========================================+" << endl;
        return 0;
    } else {
        if (status_pengantaran == 'K' || status_pengantaran == 'k') {
            ket_pengantaran = "Dikirim";
            harga_akhir = harga_per_porsi + (harga_per_porsi * 10/100);
        } else {
            ket_pengantaran = "Diambil";
            harga_akhir = harga_per_porsi;
        }
    }

    subtotal = harga_akhir * jumlah_porsi;

    cout << " ==> Member      (Y/T) : "; cin >> status_member;
    if (status_member == 'Y' || status_member == 'y') {
        if (jumlah_porsi >= 50) {
            persentase = "15%"; diskon = subtotal * 15/100;
        } else {
            persentase = "10%"; diskon = subtotal * 10/100;
        }
    } else {
        if (jumlah_porsi >= 50) {
            persentase = "05%"; diskon = subtotal * 5/100;
        } else {
            persentase = "00%"; diskon = 0;
        }
    }

    total_bayar = subtotal - diskon;

    cout << "\n+----------------------------------------+" << endl;
    cout << "    Paket              : " << nama_paket << endl;
    cout << "    Pengambilan        : " << ket_pengantaran << endl;
    cout << "    Harga per porsi    : Rp. " << harga_akhir << endl;
    cout << "    Jumlah Porsi       : Rp. " << jumlah_porsi << endl;
    cout << "    Subtotal           : Rp. " << subtotal << endl;
    cout << "    Diskon (" << persentase << ")       : Rp. " << diskon << endl;
    cout << "    Total Bayar        : Rp. " << total_bayar << endl;
    cout << "+----------------------------------------+" << endl;

    return 0;
} 