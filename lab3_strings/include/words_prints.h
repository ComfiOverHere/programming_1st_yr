#pragma once

#include "string_redactions.h"
#include "words_sorts.h"

#include <vector>

void print_words(const std::vector<std::string>& words) {
    for (std::string i : words) {
        std::cout << i;
        if (i != words.back()) {
            std::cout << ", ";
        }
    }
    std::cout << std::endl;
}

std::vector<std::string> split_words(const std::string& text) {
    std::vector<std::string> words;
    std::string word;

    for (char c : text) {
        if (c != ' ') {
            word+= c;
        } else if (!word.empty()) {
            words.push_back(word);
            word.clear();
        }
    }

    //если строка не заканч. пробелом (а она не заканчивается пробелом, сюда подаём текст после обработки)
    //то докидываем оставшееся слово
    if (!word.empty()) {
        words.push_back(word);
    }

    return words;
}


void print_alphabetic(std::vector<std::string> words) { //копия чтобы не менять основной массив
    std::cout << "Вывод слов в алфавитном порядке: ";
    for (std::size_t i = 0; i < words.size(); i++) {
        for (std::size_t j = 0; j + 1 < words.size() - i; j++) {
            if (alphabetic_less(words[j + 1], words[j])) {
                std::swap(words[j], words[j + 1]);
            }
        }
    }

    print_words(words);
}
void print_reverse_alphabetic(std::vector<std::string> words) { //тоже копия
    std::cout << "Вывод слов в обратном алфавитном порядке: ";

    for (std::size_t i = 0; i < words.size(); i++) {
        for (std::size_t j = 0; j + 1 < words.size() - i; j++) {
            if (alphabetic_less(words[j], words[j + 1])) {
                std::swap(words[j], words[j + 1]);
            }
        }
    }

    print_words(words);
}
void print_without_digits(const std::vector<std::string>& words) { //тут и дальше просто читаем данные, можно по значению давать
    std::cout << "Вывод слов без цифр: ";

    for (const std::string& word : words) {
        bool has_digits = false;

        for (char ch : word) {
            if (is_digit(ch)) {
                has_digits = true;
                break;
            }
        }

        if (!has_digits) {
            std::cout << word << ' ';
        }
    }

    std::cout << std::endl;
}
void print_repeated_letters(const std::vector<std::string>& words) {
    std::cout << "Вывод слов с повторяющимися буквами: ";

    for (const std::string& word : words) {
        if (has_repeated_letters(word)) {
            std::cout << word << ' ';
        }
    }

    std::cout << std::endl;
}
void print_repeated_first_letter(const std::vector<std::string>& words) {
    std::cout << "Вывод слов с повторяющейся первой буквой: ";
    for (const std::string& word : words) {
        if (word.empty()) {
            continue;
        }

        for (std::size_t i = 1; i < word.size(); i++) {
            if (is_alpha(word[0]) && (word[i] == std::tolower(word[0]) || word [i] == std::toupper(word[0]))) {
                std::cout << word << ' ';
                break;
            }
        }
    }

    std::cout << std::endl;
}
void print_by_type(const std::vector<std::string>& words) {
    std::cout << "Вывод слов в порядке \"буквы\" - \"цифры\" - \"буквы + цифры\": ";
    for (int type = 0; type < 3; type++) {
        for (const std::string& word : words) {
            if (word_type(word) == type) {
                std::cout << word << ' ';
            }
        }
    }

    std::cout << std::endl;
}