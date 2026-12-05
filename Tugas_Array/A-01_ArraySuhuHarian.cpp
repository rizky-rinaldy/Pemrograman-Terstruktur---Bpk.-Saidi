//2510010102 - M. Rizky Rinaldy

/* 
Soal: Deklarasikan array berisi suhu harian selama 7 hari: (30, 32, 29, 31, 33, 28, 30).
Tampilkan seluruh suhu beserta nomor harinya (Hari 1 sampai Hari 7), lalu tampilkan suhu rata-
rata.
*/

#include <iostream>

using namespace std;

int main() {
    const int N = 7;
    int suhu_harian[N] = {30, 32, 29, 31, 33, 28, 30};
    int total = 0;

    cout << "+===========================================================+" << endl;
    cout << "|  Berikut Data Suhu Harian dari Hari ke-1 Hingga Hari ke-7 |" << endl;
    cout << "+-----------------------------------------------------------+" << endl;

    for (int i=0; i<N; i++) {
        cout << "| ==> \t\tHari ke-" << i+1 << "\t:\t" << suhu_harian[i] << "°C\t\t<== |" << endl;
        total += suhu_harian[i];
    };

    double suhu_avg = (double) total / N;
    cout << "+-----------------------------------------------------------+" << endl;
    cout << "|   Suhu Rata-rata selama " << N << " hari tersebut adalah " << suhu_avg << "°C  |" << endl;
    cout << "+===========================================================+" << endl;

    return 0;
}