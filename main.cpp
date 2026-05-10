#include <iostream>
#include <cassert>
#include "complex.h"

// TIP 要<b>Run</b>代码，请按 <shortcut actionId="Run"/> 或点击装订区域中的 <icon src="AllIcons.Actions.Execute"/> 图标。
void test_complex() {
    Complex<int> c1(1, 2);
    Complex<int> c2(3, 4);

    // 测试加法
    Complex<int> c3 = c1 + c2;
    assert(c3 == Complex<int>(4, 6));
    assert(c1.add(c2) == Complex<int>(4, 6));

    // 测试减法
    Complex<int> c4 = c2 - c1;
    assert(c4 == Complex<int>(2, 2));
    assert(c2.sub(c1) == Complex<int>(2, 2));

    // 测试复合赋值
    Complex<int> c5(1, 1);
    c5 += c1;
    assert(c5 == Complex<int>(2, 3));
    c5 -= c1;
    assert(c5 == Complex<int>(1, 1));

    // 测试乘法
    Complex<int> c6 = c1 * c2;
    assert(c6 == Complex<int>(-5, 10)); // 1*3 - 2*4 = -5; 1*4 + 2*3 = 10

    Complex<int> c7 = c1;
    c7 *= c2;
    assert(c7 == Complex<int>(-5, 10));

    // 测试浮点数类型
    Complex<float> f1(1.5f, 2.5f);
    Complex<float> f2(1.0f, 1.0f);
    Complex<float> f3 = f1 + f2;
    assert(f3.getReal() == 2.5f && f3.getImaginary() == 3.5f);

    // 测试流输出
    std::cout << "Testing stream output: " << f3 << std::endl;

    // 测试不同类型之间的操作
    Complex<int> c_int(1, 2);
    Complex<double> c_double(2.5, 3.5);
    auto c_mix = c_int + c_double;
    std::cout << "Mixed type addition (int + double): " << c_mix << std::endl;

    // 测试与标量的操作
    Complex<int> c_scalar = c_int + 5;
    std::cout << "Scalar addition (Complex + int): " << c_scalar << std::endl;
    auto c_scalar2 = 4.2 + c_int;
    std::cout << "Scalar addition (double + Complex): " << c_scalar2 << std::endl;

    // 测试类型转换
    int real_part = static_cast<int>(c_int);
    std::cout << "Conversion to int: " << real_part << std::endl;

    std::cout << "All tests passed!" << std::endl;
}

void test_dynamic_array() {
    std::cout << "\n--- Testing Dynamic Array ---" << std::endl;
    // 使用动态内存分配创建对象数组
    Complex<double>* complexArray = new Complex<double>[3];

    complexArray[0] = Complex<double>(1.5, 2.5);
    complexArray[1] = Complex<double>(3.0, 4.0);

    // 重载运算符“+”实现两个类的对象相加
    complexArray[2] = complexArray[0] + complexArray[1];

    for (int i = 0; i < 3; ++i) {
        std::cout << "complexArray[" << i << "] = " << complexArray[i] << std::endl;
    }

    // 释放动态分配的内存
    delete[] complexArray;
    std::cout << "Dynamic array memory freed." << std::endl;
}

int main() {
    test_complex();
    test_dynamic_array();

    Complex<double> d(3.14, -2.71);
    int i = 5;

    std::cout  << d + i << std::endl;
    std::cout  << i + d << std::endl;


    return 0;
    // TIP 请访问 <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a> 查看 CLion 帮助。此外，您还可以从主菜单中选择“帮助 | 学习 IDE 功能”，尝试 CLion 的交互式课次。
}