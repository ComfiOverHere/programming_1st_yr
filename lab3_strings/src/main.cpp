#include "words_operations.h"
#include "string_searches.h"

#include <locale>

void print_vec(const std::vector<int>& vec) {
    for (int i : vec) {
        std::cout << i;
        if (i != vec.back()) {
            std::cout << ", ";
        }
    }
    std::cout << std::endl;
}

int main() {
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    std::string file = "data/input.txt";
    std::string str;

    while (true) {
        std::cout << "Выберите режим считывания строки (console / file / -1): ";
        std::string mode;
        std::getline(std::cin, mode);
        if (mode == "file") {
            str = string_file_input(file);

            if (str.empty()) {
                std::cout << "Введена пустая строка. Введите непустую строку. ";
            } else {
                break;
            }
        } else if (mode == "console") {
            std::cout << "Введите строку: ";
            str = string_console_input();

            if (str.empty()) {
                std::cout << "Введена пустая строка. Введите непустую строку. ";
            } else {
                break;
            }
        } else if (mode == "-1") {
            return 0; 
        } else {
            std::cout << "Ошибочный ввод. ";
        }
    }
//========================================== ВВОД И ОБРАБОТКА ТЕКСТА ==========================================
    
    std::cout << "После получения и обработки: \n"
              << "Строка: "<< str << std::endl << std::endl;

//========================================== ПОЛУЧЕНИЕ СЛОВ ==========================================

    std::vector<std::string> words = split_words(str);

    std::cout << "Отдельные слова:\n";
    print_words(words);

//========================================== СОРТИРОВКИ СЛОВ ==========================================
    
    print_alphabetic(words);
    print_reverse_alphabetic(words);
    print_without_digits(words);
    print_repeated_letters(words);
    print_repeated_first_letter(words);
    print_by_type(words);

//========================================== ПРЕОБРАЗОВАНИЯ СЛОВ ==========================================

    print_capitals(words);
    print_lens(words);
    print_removed_chars(words);
    print_replaced_digits(words);
    print_digits_end(words);
    print_words_vertically(words);
    print_matrix(words);

//========================================== ПОИСКИ ==========================================
    
    std::cout << "На строке длины " << str.size() << ":\n";
    std::vector<int> indexes1 = naive_time(str, "o");
    std::vector<int> indexes2 = kmp_time(str, "o");
    std::vector<int> indexes3 = boyer_moore_time(str, "o");

    std::string a_long_one = "OJQWOUFBBVWJHQJKHIUIGWJVNWJQPUJOILCMPWODKVPIJWEONVUIWBCUYVIYUGEHKHJWPIFJWOUHVIUGHWEIUHVOLJSODJKVOISDHYSGFBEKJHWOWOEUHEKFWENLVHNKUDWHGIUWBVKCHJHVGWEJYJGCVCJDGCGSGCVNVCGFGLKKUWIQYOOPFPIDIOSHJV<MBZXVBJDBVIWQBVFDZSDCHAGCJSCDS";

    std::cout << "На строке длины " << a_long_one.size() << ":\n";
    std::vector<int> long_inds1 = naive_time(a_long_one, "CMP");
    std::vector<int> long_inds2 = kmp_time(a_long_one, "CMP");
    std::vector<int> long_inds3 = boyer_moore_time(a_long_one, "CMP");
    
    std::cout << "Массивы индексов вхождений подстроки \"o\" в str2:\n";
    print_vec(indexes1);
    print_vec(indexes2);
    print_vec(indexes3);

    std::cout << "Массивы индексов вхождений подстроки \"CMP\" в a_long_one:\n";
    print_vec(long_inds1);
    print_vec(long_inds2);
    print_vec(long_inds3);

//========================================== ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ - 15 ==========================================
    
    std::map<char, int> frequencies = ind_task(a_long_one);

    std::cout << "\nИнд. задание (вар. 15):\n";
    for (const std::pair<const char, int>& i : frequencies) {
        std::cout << '[' << i.first << "]: " << i.second << "; ";
    }

    return 0;
}