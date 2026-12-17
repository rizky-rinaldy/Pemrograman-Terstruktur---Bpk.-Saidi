//2510010102 - M. Rizky Rinaldy

/* 
Soal : 3.	Buat program penjumlahan dua matriks 2 × 2 dari masukan pengguna, 
lalu tampilkan matriks hasil dan transpose dari matriks hasil tersebut.
*/

#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    const int N = 2;
    int A[N][N], B[N][N], C[N][N], T[N][N];

    cout << "+===========================================+" << endl;
    cout << "|      Penjumlahan dan Transpose Matrix     |" << endl;
    cout << "+===========================================+" << endl;
    cout << "| Masukkan elemen Matriks A (2x2):\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << "| ==> A\t[" << i << "][" << j << "] :\t ";
            cin >> A[i][j];
        }
    }
        
    cout << "|  "<< endl;
    cout << "| Masukkan elemen Matriks B (2x2):\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << "| ==> B\t[" << i << "][" << j << "] :\t ";
            cin >> B[i][j];
        }
    }

    cout << "+===========================================+" << endl;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            C[i][j] = A[i][j] + B[i][j];
            T[j][i] = C[i][j];
        }
    }

    cout << "\n+-------------------------------------------+" << endl;
    cout << "|            Matriks Hasil (A + B)          |" << endl;
    cout << "+-------------------------------------------+" << endl;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << setw(15) << C[i][j];
        }
        cout << endl;
    }
    cout << "+-------------------------------------------+" << endl;


    cout << "\n+-------------------------------------------+" << endl;
    cout << "|           Transpose dari (A + B)          |" << endl;
    cout << "+-------------------------------------------+" << endl;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << setw(15) << T[i][j];
        }
        cout << endl;
    }
    cout << "+-------------------------------------------+" << endl;


    return 0;
}
