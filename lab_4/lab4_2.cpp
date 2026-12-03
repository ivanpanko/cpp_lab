/*
Завдання 2:
Дано двовимірний масив дійсних чисел A[n][m], n <= 15, m <= 15. Написати програму, 
яка міняє місцями рядки, в яких розміщені мінімальний та максимальний елементи 
масиву. Якщо такі елементи розташовані в одному рядку — виводиться про це повідомлення.
*/

#include <iostream>
using namespace std;

int main() {
    const int MAX_SIZE = 15;
    int n{}, m{};
    double A[MAX_SIZE][MAX_SIZE];

    cout << "Vvedit kilkist riadkiv n (n <= 15): ";
    cin >> n;
    cout << "Vvedit kilkist stovptsiv m (m <= 15): ";
    cin >> m;

    if (n <= 0 || n > MAX_SIZE || m <= 0 || m > MAX_SIZE) {
        cout << "Pomylka: nekorektni rozmiry masyvu!" << endl;
        return 1;
    }

    cout << "Vvedit elementy matrytsi " << n << " x " << m << ":" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> A[i][j];
        }
    }

    int minRow = 0;
    int maxRow = 0;
    double minVal = A[0][0];
    double maxVal = A[0][0];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (A[i][j] < minVal) {
                minVal = A[i][j];
                minRow = i;
            }
            if (A[i][j] > maxVal) {
                maxVal = A[i][j];
                maxRow = i;
            }
        }
    }

    if (minRow == maxRow) {
        cout << "Minimalnyi ta maksymalnyi elementy roztashovani v odnomu riadku (riadok " << minRow + 1 << ")." << endl;
    } else {
        for (int j = 0; j < m; j++) {
            double temp = A[minRow][j];
            A[minRow][j] = A[maxRow][j];
            A[maxRow][j] = temp;
        }

        cout << "Matrytsia pislia obminu riadkiv " << minRow + 1 << " ta " << maxRow + 1 << ":" << endl;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                cout << A[i][j] << "\t";
            }
            cout << endl;
        }
    }

    return 0;
}
