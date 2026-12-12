#include "vec_opers.h"
#include "sorts.h"
#include "times.h"

#include <limits>
#include <locale>

int main() {
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    std::vector<int> vec_orig;
    std::vector<int> vec_sorted;
    std::vector<int> vec_cur;

    std::vector<int> indicies;

    int command;
    bool auto_made = false;
    int sort;

    while (true) {
        std::cout << "\nВыберите команду:\n"
              << "0: Создать массив из 100 целых чисел в диапазоне [-99; 99]\n"
              << "1: Создать массив из целых чисел вручную\n"
              << "2: Вывести массив на экран. Вывести время его сортирвоки разными алгоритмами. Отсортировать массив аллгоритмом на выбор и вывести его на экран\n"
              << "3: Найти min и max в несортированном и в отсортированном массиве\n"
              << "4: Поиск среднего значения min и max, индексов равных ему элементов в неотсортированном и отсортированном массиве\n"
              << "5: Линейный и бинарный поиск в отсортированном массиве элементов, меньших a и больших b, числа вводятся с клавиатуры\n"
              << "6: Линейный и бинарный поиск введённого с клавиатуры значения в отсортированном массиве\n"
              << "7: Обмен элементов массива по индексам, введённым с клавиатуры\n"
              << "8: Поменять местами первую и вторую половины массива относительно середины/среднего элемента. Вывод pos_1st_half и neg_2nd_half\n"
              << "9: Вывести массив на экран\n"
              << "-1: Выход\n"
              << "Примечание: все временные величины указаны в микросекундах\n";
        std::cin >> command;

        switch (command)  {
            case -1: {
                return 0;
            }
            
            case 0: {
                vec_orig.clear();

                get_rand_array(vec_orig);
                auto_made = true;

                vec_cur = vec_orig;

                break;
            }

            case 1: {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //чтобы не прочитать случайно \n с прошлой строки

                vec_orig.clear();

                get_manual_array(vec_orig);
                auto_made = false;

                vec_cur = vec_orig;

                break;
            }

            case 2: {
                std::cout << "Несортированный массив: ";
                print_array(vec_orig);
                
                sorts_times(vec_orig);
                std::cout << "Выберите метод сортировки: ";
                std::cin >> sort;

                switch (sort) {
                    case 0 :
                        vec_sorted = vec_cur;
                        bubble_sort(vec_sorted);
                        vec_cur = vec_sorted;

                        break;
                    case 1:
                        vec_sorted = vec_cur;
                        insertion_sort(vec_sorted);
                        vec_cur = vec_sorted;

                        break;
                    case 2:
                        vec_sorted = vec_cur;
                        selection_sort(vec_sorted);
                        vec_cur = vec_sorted;

                        break;
                    case 3:
                        vec_sorted = vec_cur;
                        comb_shaker_sort(vec_sorted);
                        vec_cur = vec_sorted;

                        break;
                    case 4:
                        vec_sorted = vec_cur;
                        gnome_sort(vec_sorted);
                        vec_cur = vec_sorted;

                        break;
                    case 5:
                        vec_sorted = vec_cur;
                        pancake_sort(vec_sorted);
                        vec_cur = vec_sorted;

                        break;
                    case 6:
                        vec_sorted = vec_cur;
                        oddEven_sort(vec_sorted);
                        vec_cur = vec_sorted;

                        break;
                    case 7:
                        vec_sorted = vec_cur;

                        if (vec_sorted.size() > 1) {
                            quicksort(vec_sorted, 0, vec_sorted.size() - 1);
                        }

                        vec_cur = vec_sorted;
                        
                        break;
                    default:
                        std::cout << "\nНеизвестный метод сортировки\n";
                        break;
                }
                std::cout << "Отсортированный массив: \n";
                print_array(vec_cur);

                break;
            }

            case 3: {
                if (vec_cur.empty()) {
                    std::cout << "\nРазмер массива слишком мал для выполнения операции\n";

                    break;
                }

                std::cout << "Несортированный массив: \n";
                max_search_time_unsr(vec_orig);
                min_search_time_unsr(vec_orig);

                vec_sorted = vec_orig;

                if (vec_sorted.size() > 1) {
                    quicksort(vec_sorted, 0, vec_sorted.size() - 1);
                }

                vec_cur = vec_sorted;

                std::cout << "Отсортированный массив: \n";
                max_search_time_sr(vec_sorted);
                min_search_time_sr(vec_sorted);

                break;
            }

            case 4: {
                if (vec_orig.size() < 2) {
                    std::cout << "\nРазмер массива слишком мал для выполнения операции\n";

                    break;
                }

                //несорт линейный
                indicies.clear();

                int sum = static_cast<int>((find_max(vec_orig) + find_min(vec_orig)));
                int median = sum / 2 + sum % 2;
    
                auto t1 = std::chrono::steady_clock::now();

                int count1 = linear_count(vec_orig, median, indicies);

                auto t2 = std::chrono::steady_clock::now();
                auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

                std::cout << "Линейный подсчёт для неотсортированного массива: " << us << ", ср. зн. = " << median
                          << ", кол-во вхождений: " << count1 << ", индексы: ";
                print_array(indicies);
                std::cout << std::endl;

                //соритруем массив
                vec_sorted = vec_orig;

                if (vec_sorted.size() > 1) {
                    quicksort(vec_sorted, 0, vec_orig.size() - 1);
                }

                vec_cur = vec_sorted;

                //сорт линейный
                indicies.clear();

                sum = static_cast<int>(vec_sorted[0] + vec_sorted[vec_sorted.size() - 1]);
                median = sum / 2 + sum % 2;
    
                t1 = std::chrono::steady_clock::now();

                int count2 = linear_count(vec_sorted, median, indicies);

                t2 = std::chrono::steady_clock::now();
                us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

                std::cout << "Линейный подсчёт для отсортированного массива: " << us << ", ср. зн. = " << median
                          << ", кол-во вхождений: " << count2 << ", индексы: ";
                print_array(indicies);

                //сорт бинарный
                indicies.clear();
    
                t1 = std::chrono::steady_clock::now();

                int count3 = binary_count(vec_sorted, median, indicies);

                t2 = std::chrono::steady_clock::now();
                us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

                std::cout << "Бинарный подсчёт для отсортированного массива: " << us << ", ср. зн. = " << median
                          << ", кол-во вхождений: " << count3 << ", индексы: ";
                print_array(indicies);
                std::cout << std::endl;

                break;
            }

            case 5: {
                if (vec_cur.empty()) {
                    std::cout << "\nРазмер массива слишком мал для выполнения операции\n";

                    break;
                }
                
                int a, b;
                std::cout << "Введите числа a и b через пробел: ";

                if (!(std::cin >> a >> b)) {
                    std::cout << "\nОшибка ввода: неверный ввод\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    break;
                }

                int cnt_a = 0;
                int cnt_b = 0;

                vec_sorted = vec_cur;

                if (vec_sorted.size() > 1) {
                    quicksort(vec_sorted, 0, vec_sorted.size() - 1);
                }

                vec_cur = vec_sorted;

                //линейно ищем
                auto t1 = std::chrono::steady_clock::now();

                linear_count_ab(vec_cur, a, b, cnt_a, cnt_b);

                auto t2 = std::chrono::steady_clock::now();
                auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

                std::cout << "Линейный поиск эл. < a и > b: " << cnt_a<< ", " << cnt_b << ", время = " << us << std::endl;
                
                //бинарно ищем
                t1 = std::chrono::steady_clock::now();

                binary_count_ab(vec_cur, a, b, cnt_a, cnt_b);

                t2 = std::chrono::steady_clock::now();
                us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

                std::cout << "Бинарный поиск эл. < a и > b: " << cnt_a<< ", " << cnt_b << ", время = " << us << std::endl << std::endl;

                break;
            }

            case 6: {
                if (vec_cur.empty()) {
                    std::cout << "\nРазмер массива слишком мал для выполнения операции\n";

                    break;
                }

                int x;
                int ind;
                
                std::cout << "Введите искомое значение: ";
                if (!(std::cin >> x)) {
                    std::cout << "\nОшибка ввода: неверный ввод\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    break;
                } else if (auto_made && (x > 99 || x < -99)) {
                    std::cout << "\nОшибка ввода: данные выходят за допустимый диапазон\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    break;
                } else if (vec_cur.size() < 1) {
                    std::cout << "\nРазмер массива слишком мал для выполнения операции\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    break;
                }

                vec_sorted = vec_cur;

                if (vec_sorted.size() > 1) {
                    quicksort(vec_sorted, 0, vec_sorted.size() - 1);
                }

                vec_cur = vec_sorted;

                //линейный поиск
                auto t1 = std::chrono::steady_clock::now();

                for (int i = 0; i < REPETITIONS; i++) {
                    ind = linear_search(vec_cur, x);
                }

                auto t2 = std::chrono::steady_clock::now();
                auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

                std::cout << "Линейный поиск эл-та " << x << " : индекс = " << ind << ", время = " 
                          << us << ", повторения = " << REPETITIONS << std::endl;

                //бинарный поиск
                t1 = std::chrono::steady_clock::now();

                for (int i = 0; i < REPETITIONS; i++) {
                    ind = binary_search(vec_cur, x);
                }

                t2 = std::chrono::steady_clock::now();
                us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

                std::cout << "Бинарный поиск эл-та " << x << " : индекс = " << ind << ", время = "
                          << us << ", повторения = " << REPETITIONS << std::endl << std::endl;

                break;
            }

            case 7: {
                int i1, i2;

                if (vec_cur.size() < 2) {
                    std::cout << "\nРазмер массива слишком мал для выполнения операции\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    break;
                } 
                
                std::cout << "Введите индексы элементов для обмена: ";
                if (!(std::cin >> i1 >> i2)) {
                    std::cout << "\nОшибка ввода: неверный ввод\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    break;
                } else if (i1 < 0 || i2 < 0 || i1 >= static_cast<int>(vec_cur.size()) || i2 >= static_cast<int>(vec_cur.size())) {
                    std::cout << "\nОшибка ввода: индексы не принадлежат границам массива\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    break;
                }

                auto t1 = std::chrono::steady_clock::now();

                for (int i = 0; i < REPETITIONS + 1; i++) {
                    my_swap(vec_cur, i1, i2);
                }

                auto t2 = std::chrono::steady_clock::now();
                auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

                std::cout << "Обмен элементов с индексами " << i1 << " и " << i2 << ", время = " << us << ", повторения = 10001\n\n";

                break;
            }

            case 8: {
                if (vec_cur.size() < 2) {
                    std::cout << "\nМассив слишком мал для выполнения операции\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    
                    break;
                }

                int pos = 0;
                int neg = 0;

                swap_halves(vec_cur, pos, neg);
                
                std::cout << "Меняются местами обе половины массива: ";
                print_array(vec_cur);
                std::cout << "pos_first = " << pos << ", neg_second = " << neg << std::endl << std::endl;

                break;
            }

            case 9: {
                std::cout << "Размер: " << vec_cur.size() << std::endl;
                print_array(vec_cur);

                break;
            }

            default: {
                std::cout << "\nОшибка ввода: такой команды не существует\n";

                break;
            }
        }

    }
}