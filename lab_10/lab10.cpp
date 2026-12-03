/*
Завдання (Лаб 10, варіант 6 — Клас «Коло» — Circle):
Поля: радіус.
Методи та оператори: площа круга, довжина кола, порівняння (==, !=, <, >, <=, >=),
арифметичні оператори (+, -, *), потокове введення-виведення (<<, >>).
Продемонструвати копіювання, звичайні та граничні дані, а також приклад некоректної операції.
*/

#include <cmath>
#include <iostream>
#include <stdexcept>

using namespace std;

class Circle {
private:
    double _radius{1.0};

public:
    explicit Circle(double radius = 1.0) : _radius{radius} {
        if (radius < 0.0) {
            throw invalid_argument("Radius ne mozhe buty vidiemnym!");
        }
    }

    double radius() const {
        return _radius;
    }

    double area() const {
        const double pi = acos(-1.0);
        return pi * _radius * _radius;
    }

    double circumference() const {
        const double pi = acos(-1.0);
        return 2.0 * pi * _radius;
    }

    // Оператори порівняння (методи класу)
    bool operator==(const Circle& other) const {
        return fabs(_radius - other._radius) < 1e-9;
    }

    bool operator!=(const Circle& other) const {
        return !(*this == other);
    }

    bool operator<(const Circle& other) const {
        return _radius < other._radius - 1e-9;
    }

    bool operator>(const Circle& other) const {
        return other < *this;
    }

    bool operator<=(const Circle& other) const {
        return !(*this > other);
    }

    bool operator>=(const Circle& other) const {
        return !(*this < other);
    }

    // Арифметичні оператори (методи класу)
    Circle operator+(const Circle& other) const {
        return Circle{_radius + other._radius};
    }

    Circle operator-(const Circle& other) const {
        if (_radius < other._radius) {
            throw invalid_argument("Pomylka vidnimannia: radius zmenshuvanoho menshyi za vidiemnyk!");
        }
        return Circle{_radius - other._radius};
    }

    Circle operator*(double k) const {
        if (k < 0.0) {
            throw invalid_argument("Pomylka mnozhennia: koefitsiient k ne mozhe buty vidiemnym!");
        }
        return Circle{_radius * k};
    }

    // Зовнішня дружня функція для комутативного множення k * Circle
    friend Circle operator*(double k, const Circle& c);

    // Потокові оператори (зовнішні дружні функції)
    friend ostream& operator<<(ostream& out, const Circle& c);
    friend istream& operator>>(istream& in, Circle& c);
};

Circle operator*(double k, const Circle& c) {
    return c * k;
}

ostream& operator<<(ostream& out, const Circle& c) {
    return out << "Circle(r = " << c._radius << ")";
}

istream& operator>>(istream& in, Circle& c) {
    double r{};
    if (in >> r) {
        if (r < 0.0) {
            in.setstate(ios::failbit);
        } else {
            c._radius = r;
        }
    }
    return in;
}

int main() {
    cout << boolalpha;

    cout << "=== 1. Zvychaini dani, kopiiuvannia ta metody ===" << endl;
    Circle c1{5.0};
    Circle c2{3.0};
    Circle cCopy{c1};

    cout << "c1 = " << c1 << ", S = " << c1.area() << ", C = " << c1.circumference() << endl;
    cout << "c2 = " << c2 << ", S = " << c2.area() << ", C = " << c2.circumference() << endl;
    cout << "cCopy = " << cCopy << " (c1 == cCopy: " << (c1 == cCopy) << ")" << endl;

    Circle sum = c1 + c2;
    Circle diff = c1 - c2;
    Circle scaledRight = c1 * 2.5;
    Circle scaledLeft = 0.5 * c1;

    cout << "c1 + c2 = " << sum << endl;
    cout << "c1 - c2 = " << diff << endl;
    cout << "c1 * 2.5 = " << scaledRight << endl;
    cout << "0.5 * c1 = " << scaledLeft << endl;

    cout << "Porivniannia: c1 > c2 -> " << (c1 > c2) << ", c1 != c2 -> " << (c1 != c2) << endl;

    cout << "\n=== 2. Hranychni dani (vyrodzhene kolo r = 0) ===" << endl;
    Circle zeroCircle{0.0};
    Circle equalDiff = c1 - c1;
    cout << "zeroCircle = " << zeroCircle << ", S = " << zeroCircle.area() << endl;
    cout << "c1 - c1 = " << equalDiff << " (equalDiff == zeroCircle: " << (equalDiff == zeroCircle) << ")" << endl;

    cout << "\n=== 3. Pryklady nekorektnykh operatsii ===" << endl;
    try {
        Circle badDiff = c2 - c1;
        cout << badDiff << endl;
    } catch (const invalid_argument& ex) {
        cout << "Vynyatok pry c2 - c1: " << ex.what() << endl;
    }

    try {
        Circle badScale = c1 * (-2.0);
        cout << badScale << endl;
    } catch (const invalid_argument& ex) {
        cout << "Vynyatok pry c1 * (-2): " << ex.what() << endl;
    }

    cout << "\n=== 4. Potokove vvedennia ===" << endl;
    Circle userCircle{};
    cout << "Vvedit radius kola (>= 0): ";
    if (cin >> userCircle) {
        cout << "Vy vvely: " << userCircle << ", Ploshcha = " << userCircle.area() << endl;
    } else {
        cout << "Pomylka vvedennia: radius maie buty nevidiemnym chyslom!" << endl;
    }

    return 0;
}
