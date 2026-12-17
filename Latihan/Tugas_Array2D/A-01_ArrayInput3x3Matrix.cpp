//2510010102 - M. Rizky Rinaldy

/* 
Soal : 1.	Buat matriks 3 × 3 dari masukan pengguna, 
lalu tampilkan matriks tersebut beserta jumlah seluruh elemennya 
dan nilai elemen terbesarnya.
*/

#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    const int BARIS = 3, KOLOM = 3;
    int m[BARIS][KOLOM];

    cout << "+===========================================+" << endl;
    cout << "|           Input Nilai Elemen              |" << endl;
    cout << "+===========================================+" << endl;
    for (int i = 0; i < BARIS; i++) {
        for (int j = 0; j < KOLOM; j++) {
            cout << "| Matrix [" << i << "][" << j << "] diisi dengan Nilai:\t ";
            cin >> m[i][j];
        }
    }

    int total = 0;
    int maks = m[0][0];
    cout << "+===========================================+" << endl;
    cout << "|            Tabel Matrix 3x3               |" << endl;
    cout << "+-------------------------------------------+" << endl;
    for (int i = 0; i < BARIS; i++) {
        for (int j = 0; j < KOLOM; j++) {
            cout << setw(11) << m[i][j];
            total += m[i][j];
            if (m[i][j] > maks) {
                maks = m[i][j];
            }
        }
        cout << endl;
    }

    cout << "+-------------------------------------------+" << endl;
    cout << "|   Jumlah seluruh elemen   :\t " << total << "\t    |" << endl;
    cout << "|   Nilai elemen terbesar   :\t " << maks << "\t    |" << endl;
    cout << "+-------------------------------------------+" << endl;

    return 0;
}
