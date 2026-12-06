//2510010102 - M. Rizky Rinaldy

/* 
Soal : Kembangkan studi kasus rekap nilai: 
tambahkan nilai huruf A–E untuk setiap mahasiswa (aturan konversi dari pertemuan 5), 
lalu tampilkan jumlah mahasiswa untuk setiap nilai huruf..
*/

// Rekap Nilai Mahasiswa V1
/*
#include <iostream>
#include <string>
using namespace std;

int main() {
    const int MAKS = 30;
    string nama[MAKS];
    int nilai[MAKS];
    int n, total = 0, lulus = 0;

    cout << "Jumlah mahasiswa (1-" << MAKS << "): ";
    cin >> n;
    if (n < 1 || n > MAKS) {
        cout << "Jumlah mahasiswa tidak valid" << endl;
        return 0;
    }
    for (int i = 0; i < n; i++) {
        cout << "\nMahasiswa ke-" << i + 1 << endl;
        cout << " Nama : ";
        cin.ignore();
        getline(cin, nama[i]);
        do {
            cout << " Nilai: ";
            cin >> nilai[i];
        } while (nilai[i] < 0 || nilai[i] > 100);
        total += nilai[i];
    }

    int iMaks = 0;
    for (int i = 1; i < n; i++) {
        if (nilai[i] > nilai[iMaks]) {
            iMaks = i;
        }
    }

    cout << "\n------ REKAP NILAI ------" << endl;
    for (int i = 0; i < n; i++) {
        string ket;
        if (nilai[i] >= 60) {
            ket = "LULUS";
            lulus++;
        } else {
            ket = "TIDAK LULUS";
        }
        cout << i + 1 << ". " << nama[i] << " - " << nilai[i] << " - " << ket << endl;
    }
    cout << "Rata-rata kelas : " << (double) total / n << endl;
    cout << "Nilai tertinggi : " << nilai[iMaks] << " (" << nama[iMaks] << ")" << endl;
    cout << "Jumlah lulus    : " << lulus << " dari " << n << endl;
    return 0;
}
*/

// Rekap Nilai Mahasiswa V2

#include <iostream>
#include <string>

using namespace std;
int main() {
    const int MAKS = 30;
    string nama[MAKS];
    int nilai[MAKS];
    char huruf[MAKS];
    int n, total = 0, lulus = 0;
    int Banyak_A = 0, Banyak_B = 0, Banyak_C = 0, Banyak_D = 0, Banyak_E = 0;

    cout << "+===========================================+" << endl;
    cout << "|          Input Nilai Mahasiswa            |" << endl;
    cout << "+===========================================+" << endl;
    cout << "| ==> Masukkan Jumlah mahasiswa (1-" << MAKS << "): "; cin >> n;
    if (n < 1 || n > MAKS) {
        cout << "+===========================================+" << endl;
        cout << "| Jumlah mahasiswa tidak valid Maksimal " << MAKS << "  |" << endl;
        cout << "+===========================================+" << endl;
        return 0;
    }
    for (int i = 0; i < n; i++) {
        cout << "+-------------------------------------------+" << endl;
        cout << "| Mahasiswa ke-" << i + 1 << endl;
        cout << "| ==> Nama \t:\t";
        cin.ignore(); getline(cin, nama[i]);
        do {
            cout << "| ==> Nilai\t:\t"; cin >> nilai[i];
            cout << "+-------------------------------------------+" << endl;
        } while (nilai[i] < 0 || nilai[i] > 100);
        total += nilai[i];

        if ((nilai[i] >= 80) && (nilai[i] <= 100)) {
            huruf[i] = 'A';
            Banyak_A++;
        } else if (nilai[i] >= 70) {
            huruf[i] = 'B';
            Banyak_B++;
        } else if (nilai[i] >= 60) {
            huruf[i] = 'C';
            Banyak_C++;
        } else if (nilai[i] >= 50) {
            huruf[i] = 'D';
            Banyak_D++;
        } else {
            huruf[i] = 'E';
            Banyak_E++;
        }
    }

    int iMaks = 0;
    for (int i = 1; i < n; i++) {
        if (nilai[i] > nilai[iMaks]) {
            iMaks = i;
        }
    }

    cout << "+===========================================+" << endl;
    cout << "|          Rekap Nilai Mahasiswa            |" << endl;
    cout << "+===========================================+" << endl;
    for (int i = 0; i < n; i++) {
        string ket;
        if (nilai[i] >= 60) {
            ket = "LULUS";
            lulus++;
        } else {
            ket = "TIDAK LULUS";
        }
        cout << "| " << i + 1 << ". " << nama[i] << " \t- " << nilai[i] << " \t- " << ket << endl;
    }
    cout << "+-------------------------------------------+" << endl;
    cout << "| \tRata-rata kelas   :   " << (double) total / n << endl;
    cout << "+-------------------------------------------+" << endl;
    cout << "| \tNilai tertinggi   :   " << nilai[iMaks] << " (" << nama[iMaks] << ")" << endl;
    cout << "+-------------------------------------------+" << endl;
    cout << "| \tJumlah lulus      :   " << lulus << " dari " << n << endl;
    cout << "+-------------------------------------------+" << endl;
    cout << "| Mahasiswa Dengan Nilai A : " << Banyak_A << "\tMahasiswa   |" << endl;
    cout << "| Mahasiswa Dengan Nilai B : " << Banyak_B << "\tMahasiswa   |" << endl;
    cout << "| Mahasiswa Dengan Nilai C : " << Banyak_C << "\tMahasiswa   |" << endl;
    cout << "| Mahasiswa Dengan Nilai D : " << Banyak_D << "\tMahasiswa   |" << endl;
    cout << "| Mahasiswa Dengan Nilai E : " << Banyak_E << "\tMahasiswa   |" << endl;
    cout << "+-------------------------------------------+" << endl;

    return 0;
}