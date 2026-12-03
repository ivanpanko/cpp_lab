/*
Завдання 2 (Лаб 11, варіант 6 — Трикутник за координатами вершин):
Індексований доступ до довжин сторін тільки для читання (operator[]); 
перевірка невиродженості, площа та периметр.
*/

#include <array>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

struct Point {
    double x{0.0};
    double y{0.0};
};

class Triangle {
private:
    array<Point, 3> _vertices{};
    static constexpr double EPS = 1e-9;

    static double _distance(const Point& p1, const Point& p2) {
        double dx = p2.x - p1.x;
        double dy = p2.y - p1.y;
        return sqrt(dx * dx + dy * dy);
    }

    static double _calcArea(const Point& p1, const Point& p2, const Point& p3) {
        return 0.5 * fabs((p2.x - p1.x) * (p3.y - p1.y) - (p3.x - p1.x) * (p2.y - p1.y));
    }

    static void _validateTriangle(const Point& p1, const Point& p2, const Point& p3) {
        if (!isfinite(p1.x) || !isfinite(p1.y) ||
            !isfinite(p2.x) || !isfinite(p2.y) ||
            !isfinite(p3.x) || !isfinite(p3.y)) {
            throw invalid_argument("Koordynaty vershyn maiut buty skinchennymy chyslamy!");
        }
        if (_calcArea(p1, p2, p3) <= EPS) {
            throw invalid_argument("Trykutnyk vyrodzhenyi: vershyny lezhat na odnii priamii!");
        }
    }

public:
    Triangle(Point p1, Point p2, Point p3) {
        _validateTriangle(p1, p2, p3);
        _vertices = {p1, p2, p3};
    }

    Point getVertex(size_t index) const {
        return _vertices.at(index);
    }

    void setVertex(size_t index, Point newPoint) {
        if (index >= 3) {
            throw out_of_range("Indeks vershyny maie buty 0, 1 abo 2!");
        }
        array<Point, 3> temp = _vertices;
        temp[index] = newPoint;
        _validateTriangle(temp[0], temp[1], temp[2]);
        _vertices = temp;
    }

    double operator[](size_t index) const {
        switch (index) {
            case 0: return _distance(_vertices[0], _vertices[1]);
            case 1: return _distance(_vertices[1], _vertices[2]);
            case 2: return _distance(_vertices[2], _vertices[0]);
            default:
                throw out_of_range("Indeks storony trykutnyka maie buty 0, 1 abo 2!");
        }
    }

    bool isNonDegenerate() const {
        return _calcArea(_vertices[0], _vertices[1], _vertices[2]) > EPS;
    }

    double perimeter() const {
        return (*this)[0] + (*this)[1] + (*this)[2];
    }

    double area() const {
        return _calcArea(_vertices[0], _vertices[1], _vertices[2]);
    }

    string toString() const {
        ostringstream out;
        out << "Triangle[A(" << _vertices[0].x << ", " << _vertices[0].y << "), "
            << "B(" << _vertices[1].x << ", " << _vertices[1].y << "), "
            << "C(" << _vertices[2].x << ", " << _vertices[2].y << ")]";
        return out.str();
    }
};

int main() {
    cout << boolalpha;

    cout << "=== 1. Stvorennia trykutnyka ta indeksovanyi dostup do storin ===" << endl;
    Triangle t{{0.0, 0.0}, {3.0, 0.0}, {0.0, 4.0}};
    cout << t.toString() << endl;
    cout << "Nevyrodzhenyi: " << t.isNonDegenerate() << endl;
    cout << "Storona 0 (AB) = " << t[0] << endl;
    cout << "Storona 1 (BC) = " << t[1] << endl;
    cout << "Storona 2 (CA) = " << t[2] << endl;
    cout << "Perymetr = " << t.perimeter() << ", Ploshcha = " << t.area() << endl;

    cout << "\n=== 2. Kontrolovana zmina vershyny ===" << endl;
    t.setVertex(2, {0.0, 8.0});
    cout << "Pislia zminy C(0, 8): " << t.toString() << endl;
    cout << "Nova ploshcha = " << t.area() << endl;

    cout << "\n=== 3. Perevirka pomylok ta vyrodzhenosti ===" << endl;
    try {
        t.setVertex(2, {6.0, 0.0});
    } catch (const invalid_argument& ex) {
        cout << "Pomylka setVertex: " << ex.what() << endl;
    }
    cout << "Stan zberihsia: " << t.toString() << endl;

    try {
        cout << t[3] << endl;
    } catch (const out_of_range& ex) {
        cout << "Pomylka indeksu: " << ex.what() << endl;
    }

    return 0;
}
