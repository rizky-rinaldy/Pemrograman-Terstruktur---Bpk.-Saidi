//2510010102 - M. Rizky Rinaldy

/* 
Soal : Buat program yang menerima 10 bilangan bulat dari pengguna, lalu menampilkan banyaknya
bilangan genap dan bilangan ganjil
*/

#include <iostream>
using namespace std;
int main() {
    const int MAX = 10;
    int Bil_Bulat;
    int Jml_Ganjil = 0;
    int Jml_Genap  = 0;
    cout << "+===========================================================+" << endl;
    cout << "|    Program Menghitung Jumlah Bilangan Ganjil dan Genap    |" << endl;
    cout << "+===========================================================+" << endl;
    cout << "| Masukkan Nilai Bilangan Bulat:\t\t\t    |" << endl;
    cout << "| ==> ";
    for (int i=0; i<MAX; i++) {
        cin >> Bil_Bulat;

        if (Bil_Bulat % 2 == 0) {
            Jml_Genap++;
        } else {
            Jml_Ganjil++;
        };
    };
    cout << "+===========================================================+" << endl;
    cout << "| \tBanyaknya Bilangan Genap\t:\t" << Jml_Genap << "\t    |" << endl;
    cout << "| \tBanyaknya Bilangan Ganjil\t:\t" << Jml_Ganjil << "\t    |" << endl;
    cout << "+===========================================================+" << endl;
    return 0;
}