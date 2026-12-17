//2510010102 - M. Rizky Rinaldy

/* 
Soal : 6.	Buat permainan tic-tac-toe sederhana untuk dua pemain menggunakan char papan[3][3]. Pemain bergantian memasukkan baris dan kolom, 
program menolak kotak yang sudah terisi, lalu menampilkan pemenang atau hasil seri.
*/

#include <iostream>
using namespace std;

const int UKURAN = 3;

void tampilkanPapan(char papan[UKURAN][UKURAN]) {
    cout << "\n                   0   1   2\n";
    for (int i = 0; i < UKURAN; i++) {
        cout << "                 +---+---+---+\n";
        cout << "               " << i << " |";
        for (int j = 0; j < UKURAN; j++) {
            cout << " " << papan[i][j] << " |";
        }
        cout << endl;
    }
    cout << "                 +---+---+---+\n\n";
}

bool cekMenang(char papan[UKURAN][UKURAN], char pemain) {
    for (int i = 0; i < UKURAN; i++) {
        if (papan[i][0] == pemain && papan[i][1] == pemain && papan[i][2] == pemain) {
            return true;
        }
        if (papan[0][i] == pemain && papan[1][i] == pemain && papan[2][i] == pemain) {
            return true;
        }
    }
    if (papan[0][0] == pemain && papan[1][1] == pemain && papan[2][2] == pemain) {
        return true;
    }
    if (papan[0][2] == pemain && papan[1][1] == pemain && papan[2][0] == pemain) {
        return true;
    }
    return false;
}

int main() {
    char papan[UKURAN][UKURAN];
    for (int i = 0; i < UKURAN; i++) {
        for (int j = 0; j < UKURAN; j++) {
            papan[i][j] = ' ';
        }
    }

    char giliran = 'X';
    int langkah = 0;
    bool adaPemenang = false;

    cout << "+===========================================+" << endl;
    cout << "|        Game Tic Tac Toe Sederhana         |" << endl;
    cout << "+===========================================+" << endl;

    while (langkah < UKURAN * UKURAN && !adaPemenang) {
        tampilkanPapan(papan);
        int baris, kolom;
        cout << " ==> Giliran Pemain " << giliran << endl;
        cout << "     (masukkan baris [0-2] dan kolom [0-2]): ";
        cin >> baris >> kolom;

        if (baris < 0 || baris >= UKURAN || kolom < 0 || kolom >= UKURAN) {
            cout << "+-------------------------------------------+" << endl;
            cout << "|      Indeks di luar batas! Coba lagi      |";
            cout << "+-------------------------------------------+" << endl;
            continue;
        }
        if (papan[baris][kolom] != ' ') {
            cout << "+-------------------------------------------+" << endl;
            cout << "| Kotak [" << baris << "][" << kolom << "] sudah terisi! Pilih kotak kosong |";
            cout << "+-------------------------------------------+" << endl;
            continue;
        }

        papan[baris][kolom] = giliran;
        langkah++;

        if (cekMenang(papan, giliran)) {
            tampilkanPapan(papan);
            cout << "+===========================================+" << endl;
            cout << "|        Pemenangnya adalah Pemain " << giliran << "!       |" << endl;
            cout << "+===========================================+" << endl;

            adaPemenang = true;
        } else {
            giliran = (giliran == 'X') ? 'O' : 'X';
        }
    }

    if (!adaPemenang) {
        tampilkanPapan(papan);
        cout << "+===========================================+" << endl;
        cout << "|           Hasil permainan: Seri!          |" << endl;
        cout << "+===========================================+" << endl;

    }

    return 0;
}
