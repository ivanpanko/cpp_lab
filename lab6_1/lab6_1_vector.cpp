/*
Завдання 1 (Лаб 6, варіант 6 — vector):
Дано масив цілих чисел A[n]. Розробити програму, яка обчислює суму елементів 
масиву, якщо він упорядкований за зростанням, або добуток, якщо не упорядкований. 
Масив вважається упорядкованим за зростанням, якщо A[i] <= A[i+1] 
для i = 0, 1, 2, ..., n - 2.
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n{};
    cout << "Vvedit kilkist elementiv masyvu n: ";
    cin >> n;

    if (n <= 0) {
        cout << "Pomylka: nekorektne znachennia n!" << endl;
        return 1;
    }

    vector<int> A;
    cout << "Vvedit elementy masyvu:" << endl;
    for (int i = 0; i < n; i++) {
        int val;
        cin >> val;
        A.push_back(val);
    }

    bool isSorted = true;
    for (int i = 0; i < (int)A.size() - 1; i++) {
        if (A[i] > A[i + 1]) {
            isSorted = false;
            break;
        }
    }

    if (isSorted) {
        int sum = 0;
        for (int x : A) {
            sum += x;
        }
        cout << "Masyv uporiadkovanyi. Suma elementiv = " << sum << endl;
    } else {
        long long product = 1;
        for (int x : A) {
            product *= x;
        }
        cout << "Masyv ne uporiadkovanyi. Dobutok elementiv = " << product << endl;
    }

    return 0;
}
