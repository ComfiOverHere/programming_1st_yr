#pragma once

//по условию: всегд ввод непустой, всегда в конце точка
//код пробела в аскии - 32, точки - 46
#include <string>
#include <iostream>
#include <fstream>


bool is_punct(char ch) {
    return ((ch >= 33 && ch <= 47) || (ch >= 58 && ch <= 64) ||
            (ch >= 91 && ch <= 96) || (ch >= 123 && ch <= 126));
}
bool is_digit(char ch) {
    return (ch >= 48 && ch <= 57);
}
bool is_non_zero_digit(char ch) {
    return (ch >= 49 && ch <= 57);
}
bool is_alpha(char ch) {
    return ((ch >= 65 && ch <= 90) || (ch >= 97 && ch <= 122));
}


void remove_spaces(std::string& text) {
    while (!text.empty() && text.front() == ' ') { //удаление пробелов из начала строки
        text.erase(0, 1);
    } while (!text.empty() && text.back() == ' ') { //удаление пробелов из конца строки
        text.pop_back();
    }

    if (text.empty()) {
        return;
    }

    std::size_t i = 1;
    while (i < text.size()) { //удаление пробелов в самой строке
        if (text[i] == ' ' && text[i - 1] == ' ') {
            text.erase(i, 1);
        } else {
            i++;
        }
    }

    while (text[text.size() - 2] == ' ') { //удаление пробелов перед конечной точкой
        text.erase(text.size() - 2, 1);
    }
}
void remove_punctuation(std::string& text) {
    std::size_t j = 0;

    for (std::size_t i = 0; i < text.length(); i++) { //проверка на ...
        if (text[i] == '.' && i + 2 < text.length() && text[i + 1] == '.' && text[i + 2] == '.') {
            text[j++] = '.';
            text[j++] = '.';
            text[j++] = '.';

            i += 2;
            continue;
        }
        
        if (is_punct(text[i])) { //пропуск подряд идущих зн. препинания
            if (j > 0 && is_punct(text[j - 1])) {
                continue;
            }
        }

        text[j++] = text[i];
    }

    text.resize(j);
}
void register_correction(std::string& text) { //в рамках входных данных лабы накладные расходы на проверку
    for (std::size_t i = 0; i < text.size(); i++) {   //формата перекроют выигришь от пропуска слов в нужном формате
        if (is_alpha(text[i])) {
            std::size_t j = i;

            while (text[j] != ' ' && j < text.size()) {
                if (j == i && is_alpha(text[j])) {
                    text[j] = std::toupper(text[j]);
                } else if (j > i && is_alpha(text[j])) {
                    text[j] = std::tolower(text[j]);
                }

                j++;
            }

            i = j - 1;
        } 
    }                                          
}


void process_text(std::string& text) {
    remove_spaces(text);
    remove_punctuation(text);
    register_correction(text);
}


std::string string_console_input() {
    std::string text;
    std::getline(std::cin, text);

    process_text(text);

    return text;
}
std::string string_file_input(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла.\n";
        return "";
    }

    std::string text;
    std::getline(file, text);

    process_text(text);

    return text;
}