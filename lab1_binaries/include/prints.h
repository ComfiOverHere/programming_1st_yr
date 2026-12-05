#pragma once

#include <iostream>
#include <iomanip>


void print_sizes() { //печать размеров типов из текста задания
    std::cout << "Размеры типов данных в C++ (см. примечание):\n"
              << "\tsizeof(bool) = " << sizeof(bool) << std::endl
              << "\tsizeof(char) = " << sizeof(char) << std::endl
              << "\tsizeof(short int) = " << sizeof(short int) << std::endl
              << "\tsizeof(int) = " << sizeof(int) << std::endl
              << "\tsizeof(long int) = " << sizeof(long int) << std::endl
              << "\tsizeof(float) = " << sizeof(float) << std::endl
              << "\tsizeof(double) = " << sizeof(double) << std::endl
              << "\tsizeof(long double) = " << sizeof(long double) << std::endl
              << "Примечание: стандарт языка не задаёт точных размеров типов. "
              << "Он задаёт лишь минимальное отношение типов относительно друг друга "
              << "(char <= short <= int <= long).\n\n";
}


void print_int_bin (std::bitset<sizeof(int) * 8> bits, int num) { //для красивого форматированного вывода int
    std::string  str = bits.to_string();
    
    std::cout << "\t" << std::right << std::setw(4) << num << " — " //setw - минимальная ширина следующего потока вывода
                                                                    //по умолч. вывод слева и заглушки (по ум. пробелы) справа
                                                                    //std::right смещает вывод вправо
              << "\033[31m" << str[0] << "\033[0m"
              << "\033[32m" << str.substr(1) << "\033[0m" //substr делает копию от указанной позиции до начало + кол-во символов
                                                           //если не указано кол-во, то до конца строки
              << std::endl;
}


void print_float_bin (std::bitset<sizeof(float) * 8> bits, float num) { //для красивого форматированного вывода флоатов
    std::string str = bits.to_string();

    std::cout << "\t" << std::right << std::setw(5) << num << " — "
              << "\033[31m" << str[0] << "\033[0m"
              << "\033[32m" << str.substr(1, 8) << "\033[0m"
              << "\033[34m" << str.substr(9) << "\033[0m" << std::endl;
}


void print_double_bin(std::bitset<sizeof(double) * 8> bits, double num) { //для красивого форматированного вывода даблов
    std::string str = bits.to_string();
    
    std::cout << "\t" << std::right << std::setw(5) << num << " — "
              << "\033[31m" << str[0] << "\033[0m"
              << "\033[32m" << str.substr(1, 11) << "\033[0m"
              << "\033[34m" << str.substr(12) << "\033[0m" << std::endl;
}


template <typename T>
void print_manips(T num, std::bitset<sizeof(T) * 8> bits) {
    std::cout << "Манипуляции над отдельными битами.\n"
              << "Исходное число: " << num << " — " << bits << std::endl 
              << "\t& 1 к нулевому биту: " << and_bit(bits, 0, 1) << std::endl
              << "\t| 1 к первому биту: " << or_bit(bits, 1, 1) << std::endl
              << "\t^ 1 к четвёртому биту: " << xor_bit(bits, 4, 1) << std::endl
              << "\tУстановить в 1 пятый бит: " << set_bit(bits, 5) << std::endl
              << "\tСбросить в 0 второй бит: " << reset_bit(bits, 2) << std::endl
              << "\tПереключить десятый бит: " << toggle_bit(bits, 10) << std::endl << std::endl;
}


template <typename T>
void print_inverted(T num, std::bitset<sizeof(T) * 8> bits, std::bitset<sizeof(T) * 8> inverted) {
    std::cout << "\tИсходное число: " << num << " — " << bits << std::endl
              << "\tБиты после инверсии: " << inverted << std::endl << std::endl;
}