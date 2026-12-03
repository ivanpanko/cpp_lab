/*
Завдання 3 (Лаб 7, варіант 6):
Нехай x_0 = 0, x_1 = 9, x_i = 2 * x_{i-1} + 3 * x_{i-2}. Визначити x_n.
*/

#include <iostream>

using namespace std;

long long calcX(int n) {
    if (n == 0) {
        return 0;
    }
    if (n == 1) {
        return 9;
    }
    return 2 * calcX(n - 1) + 3 * calcX(n - 2);
}

int main() {
    int n{};
    cout << "Vvedit tsile nevidiemne chyslo n (n >= 0): ";
    cin >> n;

    if (n < 0) {
        cout << "Pomylka: n maie buty bilshe abo dorivniuvaty 0." << endl;
        return 1;
    }

    cout << "x_" << n << " = " << calcX(n) << endl;

    return 0;
}
