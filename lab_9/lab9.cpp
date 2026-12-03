/*
Завдання (Лаб 9, варіант 6 — Об'єкт «Арифметична прогресія»):
Описати клас із відкритими полями та методами:
- Поля: перший член a1 та різниця d.
- Методи: введення й виведення параметрів; знаходження n-го члена a_n = a_1 + (n - 1)*d 
  та суми перших n членів S_n = n * (2*a_1 + (n - 1)*d) / 2.
Вважати n >= 1; перевіряти допустимість номера до обчислення.
Продемонструвати створення об'єктів, усі методи, копіювання та незалежність копії,
звичайні та граничні випадки.
*/

#include <iostream>

using namespace std;

class ArithmeticProgression {
public:
    double a1{0.0};
    double d{1.0};

    ArithmeticProgression() = default;
    ArithmeticProgression(double a1, double d) : a1{a1}, d{d} {}

    void input() {
        cout << "Vvedit pershyi chlen a1: ";
        cin >> a1;
        cout << "Vvedit riznytsiu prohresii d: ";
        cin >> d;
    }

    void print() const {
        cout << "Aryfmetychna prohresiia: a1 = " << a1 << ", d = " << d << endl;
    }

    double nthTerm(int n) const {
        return a1 + (n - 1) * d;
    }

    double sumFirstN(int n) const {
        return n * (2.0 * a1 + (n - 1) * d) / 2.0;
    }
};

int main() {
    cout << "=== 1. Stvorennia obiektiv ta kopiiuvannia ===" << endl;
    ArithmeticProgression pDefault{};
    cout << "Za zamovchuvanniam -> ";
    pDefault.print();

    ArithmeticProgression p1{2.0, 3.0};
    cout << "Original p1 -> ";
    p1.print();

    ArithmeticProgression pCopy{p1};
    pCopy.a1 = 10.0;
    pCopy.d = -2.0;
    cout << "Kopiia pCopy pislia zminy -> ";
    pCopy.print();
    cout << "Original p1 (ne zminyvsia) -> ";
    p1.print();

    cout << "\n=== 2. Hranychnyi ta zvychainyi vypadky dlia p1 ===" << endl;
    int testN[] = {1, 5, 0, -3};
    for (int n : testN) {
        cout << "Perevirka dlia n = " << n << ": ";
        if (n < 1) {
            cout << "Pomylka: nomer chlena n maie buty >= 1 (rezultat vidsutnii)." << endl;
        } else {
            cout << "a_" << n << " = " << p1.nthTerm(n)
                 << ", S_" << n << " = " << p1.sumFirstN(n) << endl;
        }
    }

    cout << "\n=== 3. Vvedennia danykh korystuvachem ===" << endl;
    ArithmeticProgression pUser{};
    pUser.input();
    pUser.print();

    int n{};
    cout << "Vvedit nomer n (n >= 1): ";
    cin >> n;

    if (n < 1) {
        cout << "Pomylka: nomer chlena n maie buty >= 1 (rezultat vidsutnii)." << endl;
    } else {
        cout << "a_" << n << " = " << pUser.nthTerm(n) << endl;
        cout << "S_" << n << " = " << pUser.sumFirstN(n) << endl;
    }

    return 0;
}
