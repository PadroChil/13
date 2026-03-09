#include <iostream>
#include <Windows.h>


class Fraction
{
private:
    int numerator;
    int denominator;

public:

    Fraction(int num = 0, int denom = 1) : numerator(num), denominator(denom) {}

    Fraction(const Fraction& other) : numerator(other.numerator), denominator(other.denominator) {}

    Fraction(Fraction&& other) noexcept : numerator(std::move(other.numerator)), denominator(std::move(other.denominator)) {}

    Fraction& operator=(const Fraction& other)
    {
        if (this != &other)
        {
            numerator = other.numerator;
            denominator = other.denominator;
        }
        return *this;
    }

    Fraction& operator=(Fraction&& other) noexcept
    {
        if (this != &other) 
        {
            numerator = std::move(other.numerator);
            denominator = std::move(other.denominator);
        }
        return *this;
    }

    Fraction operator+(const Fraction& rhs) const
    {
        int newnum = numerator * rhs.denominator + rhs.numerator * denominator;
        int newdenom = denominator * rhs.denominator;
        return Fraction(newnum, newdenom);
    }

    Fraction operator-(const Fraction& rhs) const
    {
        int newnum = numerator * rhs.denominator - rhs.numerator * denominator;
        int newdenom = denominator * rhs.denominator;
        return Fraction(newnum, newdenom);
    }

    Fraction operator*(const Fraction& rhs) const
    {
        return Fraction(numerator * rhs.numerator, denominator * rhs.denominator);
    }

    Fraction operator/(const Fraction& rhs) const
    {
        return Fraction(numerator * rhs.denominator, denominator * rhs.numerator);
    }

    bool operator==(const Fraction& rhs) const
    {
        return (numerator * rhs.denominator == rhs.numerator * denominator);
    }

    bool operator<(const Fraction& rhs) const
    {
        return (numerator * rhs.denominator < rhs.numerator * denominator);
    }

    bool operator>(const Fraction& rhs) const
    {
        return !(*this <= rhs);
    }

    bool operator<=(const Fraction& rhs) const
    {
        return (*this < rhs || *this == rhs);
    }

    bool operator>=(const Fraction& rhs) const
    {
        return (*this > rhs || *this == rhs);
    }

    friend std::istream& operator>>(std::istream& is, Fraction& frac)
    {
        char slash;
        is >> frac.numerator >> slash >> frac.denominator;
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const Fraction& frac)
    {
        os << frac.numerator << "/" << frac.denominator;
        return os;
    }

    void setNumerator(int num)
    {
        numerator = num;
    }

    void setDenominator(int denom)
    {
        if (denom != 0)
        {
            denominator = denom;
        }
        else
        {
            std::cerr << "Ошибка: деление на ноль!\n";
        }
    }

    int getNumerator() const
    {
        return numerator;
    }

    int getDenominator() const
    {
        return denominator;
    }

};

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Fraction frac1, frac2;

    std::cout << "Введите первую дробь (числитель/знаменатель): ";
    std::cin >> frac1;

    std::cout << "Введите вторую дробь (числитель/знаменатель): ";
    std::cin >> frac2;

    Fraction sum = frac1 + frac2;
    Fraction minus = frac1 - frac2;
    Fraction prod = frac1 * frac2;
    Fraction division = frac1 / frac2;



    std::cout << "\nРезультат сложения: " << sum << "\n";
    std::cout << "Результат вычитанния: " << minus << "\n";
    std::cout << "\nРезультат умножения: " << prod << "\n";
    std::cout << "Результат деления: " << division << "\n";

    if (frac1 < frac2)
    {
        std::cout << "Первая дробь меньше второй\n";
    }
    else if (frac1 > frac2)
    {
        std::cout << "Первая дробь больше второй\n";
    }
    else
    {
        std::cout << "Дроби равны\n";
    }

    return 0;
}