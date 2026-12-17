//2510010102 - M. Rizky Rinaldy

/* 
Soal : 5.	Buat program pemeriksa palindrom: kata yang dibaca sama dari depan maupun belakang, 
seperti "katak" atau "kasur rusak" (abaikan spasi). Tampilkan "Palindrom" atau "Bukan palindrom".
*/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main() {
    string teks;
    cout << "+===========================================+" << endl;
    cout << "|      Program Validasi Kata Palindrom      |" << endl;
    cout << "+===========================================+" << endl;
    cout << "| Masukkan kata atau kalimat:               |" << endl;
    cout << "| ==> "; getline(cin, teks);
    cout << "+===========================================+\n" << endl;

    string bersih = "";
    for (int i = 0; i < (int) teks.length(); i++) {
        unsigned char ch = static_cast<unsigned char>(teks[i]);
        if (!isspace(ch)) {
            bersih += static_cast<char>(tolower(ch));
        }
    }

    string balik = "";
    for (int i = (int) bersih.length() - 1; i >= 0; i--) {
        balik += bersih[i];
    }

    if (!bersih.empty() && bersih == balik) {
        cout << "+-------------------------------------------+" << endl;
        cout << "|      Kalimat tersebut adalah Palindrom    |" << endl;
        cout << "+-------------------------------------------+" << endl;

    } else {
        cout << "+-------------------------------------------+" << endl;
        cout << "|      Kalimat tersebut BUKAN Palindrom     |" << endl;
        cout << "+-------------------------------------------+" << endl;
    }

    return 0;
}
