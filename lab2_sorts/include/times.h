#pragma once

#include "sorts.h"
#include "vec_opers.h"

#include <chrono>
#include <iostream>

constexpr int REPETITIONS = 10000;

inline void bubble_time(std::vector<int> vec) {
    auto t1 = std::chrono::steady_clock::now();
    
    bubble_sort(vec);

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "0) Bubble Sort: " << us << std::endl;
}
inline void insertion_time(std::vector<int> vec) {
    auto t1 = std::chrono::steady_clock::now();

    insertion_sort(vec);

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "1) Insertion Sort: " << us << std::endl;
}
inline void selection_time(std::vector<int> vec) {
    auto t1 = std::chrono::steady_clock::now();

    selection_sort(vec);

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "2) Selection Sort: " << us << std::endl;
}
inline void comb_shaker_time(std::vector<int> vec) {
    auto t1 = std::chrono::steady_clock::now();

    comb_shaker_sort(vec);

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "3) Comb Shaker Sort: " << us << std::endl;
}
inline void gnome_time(std::vector<int> vec) {
    auto t1 = std::chrono::steady_clock::now();

    gnome_sort(vec);

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "4) Gnome Sort: " << us << std::endl;
}
inline void pancake_time(std::vector<int> vec) {
    auto t1 = std::chrono::steady_clock::now();

    pancake_sort(vec);

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "5) Pancake Sort: " << us << std::endl;
}
inline void oddEven_time(std::vector<int> vec) {
    auto t1 = std::chrono::steady_clock::now();

    oddEven_sort(vec);

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "6) Odd-even Sort: " << us << std::endl;
}
inline void quicksort_time(std::vector<int> vec) {
    auto t1 = std::chrono::steady_clock::now();

    quicksort(vec, 0, vec.size() - 1);

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "7) Quicksort: " << us << std::endl;
}


inline void sorts_times(std::vector<int> vec) {
    bubble_time(vec);
    insertion_time(vec);
    selection_time(vec);
    comb_shaker_time(vec);
    gnome_time(vec);
    pancake_time(vec);
    oddEven_time(vec);
    quicksort_time(vec);
}


inline void max_search_time_unsr(std::vector<int> vec) {
    int max;
    auto t1 = std::chrono::steady_clock::now();

    for (int i = 0; i < REPETITIONS; i++) {
        max = find_max(vec);
    }

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "Max search: " << us << ", repetitions = " << REPETITIONS << ", max = " << max << std::endl;
}
inline void min_search_time_unsr(std::vector<int> vec) {
    int min;

    auto t1 = std::chrono::steady_clock::now();

    for (int i = 1; i < REPETITIONS; i++) {
        min = find_min(vec);
    }

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "Min search: " << us << ", repetitions = " << REPETITIONS << ", min = " << min << std::endl;
}
inline void max_search_time_sr(std::vector<int> vec) {
    int max;
    int last = vec.size() - 1;

    auto t1 = std::chrono::steady_clock::now();

    for (int i = 0; i < REPETITIONS; i++) {
        max = vec[last];
    }

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "Max search: " << us << ", repetitions = " << REPETITIONS << ", max = " << max << std::endl;
}
inline void min_search_time_sr(std::vector<int> vec) {
    int min;

    auto t1 = std::chrono::steady_clock::now();

    for (int i = 0; i < REPETITIONS; i++) {
        min = vec[0];
    }

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "Min search: " << us << ", repetitions = " << REPETITIONS << ", min = " << min << std::endl;
}