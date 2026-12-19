#pragma once

#include "words_prints.h"

#include <iostream>
#include <iomanip>


void print_capitals(std::vector<std::string> words) {
    std::cout << "Вывод всех слов с первой заглавной буквой: ";

    for (std::size_t i = 0; i < words.size(); i++) {
        if (is_alpha(words[i][0])) {
            words[i][0] = std::toupper(words[i][0]);
        }
    }

    print_words(words);
}
void print_lens(const std::vector<std::string>& words) {
    std::cout << "Вывод длин всех слов: ";

    for (const std::string& word : words) {
        std::cout << word.size();

        if (word != words.back()) {
            std:: cout << ", ";
        }
    }

    std::cout << std::endl;
}
void print_removed_chars(std::vector<std::string> words) {
    std::string chars;
    std::cout << "Введите символы для удаления слитно: ";
    std::cin >> chars;

    if (chars.empty()) {
        print_words(words);

        return;
    }

    std::cout << "Вывод слов после удаления введённых символов: ";

    for (std::size_t i = 0; i < words.size(); i++) {
        std::size_t j = 0;
        while (j < words[i].size()) {
            bool removed = false;

            for (std::size_t k = 0; k < chars.size(); k++) {
                if (words[i][j] == chars[k]) {
                    removed = true;
                    break;
                }
            }

            if (removed) {
                words[i].erase(j, 1);
            } else {
                j++;
            }
        }
    }

    print_words(words);
}
void print_replaced_digits(std::vector<std::string> words) {
    std::cout << "Вывод слов с цифрами 1-9, заменёнными на a-i: ";

    for (std::size_t i = 0; i < words.size(); i++) {
        for (std::size_t j = 0; j < words[i].size(); j++) {
            if (is_non_zero_digit(words[i][j])) {
                words[i][j]+= 48; //код 1 в таблице аскии - 49, а - 97
            }
        }
    }

    print_words(words);
}

void print_digits_end(std::vector<std::string> words) {
    std::cout << "Вывод слов с цифрами, перемещёнными в их конец: ";

    for (std::size_t i = 0; i < words.size(); i++) {
        std::size_t j = 0;
        std::size_t size = words[i].size();

        while (j < size) {
            if (is_digit(words[i][j])) {
                words[i].push_back(words[i][j]);
                words[i].erase(j, 1);
                size--; //без этого уходит в бесконечную рекурсию
            } else {
                j++;
            }
        }
    }

    print_words(words);
}

void print_words_vertically(const std::vector<std::string>& words) {
    std::cout << "Вывод слов вертикально:\n";

    for (std::size_t i = 0; i < words.size(); i++) {
        for (std::size_t j = 0; j < words[i].size(); j++) {
            std::cout << words[i][j] << std::endl;
        }

        std::cout << std::endl;
    }
}
void print_matrix(const std::vector<std::string>& words) {
    std::cout << "Вывод слов в формате матрицы:\n";

    if (words.empty()) {
        return;
    }

    std::size_t max_size = 0;

    for (std::size_t i = 0; i < words.size(); i++) {
        if (words[i].size() > max_size) {
            max_size = words[i].size();
        }
    }

    int cols = (words.size() % 2 == 0) ? 2 : 3;
    int rows = (words.size() + cols - 1) / cols;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            std::size_t index = i * cols + j;

            if (index < words.size()) {
                std::cout << std::right << std::setw(max_size + 2) << words[index];
            }
        }

        std::cout << std::endl;
    }

    std::cout << std::endl;
}