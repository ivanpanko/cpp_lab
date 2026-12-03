/*
Завдання 2 (Лаб 7, варіант 6):
Використовуючи підпрограму визначення перпендикулярності двох прямих на 
площині, визначити, скільки взаємно перпендикулярних пар прямих є серед 
вказаних n прямих: A_i*x + B_i*y + C_i = 0, i = 1, 2, ..., n.
*/

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

bool arePerpendicular(double A1, double B1, double A2, double B2) {
    bool isLine1Valid = (fabs(A1) > 1e-9 || fabs(B1) > 1e-9);
    bool isLine2Valid = (fabs(A2) > 1e-9 || fabs(B2) > 1e-9);
    if (!isLine1Valid || !isLine2Valid) {
        return false;
    }
    return fabs(A1 * A2 + B1 * B2) < 1e-9;
}

int main() {
    int n{};
    cout << "Vvedit kilkist priamykh n: ";
    cin >> n;

    if (n < 2) {
        cout << "Pomylka: dlia utvorennia pary potribno shchonaimenshe 2 priami." << endl;
        return 1;
    }

    vector<double> A(n), B(n), C(n);

    for (int i = 0; i < n; i++) {
        cout << "Vvedit koefitsiienty A, B, C dlia priamoi " << i + 1 << ": ";
        cin >> A[i] >> B[i] >> C[i];
    }

    int count = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arePerpendicular(A[i], B[i], A[j], B[j])) {
                count++;
            }
        }
    }

    cout << "Kilkist vzaiemno perpendykuliarnykh par priamykh = " << count << endl;

    return 0;
}
