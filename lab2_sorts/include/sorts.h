
#pragma once

#include <vector>
#include <utility>


//пузырёк с флагом - 0
inline void bubble_sort(std::vector<int>& vec) {
    int size = static_cast<int>(vec.size());
    bool swapped = false;

    if (size < 2) {
        return;
    }

    for (int i = 0; i < size - 1; i++) {
        swapped = false;

        for (int j = 0; j < size - 1 - i; j++) {
            if (vec[j] > vec[j + 1]) {
                std::swap(vec[j], vec[j + 1]);
                swapped = true;
            }
        }

        if (!swapped) {
            return;
        }
    }
}


//вставки - 1
inline void insertion_sort(std::vector<int>& vec) {
    int size = static_cast<int>(vec.size());

    if (size < 2) {
        return;
    }

    for (int i = 1; i < size; i++) {
        int cur = vec[i];
        int j = i - 1;

        while (j >= 0 && vec[j] > cur) {
            vec[j + 1] = vec[j];
            j--;
        }

        vec[j + 1] = cur;
    }
}


//выбор - 2
inline void selection_sort(std::vector<int>& vec) {
    int size = static_cast<int>(vec.size());

    if (size < 2) {
        return;
    }

    for (int i = 0; i < size - 1; i++) {
        int min_pos = i;

        for (int j = i + 1; j < size; j++) {
            if (vec[j] < vec[min_pos]) {
                min_pos = j;
            }
        }

        if (min_pos != i) {
            std::swap(vec[i], vec[min_pos]);
        }
    }
}


//хотел сделать круче, но упёрся в математичсекое доказательство и нестоящие того расходы. мир скучен
inline void comb_shaker_sort(std::vector<int>& vec) {
    int size = static_cast<int>(vec.size());

    if (size < 2) {
        return;
    }

    const float shrink = 1.3f;
    int gap = size;
    bool sorted = false;

    while (!sorted) {
        gap = static_cast<int>(gap / shrink);

        if (gap < 1) {
            gap = 1;
        }

        if (gap > 1) { //при гэп > 1 обычный комб
            for (int i = 0; i < size - gap; i++) {
                if (vec[i] > vec[i + gap]) {
                    std::swap(vec[i], vec[i + gap]);
                }
            }
        } else {
            //при гэп == 1 включается шейкер
            int left = 0;
            int right = size - 1;

            while (left < right) {
                int last_swap = left;
                //туда
                for (int i = left; i < right; i++) {
                    if (vec[i] > vec[i + 1]) {
                        std::swap(vec[i], vec[i + 1]);
                        last_swap = i;
                    }
                }
                right = last_swap;

                if (left >= right) { //если так после прохода туда, идти обратно смысла нет
                    break;
                }

                last_swap = right;
                //сюда
                for (int i = right; i > left; i--) {
                    if (vec[i - 1] > vec[i]) {
                        std::swap(vec[i - 1], vec[i]);
                        last_swap = i;
                    }
                }
                left = last_swap;
            }

            sorted = true;
        }
    }
}


//гном - 4
inline void gnome_sort(std::vector<int>& vec) {
    int size = static_cast<int>(vec.size());
    int i = 1;

    if (size < 2) {
        return;
    }

    while (i < size) {
        if (i == 0 || vec[i] >= vec[i - 1]) {
            i++;
        } else {
            std::swap(vec[i], vec[i - 1]);
            i--;
        }
    }
}


//флип для панкейка
inline void flip(std::vector<int>& vec, int pos) {
    int left = 0;

    while (left < pos) {
        std::swap(vec[left], vec[pos]);
        left++;
        pos--;
    }
} //индекс макс элема в несорт части массива
inline int find_max_pos(const std::vector<int>& vec, int last) {
    int max_pos = 0;

    for (int i = 1; i < last; i++) {
        if (vec[i] > vec[max_pos]) {
            max_pos = i;
        }
    }

    return max_pos;
} //сами панкейки - 5
inline void pancake_sort(std::vector<int>& vec) {
    int size = static_cast<int>(vec.size());

    if (size < 2) {
        return;
    }

    for (int i = size; i > 1; i--) {
        int max_pos = find_max_pos(vec, i);

        if (max_pos != i - 1) {
            flip(vec, max_pos);
            flip(vec, i - 1);
        }
    }
}


//чёт-нечёт - 6
inline void oddEven_sort(std::vector<int>& vec) {
    int size = static_cast<int>(vec.size());
    bool swapped = true;

    if (size < 2) {
        return;
    }

    while (swapped) {
        swapped = false;

        //чёт
        for (int i = 0; i + 1 < size; i += 2) {
            if (vec[i] > vec[i + 1]) {
                std::swap(vec[i], vec[i + 1]);
                swapped = true;
            }
        }
        //нечёт
        for (int i = 1; i + 1 < size; i += 2) {
            if (vec[i] > vec[i + 1]) {
                std::swap(vec[i], vec[i + 1]);
                swapped = true;
            }
        }
    }
}


//разбиение хоара через медиану из трёх cuz i love coding
inline int partition_hoare(std::vector<int>& vec, int first, int last) {
    int mid = first + (last - first) / 2;

    //сортировка этих 3, сразу легче
    if (vec[first] > vec[mid]) {
        std::swap(vec[first], vec[mid]);
    } if (vec[first] > vec[last]) {
        std::swap(vec[first], vec[last]);
    } if (vec[mid] > vec[last]) {
        std::swap(vec[mid], vec[last]);
    }

    int pivot = vec[mid];
    int i = first;
    int j = last;

    while (true) {
        while (vec[i] < pivot) {
            i++;
        } while (vec[j] > pivot) {
            j--;
        }

        if (i >= j) {
            return j;
        }

        std::swap(vec[i], vec[j]);
        i++;
        j--;
    }
} //сам квиксорт - 7
inline void quicksort(std::vector<int>& vec, int first, int last) {
    if (first < last) {
        int pivot = partition_hoare(vec, first, last);

        quicksort(vec, first, pivot);
        quicksort(vec, pivot + 1, last);
    }
}