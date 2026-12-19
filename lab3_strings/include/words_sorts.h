#pragma once

#include "string_redactions.h"

#include <vector>
#include <string>
#include <unordered_map>


bool alphabetic_less(const std::string& a, const std::string& b) { //сравнение по алфавиту
    std::size_t i = 0;                                             //если надо наоборот, просто поменяем местами аргументы

    while (i < a.size() && i < b.size()) {
        if (a[i] != b[i]) {
            return a[i] < b[i];
        }
        i++;
    }

    return a.size() < b.size();
}
bool has_digits(const std::string& word) { //есть ли в слове цифры
    for (char c : word) {
        if (is_digit(c)) {
            return true;
        }
    }

    return false;
}
bool has_repeated_letters(const std::string& word) {
    std::unordered_map<char, int> letters;

    for (std::size_t i = 0; i < word.size(); i++) {
        if (is_alpha(word[i])) {
            char c = std::tolower(static_cast<unsigned char>(word[i]));
            letters[c]++;
        }
    }

    for (const auto& pair : letters) {
        if (pair.second > 1) {
            return true;
        }
    }

    return false;
}
bool first_letter_repeats(const std::string& word) { //есть ли повторы первой буквы
    if (word.empty() || !is_alpha(word[0])) {
        return false;
    }

    for (std::size_t i = 1; i < word.size(); i++) {
        if (word[i] == word[0]) {
            return true;
        }
    }

    return false;
}


void bubble_sort(std::vector<std::string>& words, bool (*str_comp)(const std::string&, const std::string&)) {
    bool swapped = false;

    for (std::size_t i = 0; i < words.size(); i++) {
        for (std::size_t j = 0; j + 1 < words.size() - i; j++) {
            if (str_comp(words[j], words[j + 1])) {
                std::swap(words[j], words[j + 1]);
                swapped = true;
            }
        }

        if (!swapped) {
            break;
        }
    }
}

bool alphabetic_order(const std::string& a, const std::string& b) {
    return alphabetic_less(b, a);
}
bool reverse_order(const std::string& a, const std::string& b) {
    return alphabetic_less(a, b);
}
bool words_wout_digits(const std::string& a, const std::string& b) {
    return has_digits(a) && !has_digits(b);
}
bool words_repeated_letters(const std::string& a, const std::string& b) {
    return !has_repeated_letters(a) && has_repeated_letters(b);
}
bool words_repeated_first_letter(const std::string& a, const std::string& b) {

    return !first_letter_repeats(a) && first_letter_repeats(b);
}

int word_type(const std::string& word) { //вспомогательная функция для group by type
    bool letters = false;
    bool digits = false;

    for (char c : word) {
        if (is_alpha(c)) {
            letters = true;
        }
        else if (is_digit(c)) {
            digits = true;
        }
    }

    if (letters && !digits) return 0;
    if (!letters && digits) return 1;
    if (letters && digits) return 2;

    return 3;
}
bool group_by_type(const std::string& a, const std::string& b) {
    return word_type(a) > word_type(b);
}