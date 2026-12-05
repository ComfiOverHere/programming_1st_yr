 #pragma once

 #include <bitset>
 #include <bit>
 #include <string>
 #include <array>


 //template <typename T> //это более простая реализация, не оч работает с плавающей точкой
//std::string get_bits(T num) {
//    std::bitset<sizeof(T) * 8> bits_indir(std::abs(num)); //отрицательное число в обратном коде
//                                                          //легче взять по модулю и поставить старший бит в минус
//    std::string bits = bits_indir.to_string(); //to_string переворачивает обратно в привычный формат записи - слева направо
//                                               //на случай если комп архитектура little endian
//    if (num < 0) {
//        bits[0] = '1';
//    }
//
//    return bits;
//}


template <typename T>
std::string get_bits(T num) { //переводит перему в строку битов для удобства восприятия и работы
    auto bytes = std::bit_cast<std::array<char, sizeof(T)>> (num); //бит_каст - делает массив битов, при этом не меняет битового представления
                                                                   //(тип перевели, биты остались)
                                                                   //НО: НАДО, чтобы размеры типов To и From совпадали, иначе не сработает, отсюда auto
    std::string res;
    for (int i = sizeof(T); i > 0; i--) { //темплейт, тип мб любой -> считываем по байтам
        res+= std::bitset<8>(bytes[i - 1]).to_string();
    }

    return res;
}


std::string and_bit(std::string num_bits, int bit_num, bool val) { //AND конкретного бита
    bool bit = num_bits[num_bits.size() - 1 - bit_num] == '1';

    num_bits[num_bits.size() - 1 - bit_num] = (bit & val) ? '1' : '0';

    return num_bits;
}


std::string or_bit(std::string num_bits, int bit_num, bool val) { //OR конкретного бита
    bool bit = num_bits[num_bits.size() - 1 - bit_num] == '1';

    num_bits[num_bits.size() - 1 - bit_num] = (bit | val) ? '1' : '0';

    return num_bits;
}


std::string xor_bit(std::string num_bits, int bit_num, bool val) { //XOR конкретного бита
    bool bit = num_bits[num_bits.size() - 1 - bit_num] == '1';

    num_bits[num_bits.size() - 1 - bit_num] = (bit ^ val) ? '1' : '0';

    return num_bits;
}


std::string set_bit(std::string bits, int bit_num) {
    bits[bits.size() - 1 - bit_num] = '1';

    return bits;
}


std::string reset_bit(std::string bits, int bit_num) {
    bits[bits.size() - 1 - bit_num] = '0';

    return bits;
}


std::string toggle_bit(std::string bits, int bit_num) {
    bits[bits.size() - bit_num - 1] = (bits[bits.size() - bit_num - 1] == '0') ? '1' : '0';

    return bits;
}


std::string invert_bits(std::string src) {
    for (int i = 0; i < src.size(); i++) {
        src[i] = (src[i] == '0') ? '1' : '0';
    }

    return src;
}

//template <typename T> 
//T from_bits(T var, std::string bits) { //тож слишком просто. from_chars не восстановит плавающую точку никак
//    var = std::from_chars(bits.data(), bits.data() + bits.size(), var, 2);
//
//    return var;
//}