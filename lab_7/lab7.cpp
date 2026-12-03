/*
Завдання 1 (Лаб 7, варіант 6):
За даними дійсними числами a і b обчислити u = max{f(a), f(b)} - f(3), де:
       | 1 + x/2! + x^2/3! + ... + x^8/8!,  x < 0,
f(x) = | 15 + sqrt(cos^6(x)),               0 <= x <= 5,
       | min{1, 2 * sin(x)},                x > 5.
*/

#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

double f(double x) {
    if (x < 0) {
        double sum = 1.0;
        double x_pow = 1.0;
        double fact = 1.0;
        for (int i = 1; i <= 7; i++) {
            x_pow *= x;
            fact *= (i + 1);
            sum += x_pow / fact;
        }
        return sum;
    } else if (x >= 0 && x <= 5) {
        return 15.0 + sqrt(pow(cos(x), 6));
    } else {
        return min(1.0, 2.0 * sin(x));
    }
}

int main() {
    double a, b;
    cout << "Vvedit diysni chysla a ta b: ";
    cin >> a >> b;

    double fa = f(a);
    double fb = f(b);
    double f3 = f(3.0);

    double u = max(fa, fb) - f3;

    cout << "Rezultat u = " << u << endl;

    return 0;
}
