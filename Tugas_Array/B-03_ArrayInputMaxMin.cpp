//2510010102 - M. Rizky Rinaldy

/* 
Soal : Buat program yang menerima n bilangan (maksimal 50, dengan validasi), lalu menampilkan nilai
terbesar, nilai terkecil, dan selisih keduanya.
*/

#include <iostream>
using namespace std;
int main() {
    const int MAX = 50;
    int n;
    int data_angka[MAX];
    cout << "+===========================================================+" << endl;
    cout << "|    Program Penentu Selisih Nilai Terbesar dan Terkecil    |" << endl;
    cout << "+===========================================================+" << endl;
    do {
        cout << "| Masukkan Jumlah Bilangan yang akan diinput (1 - "<< MAX <<") : "; cin >> n;
        if (n < 1 || n > MAX) {
            cout << "+===========================================================+" << endl;
            cout << "|    Jumlah Bilangan Tidak Valid, Pilihannya antara 1-50    |" << endl;
            cout << "+===========================================================+" << endl;
        };  
    } while (n < 1 || n > MAX);
    for (int i=0; i<n; i++) {
        cout << "| ==> \tBilangan ke-" << (i+1) << "\t\t:\t";
        cin >> data_angka[i];
    }
    int Bil_Terbesar = data_angka[0];
    int Bil_Terkecil = data_angka[0];
    for (int i=1; i<n; i++) {
        if (data_angka[i] > Bil_Terbesar) {
            Bil_Terbesar = data_angka[i];
        };
        if (data_angka[i] < Bil_Terkecil) {
            Bil_Terkecil = data_angka[i];
        };
    };
    int Selisih = Bil_Terbesar - Bil_Terkecil;
    cout << "+-----------------------------------------------------------+" << endl;
    cout << "| \tBilangan Terbesar\t:\t" << Bil_Terbesar << "\t\t    |" << endl;
    cout << "| \tBilangan Terkecil\t:\t" << Bil_Terkecil << "\t\t    |" << endl;
    cout << "| \tSelisih\t\t\t:\t" << Selisih << "\t\t    |" << endl;
    cout << "+===========================================================+" << endl;
    return 0;
};