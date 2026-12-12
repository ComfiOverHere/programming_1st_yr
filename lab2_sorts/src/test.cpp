#include "vec_opers.h"
#include "sorts.h"
#include "times.h"

#include <chrono>
#include <locale> 

int main() {
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

//=====================================================================================================================================

    //2. Создание массива и генерация данных.
    std::vector<int> vec(9);
    get_rand_array(vec);

    std::cout << "Случайный массив: ";
    print_array(vec);
    std::cout << std::endl;

//=====================================================================================================================================
    
    //4. Время нахождения max и min в неотсортированном массиве.
    std::cout << "В неотсортированном массиве:\n";
    max_search_time_unsr(vec);
    min_search_time_unsr(vec);
    std::cout << std::endl;


    //5. Нахождение всех эл-тов среднего значения min/max и их индексов в неотсортированном массиве.
    std::vector<int> indices;
    int median = static_cast<int>((find_max(vec) + find_min(vec)) / 2);
    
    auto t1 = std::chrono::steady_clock::now();

    int count1 = linear_count(vec, median, indices);

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "Линейный подсчёт для неотсортированного массива: " << us << ", ср. зн. = " << median
              << ", кол-во вхождений: " << count1 << ", индексы: ";
    print_array(indices);
    std::cout << std::endl;

//=====================================================================================================================================

    //3. Реализация сортировок.
    sorts_times(vec);

//=====================================================================================================================================

    //сортировка массива для дальнейших заданий
    quicksort(vec, 0, vec.size() - 1);

    std::cout << "\nОтсортированный массив: ";
    print_array(vec);

//=====================================================================================================================================

    //4. Время нахождения max и min в отсортированном массиве.
    std::cout << "\nВ отсортированном массиве:\n";
    max_search_time_sr(vec);
    min_search_time_sr(vec);
    std::cout << std::endl;


    //5. Среднее значение min/max и поиск совпадений и их индексов в отсортированном массиве.
    indices.clear();
    median = static_cast<int>((vec[0] + vec[vec.size() - 1]) / 2);
    
    t1 = std::chrono::steady_clock::now();

    int count2 = linear_count(vec, median, indices);

    t2 = std::chrono::steady_clock::now();
    us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();
    
    std::cout << "Линейный подсчёт для отсортированного массива: " << us << ", ср. зн. = " << median
              << ", кол-во вхождений: " << count2 << ", индексы: ";
    print_array(indices);


    indices.clear();
    indices.shrink_to_fit();
    
    t1 = std::chrono::steady_clock::now();

    int count3 = binary_count(vec, median, indices);

    t2 = std::chrono::steady_clock::now();
    us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();
    
    std::cout << "Бинарный подсчёт для отсортированного массива: " << us << ", ср. зн. = " << median
              << ", кол-во вхождений: " << count3 << ", индексы: ";
    print_array(indices);
    std::cout << std::endl;

//=====================================================================================================================================

    //6. Вхождения less_than(a), more_than(b).
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> d(-99, 99);

    int a = d(gen);
    int b = d(gen);
    int cnt_a = 0;
    int cnt_b = 0;

    std::cout << "a = " << a << ", b = " << b << std::endl;

    t1 = std::chrono::steady_clock::now();

    linear_count_ab(vec, a, b, cnt_a, cnt_b);

    t2 = std::chrono::steady_clock::now();
    us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "Линейный поиск эл. < a и > b: " << cnt_a<< ", " << cnt_b << ", время = " << us << std::endl;

    t1 = std::chrono::steady_clock::now();

    binary_count_ab(vec, a, b, cnt_a, cnt_b);

    t2 = std::chrono::steady_clock::now();
    us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "Бинарный поиск эл. < a и > b: " << cnt_a<< ", " << cnt_b << ", время = " << us << std::endl << std::endl;

//=====================================================================================================================================

    //7. Бинарный и линейный поиски (>:<) для отсортированного массива.
    int num = d(gen);
    int ind;

    t1 = std::chrono::steady_clock::now();

    for (int i = 0; i < REPETITIONS; i++) {
        ind = linear_search(vec, num);
    }

    t2 = std::chrono::steady_clock::now();
    us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "Линейный поиск эл-та " << num << " : индекс = " << ind << ", время = " 
              << us << ", повторения = " << REPETITIONS << std::endl;

    t1 = std::chrono::steady_clock::now();

    for (int i = 0; i < REPETITIONS; i++) {
        ind = binary_search(vec, num);
    }

    t2 = std::chrono::steady_clock::now();
    us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "Бинарный поиск эл-та " << num << " : индекс = " << ind << ", время = "
              << us << ", повторения = " << REPETITIONS << std::endl << std::endl;

//=====================================================================================================================================

    //8. Функция обмена.
    t1 = std::chrono::steady_clock::now();

    for (int i = 0; i < REPETITIONS; i++) {
        my_swap(vec, 2, 7);
    }

    t2 = std::chrono::steady_clock::now();
    us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "Обмен элементов с индексами 2 и 7, время = " << us << ", повторения = " << REPETITIONS << std::endl << std::endl;

//=====================================================================================================================================

    //9. Поменяйте местами первую и вторую половины массива. Если размер нечётный, центральный элемент оставьте на месте.
    //   Выведите количество положительных элементов в первой половине и отрицательных во второй.
    int pos = 0;
    int neg = 0;

    swap_halves(vec, pos, neg);
    
    std::cout << "Меняются местами обе половины массива: ";
    print_array(vec);
    std::cout << "pos_first = " << pos << ", neg_second = " << neg << std::endl << std::endl;

//=====================================================================================================================================

    return 0;
}