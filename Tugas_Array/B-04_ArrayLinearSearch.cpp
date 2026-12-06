//2510010102 - M. Rizky Rinaldy

/* 
Soal : Buat program pencarian: simpan 8 kode barang dalam array, minta pengguna memasukkan
kode yang dicari, lalu tampilkan posisinya (urutan ke-berapa) atau pesan "Kode barang tidak
ditemukan".
*/

#include <iostream>
#include <string>
using namespace std;
int main() {
    const int MAX_KODE = 8;
    string kode_barang[MAX_KODE] = {"0001", "0010", "0011", "0100", "0101", "0110", "0111", "1000"};
    string cari_kode;
    int posisi;
    cout << "+============================================================+" << endl;
    cout << "|     Progran Pencarian Kode Barang dengan Linear Search     |" << endl;
    cout << "+============================================================+" << endl;
    do {
        posisi = -1;
        cout << "| ==> Masukkan Kode Barang yang dicari :\t"; cin >> cari_kode;
        for (int i = 0; i < MAX_KODE; i++) {
            if (kode_barang[i] == cari_kode) {
                posisi = i; break;
            }
        }
        cout << "+------------------------------------------------------------+" << endl;
        if (posisi != -1) {
            cout << "| \tKode \"" << cari_kode << "\" ditemukan pada urutan ke-" << (posisi + 1) << " di Tabel\t\t|" << endl;        
        } else {
            cout << "| \tKode barang tidak ditemukan. Silakan coba lagi.\t\t|" << endl;
        }
        cout << "+------------------------------------------------------------+" << endl;
    } while (posisi == -1);
    cout << "+============================================================+" << endl;
    return 0;
}