#include <cassert>
#include <iostream>
#include <sstream>
#include "extended_array.h"

template <typename TestFunc>
void RunOneTest(TestFunc tfunc, const std::string& test_name) {
    try
    {
        tfunc();
        std::cerr << test_name << " OK" << std::endl;
    }
    catch (std::runtime_error& e)
    {
        std::cerr << test_name << " FAIL: " << e.what() << std::endl;
    }
    catch (std::invalid_argument e)
    {
        std::cerr << test_name << " FAIL: " << e.what() << std::endl;
    }
    catch (std::bad_typeid& e)
    {
        std::cerr << test_name << " FAIL: " << "Bad type, must be int or bool" << std::endl;
    }
    catch (std::logic_error e)
    {
        std::cerr << test_name << " FAIL: " << e.what() << std::endl;
    }
}

template <typename T, typename U>
void AssertEq(const T& valueA, const U& valueB) {
    if (valueA != valueB) {
        std::stringstream err;
        err << "Assertion failed: " << valueA << " != " << valueB;
        throw std::runtime_error(err.str());
    }
}

void test_mean_empty() {
    ExtArray<int> v1{};
    AssertEq(v1.mean(), 0);
}
void test_median_empty() {
    ExtArray<double> v2{};
    AssertEq(v2.median(), 0);
}
void test_mode_empty() {
    ExtArray<int> v1{};
    assert(v1.mode() == std::pair(0, 0));
}

void test_mean_with_incorrect_param() {
    ExtArray<int> v1{ 4, 2, 7, 3, -5, 0, -3, 1 };
    AssertEq(v1.mean(4, 0), 5.0);
}

void test_mean_with_correct_param() {
    ExtArray<int> v1{ 4, 2, 7, 3, -5, 0, -3, 1 };
    AssertEq(v1.mean(2, 3), 5.0);
}

void test_checkSum_incorrect_type() {
    ExtArray<double> v2{};
    AssertEq(v2.checkSum(), 0);
}

void test_checkSum_correct_type() {
    ExtArray<int> v1{};
    AssertEq(v1.checkSum(), 0);
}

void test_checkSum_incorrect_values() {
    ExtArray<int> v1{ 4, 2, 7, 3, -5, 0, -3, 1 };
    AssertEq(v1.checkSum(), 0);
}

void test_checkSum_incorrect() {
    ExtArray<int> v1{ 1, 0, 0, 1, 1, 0 };
    AssertEq(v1.checkSum(), 6);
}

void test_checkSum() {
    ExtArray<int> v1{ 1, 0, 0, 1, 1, 0 };
    AssertEq(v1.checkSum(), 3);
}

void RunAllTests() {
    //Проверка корректности методов если массив пуст
    RunOneTest(test_mean_empty, "1.1 test_mean_empty");
    RunOneTest(test_median_empty, "1.2 test_median_empty");
    RunOneTest(test_mode_empty, "1.3 test_mode_empty");

    //Проверка работы метода с заданными диапазонами
    RunOneTest(test_mean_with_incorrect_param, "2.1 test_mean_with_incorrect_param");
    RunOneTest(test_mean_with_correct_param, "2.2 test_mean_with_correct_param");

    //Проверка типа массива
    RunOneTest(test_checkSum_incorrect_type, "3.1 test_checkSum_incorrect_type");
    RunOneTest(test_checkSum_correct_type, "3.2 test_checkSum_correct_type");
    //Проверка содержимого массива
    RunOneTest(test_checkSum_incorrect_values, "3.3 test_checkSum_incorrect_values");
    //Проверка правильности результата
    RunOneTest(test_checkSum_incorrect, "3.4 test_checkSum_incorrect");
    RunOneTest(test_checkSum, "3.5 test_checkSum");
}

