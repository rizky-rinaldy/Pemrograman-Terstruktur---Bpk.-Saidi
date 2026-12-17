//2510010102 - M. Rizky Rinaldy

/* 
Soal : 4.	Minta pengguna memasukkan nama lengkap. 
Tampilkan nama dalam huruf besar, banyaknya karakter tanpa spasi, 
dan inisial seluruh kata (contoh: "Muhammad Arsyad Al Banjari" → "MAAB").
*/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main() {
    string nama;

    cout << "+===========================================+" << endl;
    cout << "|        Program Bedah Statistika Kata      |" << endl;
    cout << "+===========================================+" << endl;
    cout << "| ==> Masukkan nama lengkap: ";
    getline(cin, nama);

    string kapital = nama;
    string inisial = "";
    int jumlahTanpaSpasi = 0;
    for (int i = 0; i < (int) nama.length(); i++) {
        unsigned char ch = static_cast<unsigned char>(nama[i]);
        kapital[i] = static_cast<char>(toupper(ch));

        if (!isspace(ch)) {
            jumlahTanpaSpasi++;
            if (i == 0 || isspace(static_cast<unsigned char>(nama[i - 1]))) {
                inisial += static_cast<char>(toupper(ch));
            }
        }
    }
        
    cout << "+-------------------------------------------+" << endl;
    cout << "| Nama huruf besar       : " << kapital << "  |" << endl;
    cout << "| Karakter tanpa spasi   : " << jumlahTanpaSpasi << "\t\t    |" << endl;
    cout << "| Inisial seluruh kata   : " << inisial << "\t\t    |" << endl;
    cout << "+===========================================+" << endl;

    return 0;
}

