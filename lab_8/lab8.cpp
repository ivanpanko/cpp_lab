/*
Завдання (Лаб 8, варіант 6):
Розробити програму мовою C++ для наближеного обчислення суми трьох визначених інтегралів:
S = \int_{0}^{1} (x^3 + 1) dx + \int_{0}^{\pi/4} cos(2x) dx + \int_{0}^{3} (1 / (x + 2)) dx.
Для обчислення кожного інтеграла використати універсальну функцію integrate, яка реалізує
метод правих прямокутників через вказівник на функцію, при n = 1000.
*/

#include <iostream>
#include <cmath>

using namespace std;

double integrate(double (*f)(double), double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0.0;

    for (int i = 1; i <= n; i++) {
        double x = a + i * h;
        sum += f(x);
    }

    return h * sum;
}

double f1(double x) {
    return x * x * x + 1;
}

double f2(double x) {
    return cos(2 * x);
}

double f3(double x) {
    return 1.0 / (x + 2);
}

int main() {
    int n = 1000;
    double pi = 3.141592653589793;

    double I1 = integrate(f1, 0, 1, n);
    double I2 = integrate(f2, 0, pi / 4.0, n);
    double I3 = integrate(f3, 0, 3, n);

    double S = I1 + I2 + I3;

    cout << "I1 = " << I1 << endl;
    cout << "I2 = " << I2 << endl;
    cout << "I3 = " << I3 << endl;
    cout << "S  = " << S << endl;

    return 0;
}
