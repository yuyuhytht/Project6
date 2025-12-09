#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <algorithm>

class Money {
private:
    unsigned int n_500;
    unsigned int n_200;
    unsigned int n_100;
    unsigned int n_50;
    unsigned int n_10;
    unsigned int n_5;
    unsigned int n_2;
    unsigned int n_1;
    unsigned int n_0_50;
    unsigned int n_0_10;

    long long getTotalCents() const {
        long long totalCents = 0;
        totalCents += (long long)n_500 * 50000;
        totalCents += (long long)n_200 * 20000;
        totalCents += (long long)n_100 * 10000;
        totalCents += (long long)n_50 * 5000;
        totalCents += (long long)n_10 * 1000;
        totalCents += (long long)n_5 * 500;
        totalCents += (long long)n_2 * 200;
        totalCents += (long long)n_1 * 100;
        totalCents += (long long)n_0_50 * 50;
        totalCents += (long long)n_0_10 * 10;
        return totalCents;
    }

    void normalize(long long totalCents) {
        if (totalCents < 0) totalCents = 0;
        n_500 = totalCents / 50000; totalCents %= 50000;
        n_200 = totalCents / 20000; totalCents %= 20000;
        n_100 = totalCents / 10000; totalCents %= 10000;
        n_50 = totalCents / 5000; totalCents %= 5000;
        n_10 = totalCents / 1000; totalCents %= 1000;
        n_5 = totalCents / 500; totalCents %= 500;
        n_2 = totalCents / 200; totalCents %= 200;
        n_1 = totalCents / 100; totalCents %= 100;
        n_0_50 = totalCents / 50; totalCents %= 50;
        n_0_10 = totalCents / 10; totalCents %= 10;
    }

public:
    Money() : n_500(0), n_200(0), n_100(0), n_50(0), n_10(0), n_5(0), n_2(0), n_1(0), n_0_50(0), n_0_10(0) {}

    Money(double amount) : n_500(0), n_200(0), n_100(0), n_50(0), n_10(0), n_5(0), n_2(0), n_1(0), n_0_50(0), n_0_10(0) {
        if (amount >= 0) {
            long long totalCents = (long long)std::round(amount * 100.0);
            normalize(totalCents);
        }
    }

    Money(const Money& other) :
        n_500(other.n_500), n_200(other.n_200), n_100(other.n_100),
        n_50(other.n_50), n_10(other.n_10), n_5(other.n_5),
        n_2(other.n_2), n_1(other.n_1), n_0_50(other.n_0_50),
        n_0_10(other.n_0_10) {
    }

    ~Money() {}

    Money operator+(const Money& other) const {
        long long newCents = getTotalCents() + other.getTotalCents();
        Money result;
        result.normalize(newCents);
        return result;
    }

    Money operator-(const Money& other) const {
        long long newCents = getTotalCents() - other.getTotalCents();
        Money result;
        result.normalize(std::max(0LL, newCents));
        return result;
    }

    Money operator*(double factor) const {
        if (factor < 0) factor = 0;
        long long newCents = (long long)std::round(getTotalCents() * factor);
        Money result;
        result.normalize(newCents);
        return result;
    }

    bool operator<(const Money& other) const {
        return getTotalCents() < other.getTotalCents();
    }


    void Read() {
        double amount;
        bool input_ok = false;
        while (!input_ok) {
            std::cout << "Введіть суму (наприклад, 123.45): ";
            if (std::cin >> amount) {
                if (Init(amount)) {
                    input_ok = true;
                }
                else {
                    std::cout << "Недопустима сума." << std::endl;
                }
            }
            else {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Помилка введення." << std::endl;
            }
        }
    }

    void Display() const {
        std::cout << "Сума: " << std::fixed << std::setprecision(2) << getTotalCents() / 100.0 << " грн" << std::endl;
        std::cout << "Номінали:" << std::endl;
        if (n_500 > 0) std::cout << " 500: " << n_500 << " шт." << std::endl;
        if (n_200 > 0) std::cout << " 200: " << n_200 << " шт." << std::endl;
        if (n_100 > 0) std::cout << " 100: " << n_100 << " шт." << std::endl;
        if (n_50 > 0) std::cout << " 50: " << n_50 << " шт." << std::endl;
        if (n_10 > 0) std::cout << " 10: " << n_10 << " шт." << std::endl;
        if (n_5 > 0) std::cout << " 5: " << n_5 << " шт." << std::endl;
        if (n_2 > 0) std::cout << " 2: " << n_2 << " шт." << std::endl;
        if (n_1 > 0) std::cout << " 1: " << n_1 << " шт." << std::endl;
        if (n_0_50 > 0) std::cout << " 0,50: " << n_0_50 << " шт." << std::endl;
        if (n_0_10 > 0) std::cout << " 0,10: " << n_0_10 << " шт." << std::endl;
    }

    std::string toString() const {
        std::stringstream ss;
        long long totalCents = getTotalCents();
        long long hryvnia = totalCents / 100;
        long long kopecks = totalCents % 100;
        ss << hryvnia << "," << std::setw(2) << std::setfill('0') << kopecks;
        return ss.str();
    }

    bool Init(double amount) {
        if (amount < 0) return false;
        long long totalCents = (long long)std::round(amount * 100.0);
        normalize(totalCents);
        return true;
    }

    double divide(const Money& other) const {
        long long cents1 = getTotalCents();
        long long cents2 = other.getTotalCents();
        if (cents2 == 0) return 0.0;
        return (double)cents1 / cents2;
    }

    Money divide(double divisor) const {
        if (divisor <= 0.0) {
            Money result;
            return result;
        }
        long long newCents = (long long)std::round(getTotalCents() / divisor);
        Money result;
        result.normalize(newCents);
        return result;
    }

    bool equal(const Money& other) const {
        return getTotalCents() == other.getTotalCents();
    }

    bool greater(const Money& other) const {
        return getTotalCents() > other.getTotalCents();
    }
};

int main() {

    Money m1;
    std::cout << "\n--- Введення money 1 ---" << std::endl;
    m1.Read();
    std::cout << "M1: " << m1.toString() << std::endl;

    Money m2;
    std::cout << "\n--- Введення money 2 ---" << std::endl;
    m2.Read();
    std::cout << "M2: " << m2.toString() << std::endl;

    std::cout << "\n--- Додавання (M1 + M2) ---" << std::endl;
    Money sum = m1 + m2;
    std::cout << m1.toString() << " + " << m2.toString() << " = " << sum.toString() << std::endl;

    std::cout << "\n--- Віднімання (M1 - M2) ---" << std::endl;
    Money diff = m1 - m2;
    std::cout << m1.toString() << " - " << m2.toString() << " = " << diff.toString() << std::endl;

    std::cout << "\n--- Mноження (M1 * 1.5) ---" << std::endl;
    double factor = 1.5;
    Money multiplied = m1 * factor;
    std::cout << m1.toString() << " * " << factor << " = " << multiplied.toString() << std::endl;

    std::cout << "\n--- Ділення (M1 / 2.0) (старий метод) ---" << std::endl;
    double divisor = 2.0;
    Money divided_by_scalar = m1.divide(divisor);
    std::cout << m1.toString() << " / " << divisor << " = " << divided_by_scalar.toString() << std::endl;

    std::cout << "\n--- Порівняння (M1 < M2) ---" << std::endl;
    std::cout << "M1 < M2: " << (m1 < m2 ? "True" : "False") << std::endl;
    std::cout << "M1 == M2: " << (m1.equal(m2) ? "True" : "False") << " (старий метод)" << std::endl;

    return 0;
}