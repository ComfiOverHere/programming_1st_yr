#include <iostream>
#include <bitset>
#include <array>
#include <bit>
#include <cmath>

//-----------------------------------------------------------------------------------------------------------------------------------------

template <typename T>
std::string get_bits_to_str(T number) { //зря избегал бит_каст, надо было сразу разобраться и юзать
    int bits = sizeof(T) * 8;
    auto bytes = std::bit_cast<std::array<unsigned char, sizeof(T)>> (number); //бит_каст - делает массив битов, не меняя при этом битового представления (тип перевели, биты остались)
                                                                               //НО: НАДО, чтобы размеры типов To и From совпадали, иначе не сработает
    std::string res;
    for (int i = sizeof(T); i > 0; --i) {
        res += std::bitset<8>(bytes[i - 1]).to_string();
    }

    return res;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

std::string and_bit(std::string num_bits, int bit_num, bool val) {
    bool bit = num_bits[num_bits.size() - 1 - bit_num] == '1';

    num_bits[num_bits.size() - 1 - bit_num] =
        (bit & val) ? '1' : '0';

    return num_bits;
}

std::string or_bit(std::string num_bits, int bit_num, bool val) {
    bool bit = num_bits[num_bits.size() - 1 - bit_num] == '1';

    num_bits[num_bits.size() - 1 - bit_num] =
        (bit | val) ? '1' : '0';

    return num_bits;
}

std::string xor_bit(std::string num_bits, int bit_num, bool val) {
    bool bit = num_bits[num_bits.size() - 1 - bit_num] == '1';

    num_bits[num_bits.size() - 1 - bit_num] =
        (bit ^ val) ? '1' : '0';

    return num_bits;
}

//-----------------------------------------------------------------------------------------------------------------------------------------

int main() {

//-----------------------------------------------------------------------------------------------------------------------------------------

    float num1 = 13.2f; //f is sum evil ass fuckery with double and float
    float num2 = -13.2f;

    unsigned int bits1 = *reinterpret_cast<unsigned int*>(&num1);
    unsigned int bits2 = *reinterpret_cast<unsigned int*>(&num2);

    std::cout << std::bitset<32>(bits1) << '\n';
    std::cout << std::bitset<32>(bits2) << '\n' << std::endl;

//-----------------------------------------------------------------------------------------------------------------------------------------    

    int i = 555;
    decltype(i) k = 6;
    if (std::is_same_v<int, decltype(i)>) {
        std::cout << "Обе переменные типа int.\n";
    }
    std::cout << sizeof(decltype(i)) << std::endl << std::endl;

//-----------------------------------------------------------------------------------------------------------------------------------------

    int integ = -4;
    float floating = -2.55f;
    double doubled = -29.9;
    std::cout << get_bits_to_str(integ) << std::endl 
              << get_bits_to_str(floating) << std::endl 
              << get_bits_to_str(doubled) << std::endl << std::endl;

//-----------------------------------------------------------------------------------------------------------------------------------------

    long long bs = 195;
    std::string bs_bin = get_bits_to_str(bs);

    std::cout << bs_bin << std::endl 
              << and_bit(bs_bin, 0, 0) << std::endl
              << or_bit(bs_bin, 2, 1) << std::endl
              << xor_bit(bs_bin, 4, 1) << std::endl << std::endl;

//-----------------------------------------------------------------------------------------------------------------------------------------

    float sumshi = -3.14f;
    double sumshid = -25.959995111; //потеря точности
    std::cout << std::abs(sumshi) << std::endl << std::abs(sumshid) << std::endl;

//-----------------------------------------------------------------------------------------------------------------------------------------

    return 0;
}