
#pragma once

#include "sorts.h"

#include <iostream>
#include <vector>
#include <random>
#include <string>
#include <sstream>
#include <stdexcept>
#include <utility>

constexpr int N = 100;

//создание случайного вектора длины N = 100
inline void get_rand_array(std::vector<int>& vec) {
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> d(-99, 99);

    vec.clear();
    vec.reserve(N);

    for (int i = 0; i < N; i++) {
        vec.push_back(d(gen));
    }
}


//создание вектора вручную
inline void get_manual_array(std::vector<int>& vec) {
    std::cout << "Введите элементы массива единой строкой через пробел: ";

    std::string str_nums;
    std::getline(std::cin, str_nums);

    vec.clear();

    if (str_nums.empty()) {
        std::cout << "\nОшибка: введена пустая строка.\n";
        return;
    }

    std::istringstream nums(str_nums);
    int x;

    while (nums >> x) {
        vec.push_back(x);
    }

    if (nums.fail() && !nums.eof()) {
        std::cout << "\nОшибка: один из элементов - не целое число.\n"; //при еоф тоже фейл, надо чекать
        vec.clear();
        return;
    }

    if (vec.empty()) {
        std::cout << "\nОшибка: не введено ни одного числа.\n";
    }
}


// Линейный поиск
inline int linear_search(const std::vector<int>& vec, const int target) {
    for (int i = 0; i < static_cast<int>(vec.size()); i++) {
        if (vec[i] == target) {
            return i;
        }
    }

    return -1;
}


// Бинарный поиск (для отсортированного вектора)
inline int binary_search(const std::vector<int>& vec, const int target) {
    int left = 0;
    int right = static_cast<int>(vec.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (vec[mid] == target) {
            return mid;
        } else if (vec[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}


// Линейный подсчёт всех вхождений
inline int linear_count(const std::vector<int>& vec, const int target, std::vector<int>& indices) {
    int cnt = 0;

    for (int i = 0; i < static_cast<int>(vec.size()); i++) {
        if (vec[i] == target) {
            indices.push_back(i);
            cnt++;
        }
    }

    return cnt;
}


// Бинарный подсчёт всех вхождений (для отсортированного вектора)
inline int binary_count(const std::vector<int>& vec, const int target, std::vector<int>& indices) {
    int left = 0;
    int right = static_cast<int>(vec.size()) - 1;
    int first = -1;

    // Поиск первого вхождения
    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (vec[mid] >= target) {
            if (vec[mid] == target) {
                first = mid;
            }

            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    if (first == -1) {
        return 0;
    }

    // Поиск последнего вхождения
    left = first;
    right = static_cast<int>(vec.size()) - 1;
    int last = first;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (vec[mid] <= target) {
            if (vec[mid] == target) {
                last = mid;
            }

            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    // Запись индексов всех вхождений
    for (int i = first; i <= last; i++) {
        indices.push_back(i);
    }

    return last - first + 1;
}


// Линейный подсчёт элементов меньше a и больше b
inline void linear_count_ab(const std::vector<int>& vec, const int a, const int b,int& count_a, int& count_b) {
    count_a = 0;
    count_b = 0;

    for (int i = 0; i < static_cast<int>(vec.size()); i++) {
        if (vec[i] < a) {
            count_a++;
        }

        if (vec[i] > b) {
            count_b++;
        }
    }
}


// Бинарный подсчёт элементов меньше a и больше b
// Вектор должен быть отсортирован
inline void binary_count_ab(const std::vector<int>& vec, const int a, const int b, int& count_a, int& count_b) {
    int size = static_cast<int>(vec.size());

    // Поиск первого элемента >= a
    int left = 0;
    int right = size - 1;
    int first_a = size;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (vec[mid] >= a) {
            first_a = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    count_a = first_a;

    // Поиск первого элемента > b
    left = 0;
    right = size - 1;
    int first_b = size;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (vec[mid] > b) {
            first_b = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    count_b = size - first_b;
}


// Поиск максимального элемента
// Вектор должен быть непустым
inline int find_max(const std::vector<int>& vec) {
    if (vec.empty()) {
        throw std::invalid_argument("Cannot find maximum in an empty vector");
    }

    int max = vec[0];

    for (int i = 1; i < static_cast<int>(vec.size()); i++) {
        if (vec[i] > max) {
            max = vec[i];
        }
    }

    return max;
}


// Поиск минимального элемента
// Вектор должен быть непустым
inline int find_min(const std::vector<int>& vec) {
    if (vec.empty()) {
        throw std::invalid_argument("Cannot find minimum in an empty vector");
    }

    int min = vec[0];

    for (int i = 1; i < static_cast<int>(vec.size()); i++) {
        if (vec[i] < min) {
            min = vec[i];
        }
    }

    return min;
}


inline void print_array(const std::vector<int>& vec) {
    std::cout << "{";

    for (int i = 0; i < static_cast<int>(vec.size()); i++) {
        std::cout << vec[i];

        if (i < static_cast<int>(vec.size()) - 1) {
            std::cout << ", ";
        }
    }

    std::cout << "}\n";
}


//my_swap
inline void my_swap(std::vector<int>& vec, const int ind1, const int ind2) {
    int temp = vec[ind1];
    vec[ind1] = vec[ind2];
    vec[ind2] = temp;
}


//индивидуальное задание
inline void swap_halves(std::vector<int>& vec, int& pos, int& neg) {
    int size = static_cast<int>(vec.size());
    int mid = size / 2;

    pos = 0;
    neg = 0;

    int j = mid + size % 2;
    for (int i = 0; i < mid; i++) {
        std::swap(vec[i], vec[j]);
        j++;
    }

    for (int i = 0; i < mid; i++) {
        if (vec[i] > 0) {
            pos++;
        }
    }
    for (int i = size - mid; i < size; i++) {
        if (vec[i] < 0) {
            neg++;
        }
    }
}
