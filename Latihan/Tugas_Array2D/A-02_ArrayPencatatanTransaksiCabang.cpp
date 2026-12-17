//2510010102 - M. Rizky Rinaldy

/* 
Soal : 2.	Sebuah toko memiliki 3 cabang dan mencatat penjualan selama 4 bulan. 
Simpan data penjualan dalam array int jual[3][4], 
lalu tampilkan total penjualan setiap cabang dan total penjualan setiap bulan.
*/

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

int main() {
    const int CABANG = 3, BULAN = 4;
    int jual[CABANG][BULAN];
    string namaBulan[BULAN] = {"Bulan 1", "Bulan 2", "Bulan 3", "Bulan 4"};

    cout << "+===========================================+" << endl;
    cout << "|      Input Jumlah Hasil Penjualan         |" << endl;
    cout << "+===========================================+" << endl;
    for (int i = 0; i < CABANG; i++) {
        for (int j = 0; j < BULAN; j++) {
            cout << "| ==> Cabang " << (i + 1) << " - " << namaBulan[j] << "\t: ";
            cin >> jual[i][j];
        }
    }
     cout << "+===========================================+" << endl;

    cout << "+=============================================================== +" << endl;
    cout << "|                       Tabel Penjualan                          |" << endl;
    cout << "+================================================================+" << endl;
    cout << left << setw(12) << "| Cabang";
    for (int j = 0; j < BULAN; j++) {
        cout << right << setw(10) << namaBulan[j];
    }
    cout << setw(14) << "Total Cab |" << endl;
    cout << "+----------------------------------------------------------------+" << endl;


    for (int i = 0; i < CABANG; i++) {
        int totalCabang = 0;
        cout << left << setw(12) << ("| Cabang " + to_string(i + 1));
        for (int j = 0; j < BULAN; j++) {
            cout << right << setw(10) << jual[i][j];
            totalCabang += jual[i][j];
        }
        cout << setw(12) << totalCabang << " |" << endl;
    }

    cout << "+----------------------------------------------------------------+" << endl;
    cout << left << setw(12) << "| Total Bln";
    for (int j = 0; j < BULAN; j++) {
        int totalBulan = 0;
        for (int i = 0; i < CABANG; i++) {
            totalBulan += jual[i][j];
        }
        cout << right << setw(10) << totalBulan;
    }
    cout << endl;

    return 0;
}
