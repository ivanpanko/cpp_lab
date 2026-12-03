/*
Завдання 1 (варіант 6):
Дано масив цілих чисел A[n], n <= 300. Розробити програму, яка обчислює суму 
елементів масиву, якщо він упорядкований за зростанням, або добуток, якщо не 
упорядкований. Масив вважається упорядкованим за зростанням, якщо A[i] <= A[i+1] 
для i = 0, 1, 2, ..., n - 2.
*/

#include <iostream>
using namespace std;

int main() {
    const int MAX_N = 300;
    int n{};
    int A[MAX_N];

    cout << "Vvedit kilkist elementiv masyvu n (n <= 300): ";
    cin >> n;

    if (n <= 0 || n > MAX_N) {
        cout << "Pomylka: nekorektne znachennia n!" << endl;
        return 1;
    }

    cout << "Vvedit elementy masyvu:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    bool isSorted = true;
    for (int i = 0; i < n - 1; i++) {
        if (A[i] > A[i + 1]) {
            isSorted = false;
            break;
        }
    }

    if (isSorted) {
        int sum = 0;
        for (int i = 0; i < n; i++) {
            sum += A[i];
        }
        cout << "Masyv uporiadkovanyi. Suma elementiv = " << sum << endl;
    } else {
        long long product = 1;
        for (int i = 0; i < n; i++) {
            product *= A[i];
        }
        cout << "Masyv ne uporiadkovanyi. Dobutok elementiv = " << product << endl;
    }

    return 0;
}
