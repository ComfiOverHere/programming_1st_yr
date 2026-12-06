#include <limits>
#include <locale> //крч надоело бодаться с кодировкой

#include "bit_manips.h"
#include "prints.h"

//====================================================================================================================================================================

int main() {

    std::setlocale(LC_ALL, "ru_RU.UTF-8"); //для норм вывода в консоль кириллицы

    //1. Вывести размеры типов в байтах: bool, char, short int, int, long int, float, double, long double (где применимо).
    print_sizes();

//====================================================================================================================================================================

    //2. Вывести двоичное представление целого числа (все разряды), визуально обозначив знаковый разряд и значащие разряды отступами или цветом.
    constexpr int int1 = 666;
    constexpr int int2 = -666;

    const std::bitset<sizeof(int) * 8> bits_i1 = get_bits(int1); //в С++20 bitset не constexpr :(
    const std::bitset<sizeof(int) * 8> bits_i2 = get_bits(int2);

    std::cout << "Вывод целых чисел в бинарном виде (доп. код):\n";
    print_int_bin(bits_i1, int1);
    print_int_bin(bits_i2, int2);
    std::cout << "Примечание: для перевода отрицательных чисел из доп. кода в прямой вычитаем 1 и инвертируем все биты, кроме знакового.\n"
    << "Доп. код положительных чисел равен их прямому коду.\n" << std::endl;
//====================================================================================================================================================================

    //3. Вывести двоичное представление float, обозначив знаковый бит, поле порядка и поле мантиссы.
    constexpr float float1 = 3.14f;
    constexpr float float2 = -2.5f;
    constexpr float f_denorm = 0.000000001f;
    constexpr float f_zero = 0.0f;
    constexpr float f_inf = -std::numeric_limits<float>::infinity();
    
    const std::bitset<sizeof(float) * 8> bits_f1 = get_bits(float1);
    const std::bitset<sizeof(float) * 8> bits_f2 = get_bits(float2);
    const std::bitset<sizeof(float) * 8> bits_f_denorm = get_bits(f_denorm);
    const std::bitset<sizeof(float) * 8> bits_f_zero = get_bits(f_zero);
    const std::bitset<sizeof(float) * 8> bits_f_inf = get_bits(f_inf);

    std::cout << "Вывод float чисел в бинарном виде:\n";
    print_float_bin(bits_f1, float1);
    print_float_bin(bits_f2, float2);
    print_float_bin(bits_f_denorm, f_denorm);
    print_float_bin(bits_f_zero, f_zero);
    print_float_bin(bits_f_inf, f_inf);
    std::cout << "Первое число - знак (1 = -, 0 = +);\n"
              << "второе - экспонента/порядок + сдвиг (тут 127. целая часть = нормализованное число (с одной 1 перед запятой) * 2^(экспонента - 127));\n"
              << "третье - мантисса (вычисляется умножением дробной части в 10 СС на 2 до получения 1 или зацикливания).\n\n";

//====================================================================================================================================================================

    //4. Вывести двоичное представление double с той же разметкой (задание повышенной сложности).
    constexpr double double1 = 3.14;
    constexpr double double2 = -2.5;
    constexpr double d_denorm = 0.000000001;
    constexpr double d_zero = 0.0;
    constexpr double d_inf = std::numeric_limits<double>::infinity();
    
    const std::bitset<sizeof(double) * 8> bits_d1 = get_bits(double1);
    const std::bitset<sizeof(double) * 8> bits_d2 = get_bits(double2);
    const std::bitset<sizeof(double) * 8> bits_d_denorm = get_bits(d_denorm);
    const std::bitset<sizeof(double) * 8> bits_d_zero = get_bits(d_zero);
    const std::bitset<sizeof(double) * 8> bits_d_inf = get_bits(d_inf);

    std::cout << "Вывод double чисел в бинарном виде:\n";
    print_double_bin(bits_d1, double1);
    print_double_bin(bits_d2, double2);
    print_double_bin(bits_d_denorm, d_denorm);
    print_double_bin(bits_d_zero, d_zero);
    print_double_bin(bits_d_inf, d_inf);
    std::cout << "Первое число - знак (1 = -, 0 = +);\n"
              << "второе - экспонента/порядок + свдиг (тут 1023. целая часть = нормализованное число (с одной 1 перед запятой) * 2^(экспонента - 1023));\n"
              << "третье - мантисса (вычисляется умножением дробной части в 10 СС на 2 до получения 1 или зацикливания).\n\n";

//====================================================================================================================================================================

    //5. Реализовать изменение произвольного бита в введённом числе (для всех типов) с использованием логических операций (&, |, ^, <<, >>).
    constexpr short showcase = 20;

    const std::bitset<sizeof(short) * 8> showcase_bin = get_bits(showcase);

    print_manips(showcase, showcase_bin);

//====================================================================================================================================================================

    //6. Индивидуальное задание. Инверсия битов. Инвертировать все биты числа.
    constexpr float sf_inv = 99.99f;
    constexpr unsigned int ui_inv = 420;

    const std::bitset<sizeof(float) * 8> sf_inv_bits = get_bits(sf_inv);
    const std::bitset<sizeof(unsigned int) * 8> ui_inv_bits = get_bits(ui_inv);

    const std::bitset<sizeof(float) * 8> sf_inv_bits_inverted = invert_bits(sf_inv_bits, sf_inv);
    const std::bitset<sizeof(unsigned int) *8> ui_inv_bits_inverted = invert_bits(ui_inv_bits, ui_inv);

    std::cout << "Инверсия всех значащих битов числа.\n"
              << "signed float:\n";  
    print_inverted(sf_inv, sf_inv_bits, sf_inv_bits_inverted);
    std::cout << "unsigned int:\n";
    print_inverted(ui_inv, ui_inv_bits, ui_inv_bits_inverted);

//====================================================================================================================================================================

    return 0;
}