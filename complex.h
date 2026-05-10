#ifndef COMPLEX_H
#define COMPLEX_H

#include <iostream>
#include <concepts>

// 定义 Number 概念，限定类型为整数或浮点数
template<typename T>
concept Number = std::integral<T> || std::floating_point<T>;

// 复杂类（复数）模板
template<typename T>
requires Number<T>
class Complex {
private:
    T real;
    T imaginary;
public:
    Complex(T r = 0, T i = 0) : real(r), imaginary(i) {}

    // 类型转换到底层类型（返回实部）
    explicit operator T() const {
        return real;
    }

    // 从不同类型的 Complex 对象复制/转换
    template<typename U>
    requires Number<U>
    Complex(const Complex<U>& other) : real(static_cast<T>(other.getReal())), imaginary(static_cast<T>(other.getImaginary())) {}

    T getReal() const { return real; }
    T getImaginary() const { return imaginary; }

    template<typename U>
    requires Number<U>
    auto operator+(const Complex<U>& other) const {
        using CommonType = std::common_type_t<T, U>;
        return Complex<CommonType>(real + other.getReal(), imaginary + other.getImaginary());
    }

    template<typename U>
    requires Number<U>
    auto add(const Complex<U>& other) const {
        return *this + other;
    }

    template<typename U>
    requires Number<U>
    auto operator-(const Complex<U>& other) const {
        using CommonType = std::common_type_t<T, U>;
        return Complex<CommonType>(real - other.getReal(), imaginary - other.getImaginary());
    }

    template<typename U>
    requires Number<U>
    auto sub(const Complex<U>& other) const {
        return *this - other;
    }

    template<typename U>
    requires Number<U>
    Complex& operator+=(const Complex<U>& other) {
        real += other.getReal();
        imaginary += other.getImaginary();
        return *this;
    }

    template<typename U>
    requires Number<U>
    Complex& operator-=(const Complex<U>& other) {
        real -= other.getReal();
        imaginary -= other.getImaginary();
        return *this;
    }

    template<typename U>
    requires Number<U>
    auto operator*(const Complex<U>& other) const {
        using CommonType = std::common_type_t<T, U>;
        return Complex<CommonType>(real * other.getReal() - imaginary * other.getImaginary(),
                       real * other.getImaginary() + imaginary * other.getReal());
    }

    template<typename U>
    requires Number<U>
    Complex& operator*=(const Complex<U>& other) {
        T new_real = real * other.getReal() - imaginary * other.getImaginary();
        imaginary = real * other.getImaginary() + imaginary * other.getReal();
        real = new_real;
        return *this;
    }

    // 支持与标量的操作（虽然可以隐式将标量转换为 Complex，但显式提供运算符重载通常更好）
    template<typename U>
    requires Number<U>
    auto operator+(U scalar) const {
        return *this + Complex<U>(scalar);
    }

    template<typename U>
    requires Number<U>
    auto operator-(U scalar) const {
        return *this - Complex<U>(scalar);
    }

    template<typename U>
    requires Number<U>
    auto operator*(U scalar) const {
        return *this * Complex<U>(scalar);
    }

    template<typename U>
    requires Number<U>
    bool operator==(const Complex<U>& other) const {
        return real == other.getReal() && imaginary == other.getImaginary();
    }

    friend std::ostream& operator<<(std::ostream& os, const Complex& c) {
        os << c.real;
        if (c.imaginary >= 0) os << "+";
        os << c.imaginary << "i";
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Complex& c) {
        is >> c.real >> c.imaginary;
        return is;
    }

    void print() const {
        std::cout << real;
        if (imaginary >= 0) std::cout << "+";
        std::cout << imaginary << "i\n";
    }
};

// 全局运算符重载，以支持 标量 + Complex 等顺序的操作
template<typename U, typename T>
requires Number<U> && Number<T>
auto operator+(U scalar, const Complex<T>& c) {
    using CommonType = std::common_type_t<U, T>;
    return Complex<CommonType>(scalar, 0) + c;
}

template<typename U, typename T>
requires Number<U> && Number<T>
auto operator-(U scalar, const Complex<T>& c) {
    using CommonType = std::common_type_t<U, T>;
    return Complex<CommonType>(scalar, 0) - c;
}

template<typename U, typename T>
requires Number<U> && Number<T>
auto operator*(U scalar, const Complex<T>& c) {
    using CommonType = std::common_type_t<U, T>;
    return Complex<CommonType>(scalar, 0) * c;
}

#endif // COMPLEX_H

