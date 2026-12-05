#include "bit_manips.h"
#include "prints.h"

#include <limits>

//====================================================================================================================================================================

int main() {

    //1. Вывести размеры типов в байтах: bool, char, short int, int, long int, float, double, long double (где применимо).
    print_sizes();

//====================================================================================================================================================================

    //2. Вывести двоичное представление целого числа (все разряды), визуально обозначив знаковый разряд и значащие разряды отступами или цветом.
    int int1 = 666;
    int int2 = -666;

    std::string bits_i1 = get_bits(int1);
    std::string bits_i2 = get_bits(int2);

    std::cout << "Вывод целых чисел в бинарном виде (прямой код):\n";
    print_int_bin(bits_i1, int1);
    print_int_bin(bits_i2, int2);
    std::cout << std::endl;
//====================================================================================================================================================================

    //3. Вывести двоичное представление float, обозначив знаковый бит, поле порядка и поле мантиссы.
    float float1 = 3.14f;
    float float2 = -2.5f;
    float f_denorm = 0.000000001f;
    float f_zero = 0.0f;
    float f_inf = -std::numeric_limits<float>::infinity();
    
    std::string bits_f1 = get_bits(float1);
    std::string bits_f2 = get_bits(float2);
    std::string bits_f_denorm = get_bits(f_denorm);
    std::string bits_f_zero = get_bits(f_zero);
    std::string bits_f_inf = get_bits(f_inf);

    std::cout << "Вывод float чисел в бинарном виде:\n";
    print_float_bin(bits_f1, float1);
    print_float_bin(bits_f2, float2);
    print_float_bin(bits_f_denorm, f_denorm);
    print_float_bin(bits_f_zero, f_zero);
    print_float_bin(bits_f_inf, f_inf);
    std::cout << "Первое число - знак (1 = -, 0 = +);\n"
              << "второе - мантисса (экспонента + 127, т.е. целая часть = нормализованное число (с одной 1 перед запятой) * 2^(мантисса - 127));\n"
              << "третье - дробная часть (вычисляется умножением дробной части в 10 СС на 2 до получения 1 или зацикливания).\n\n";

//====================================================================================================================================================================

    //4. Вывести двоичное представление double с той же разметкой (задание повышенной сложности).
    double double1 = 3.14;
    double double2 = -2.5;
    double d_denorm = 0.000000001;
    double d_zero = 0.0;
    double d_inf = std::numeric_limits<double>::infinity();
    
    std::string bits_d1 = get_bits(double1);
    std::string bits_d2 = get_bits(double2);
    std::string bits_d_denorm = get_bits(d_denorm);
    std::string bits_d_zero = get_bits(d_zero);
    std::string bits_d_inf = get_bits(d_inf);

    std::cout << "Вывод double чисел в бинарном виде:\n";
    print_double_bin(bits_d1, double1);
    print_double_bin(bits_d2, double1);
    print_double_bin(bits_d_denorm, d_denorm);
    print_double_bin(bits_d_zero, d_zero);
    print_double_bin(bits_d_inf, d_inf);
    std::cout << "Первое число - знак (1 = -, 0 = +);\n"
              << "второе - мантисса (экспонента + 1023, т.е. целая часть = нормализованное число (с одной 1 перед запятой) * 2^(мантисса - 1023));\n"
              << "третье - дробная часть (вычисляется умножением дробной части в 10 СС на 2 до получения 1 или зацикливания).\n\n";

//====================================================================================================================================================================

    //5. Реализовать изменение произвольного бита в введённом числе (для всех типов) с использованием логических операций (&, |, ^, <<, >>).
    short showcase = 20;
    std::string showcase_bin = get_bits(showcase);

    print_manips(showcase, showcase_bin);

//====================================================================================================================================================================

    //6. Индивидуальное задание (на выбор студента). Инверсия битов. Инвертировать все биты числа.
    float inv = 99.99f;
    std::string inv_bits = get_bits(inv);
    std::string inv_bits_inverted = invert_bits(inv_bits);

    print_inverted(inv, inv_bits, inv_bits_inverted);

//====================================================================================================================================================================

    return 0;
}