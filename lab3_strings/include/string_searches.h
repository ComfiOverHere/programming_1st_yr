#pragma once

#include <chrono>
#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
#include <map>


constexpr int REPETITIONS = 1000;


std::vector<int> naive_search(const std::string& text, const std::string& to_find) {
    std::vector<int> indexes;
    int t_size = text.size();
    int tf_size = to_find.size();

    for (int i = 0; i + tf_size <= t_size; i++) {
        int j;

        for (j = 0; j < tf_size; j++) {
            if (text[i + j] != to_find[j]) {
                break;
            }
        }

        if (j == tf_size) {
            indexes.push_back(i);
        }
    }
    return indexes;
}


std::vector<int> pi_array(const std::string& pattern) {
    int pat_size = pattern.size();
    std::vector<int> pi(pat_size);
    int cur_len = 0;
    pi[0] = 0;
    int i = 1;
    
    while (i < pat_size) {
        if (pattern[i] == pattern[cur_len]) {
            cur_len++;
            pi[i] = cur_len;
            i++;
        } else {
            if (cur_len != 0) {
                cur_len = pi[cur_len - 1]; // не увеличиваем i здесь
            } else {
                pi[i] = 0;
                i++;
            }
        }
    }
    return pi;
}
std::vector<int> kmp_search(const std::string& text, const std::string& pattern) {
    int t_size = text.size();
    int pat_size = pattern.size();
    std::vector<int> indexes;
    
    std::vector<int> pi = pi_array(pattern);
    
    int i = 0;
    int j = 0;
    while (i < t_size) {
        if (pattern[j] == text[i]) {
            i++;
            j++;
        }
        
        if (j == pat_size) {
            indexes.push_back(i - j);
            j = pi[j - 1]; // ищем следующее вхождение
        } else if (i < t_size && pattern[j] != text[i]) {
            if (j != 0) {
                j = pi[j - 1];
            } else {
                i++;
            }
        }
    }

    return indexes;
}


std::vector<int> bad_char_table(const std::string& pattern) {
    std::vector<int> bad_char(256, -1); // Инициализируем значением -1 для всех символов
    for (std::size_t i = 0; i < pattern.size(); i++) {
        bad_char[(unsigned char)pattern[i]] = i; // Записываем последнее вхождение символа
    }
    return bad_char;
}
std::vector<int> boyer_moore_search(const std::string& text, const std::string& pattern) {
    int t_size = text.size();
    int pat_size = pattern.size();
    std::vector<int> indexes;
    
    if (pat_size == 0) {
        return indexes;
    }
    
    std::vector<int> bad_char = bad_char_table(pattern);
    
    int text_pos = 0;
    while (text_pos + pat_size <= t_size) {
        int j = pat_size - 1;
        
        while (j >= 0 && pattern[j] == text[text_pos + j]) {
            j--;
        }
        
        if (j < 0) {
            indexes.push_back(text_pos);
            text_pos+= (text_pos + pat_size < t_size) ? pat_size - bad_char[(unsigned char)text[text_pos + pat_size]] : 1;
        } else {
            int shift = std::max(1, j - bad_char[(unsigned char)text[text_pos + j]]);
            text_pos+= shift;
        }
    }

    return indexes;
}


std::vector<int> naive_time(const std::string& text, const std::string& pattern) {
    std::vector<int> indexes;

    auto t1 = std::chrono::steady_clock::now();
    
    for (int i = 0; i < REPETITIONS; i++) {
        indexes = naive_search(text, pattern);
    }

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "1) Naive Search: " << us << ", REPETITIONS = " << REPETITIONS << std::endl;

    return indexes;
}

std::vector<int> kmp_time(const std::string& text, const std::string& pattern) {
    std::vector<int> indexes;

    auto t1 = std::chrono::steady_clock::now();
    
    for (int i = 0; i < REPETITIONS; i++) {
        indexes = kmp_search(text, pattern);
    }

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "2) KMP Search: " << us << ", REPETITIONS = " << REPETITIONS << std::endl;

    return indexes;
}

std::vector<int> boyer_moore_time(const std::string& text, const std::string& pattern) {
    std::vector<int> indexes;

    auto t1 = std::chrono::steady_clock::now();
    
    for (int i = 0; i < REPETITIONS; i++) {
        indexes = boyer_moore_search(text, pattern);
    }

    auto t2 = std::chrono::steady_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();

    std::cout << "3) Boyer-Moore Search: " << us << ", REPETITIONS = " << REPETITIONS << std::endl;

    return indexes;
}


std::map<char, int> ind_task(const std::string& text) {
    std::map<char, int> frequencies;

    for (std::size_t i = 0; i < text.size(); i++) {
        frequencies[text[i]]++;
    }

    return frequencies;
}