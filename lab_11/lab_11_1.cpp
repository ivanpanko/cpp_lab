/*
Завдання 1 (Лаб 11, варіант 6 — Клас TBankomat):
Зберігати кількість банкнот навчального набору номіналів 5, 10, 20, 50, 100, 200 грн.
Визначати мінімальну ненульову й максимальну доступні суми; реалізувати видачу суми 
з урахуванням запасу. Невдала видача не змінює залишки.
*/

#include <array>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

class TBankomat {
private:
    static constexpr size_t NUM_DENOMS = 6;
    static constexpr array<int, NUM_DENOMS> _denominations{5, 10, 20, 50, 100, 200};
    array<int, NUM_DENOMS> _counts{0, 0, 0, 0, 0, 0};

    static void _validateCount(int count) {
        if (count < 0) {
            throw invalid_argument("Kilkist banknot ne mozhe buty vidiemnoiu!");
        }
    }

    static size_t _findDenomIndex(int denom) {
        for (size_t i = 0; i < NUM_DENOMS; ++i) {
            if (_denominations[i] == denom) {
                return i;
            }
        }
        throw invalid_argument("Nepidtrymuvanyi nominal banknoty!");
    }

public:
    TBankomat() = default;

    explicit TBankomat(const array<int, NUM_DENOMS>& initialCounts) {
        for (int c : initialCounts) {
            _validateCount(c);
        }
        _counts = initialCounts;
    }

    int getCount(int denom) const {
        size_t idx = _findDenomIndex(denom);
        return _counts[idx];
    }

    void setCount(int denom, int newCount) {
        size_t idx = _findDenomIndex(denom);
        _validateCount(newCount);
        _counts[idx] = newCount;
    }

    void loadNotes(int denom, int addCount) {
        size_t idx = _findDenomIndex(denom);
        _validateCount(addCount);
        _counts[idx] += addCount;
    }

    int maxAvailableSum() const {
        int total = 0;
        for (size_t i = 0; i < NUM_DENOMS; ++i) {
            total += _denominations[i] * _counts[i];
        }
        return total;
    }

    int minNonZeroSum() const {
        for (size_t i = 0; i < NUM_DENOMS; ++i) {
            if (_counts[i] > 0) {
                return _denominations[i];
            }
        }
        return 0;
    }

    array<int, NUM_DENOMS> withdraw(int amount) {
        if (amount <= 0) {
            throw invalid_argument("Suma vydachi maie buty dodatnoiu!");
        }
        if (amount > maxAvailableSum()) {
            throw runtime_error("Nedostatno koshtiv u bankomati!");
        }

        array<int, NUM_DENOMS> tempCounts = _counts;
        array<int, NUM_DENOMS> dispensed{0, 0, 0, 0, 0, 0};
        int remaining = amount;

        for (int i = static_cast<int>(NUM_DENOMS) - 1; i >= 0; --i) {
            int denom = _denominations[i];
            int needed = remaining / denom;
            int take = (needed < tempCounts[i]) ? needed : tempCounts[i];

            dispensed[i] = take;
            tempCounts[i] -= take;
            remaining -= take * denom;
        }

        if (remaining != 0) {
            throw runtime_error("Nemozhlyvo nabraty vkazanu sumu naiavnymy nominalamy!");
        }

        _counts = tempCounts;
        return dispensed;
    }

    string toString() const {
        ostringstream out;
        out << "TBankomat [";
        for (size_t i = 0; i < NUM_DENOMS; ++i) {
            if (i != 0) out << ", ";
            out << _denominations[i] << "grn: " << _counts[i];
        }
        out << "] | Min = " << minNonZeroSum() << " grn, Max = " << maxAvailableSum() << " grn";
        return out.str();
    }
};

TBankomat inputBankomat() {
    const array<int, 6> denoms{5, 10, 20, 50, 100, 200};
    array<int, 6> counts{};
    for (size_t i = 0; i < denoms.size(); ++i) {
        cout << "Vvedit kilkist kupiur nominalom " << denoms[i] << " grn: ";
        cin >> counts[i];
    }
    return TBankomat{counts};
}

int main() {
    cout << "=== 1. Stvorennia bankomata ta kontrolovanyi dostup ===" << endl;
    TBankomat atm{{2, 3, 1, 2, 1, 2}};
    cout << atm.toString() << endl;

    atm.setCount(5, 0);
    cout << "Pislia setCount(5, 0): " << atm.toString() << endl;

    cout << "\n=== 2. Uspishna vydacha koshtiv ===" << endl;
    auto issued = atm.withdraw(280);
    cout << "Vydano 280 grn (kupiury 5..200): ";
    for (int c : issued) cout << c << " ";
    cout << "\nStan pislia vydachi: " << atm.toString() << endl;

    cout << "\n=== 3. Nevdata vydacha (zalyshky ne zminiuiutsia) ===" << endl;
    try {
        atm.withdraw(25);
    } catch (const exception& ex) {
        cout << "Pomylka vydachi 25 grn: " << ex.what() << endl;
    }
    cout << "Stan pislia nevdaloi vydachi: " << atm.toString() << endl;

    try {
        atm.setCount(100, -5);
    } catch (const invalid_argument& ex) {
        cout << "Pomylka setCount: " << ex.what() << endl;
    }

    return 0;
}
