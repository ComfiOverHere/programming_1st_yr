 #pragma once

 #include <bitset>
 #include <bit>
 #include <string>
 #include <array>
 #include <type_traits>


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
std::bitset<sizeof(T) * 8> get_bits(const T& num) { //переводит перему в строку битов для удобства восприятия и работы
    const std::array<unsigned char, sizeof(T)> bytes = std::bit_cast<std::array<unsigned char, sizeof(T)>> (num); //бит_каст - реинтерпретирует биты в новый тип, не меняя их
                                                                                                  //НО: НАДО, чтобы размеры типов To и From совпадали, иначе не сработает, отсюда auto
    std::bitset<sizeof(T) * 8> bits; //пос-ть битов, младший справа
    for (unsigned long long i = 0; i < sizeof(T); i++) { //темплейт, тип мб любой -> считываем по байтам
        for (int j = 0; j < 8; j++) {
            bits[i * 8 + j] = (bytes[i] >> j) & 1; //сдвигом делаем бит младшим и обнуляем остальное маской 00000001
        }
    }

    return bits;
}


template <size_t N>
std::bitset<N> and_bit(std::bitset<N> bits, int num, bool val) { //AND конкретного бита
    bits[num] = bits[num] & val;

    return bits;
}

template <size_t N>
std::bitset<N> or_bit(std::bitset<N> bits, int num, bool val) { //OR конкретного бита
    bits[num] = bits[num] | val;

    return bits;
}

template <size_t N>
std::bitset<N> xor_bit(std::bitset<N> bits, int num, bool val) { //XOR конкретного бита
    bits[num] = bits[num] ^ val;

    return bits;
}


template <size_t N>
std::bitset<N> set_bit(std::bitset<N> bits, int num) {
    const std::bitset<N> mask = std::bitset<N>(1) << num;
    
    bits|= mask;

    return bits;
}

template <size_t N>
std::bitset<N> reset_bit(std::bitset<N> bits, int num) {
    const std::bitset<N> mask = ~(std::bitset<N>(1) << num);

    bits&= mask;

    return bits;
}

template <size_t N>
std::bitset<N> toggle_bit(std::bitset<N> bits, int num) {
    std::bitset<N> mask = std::bitset<N>(1) << num;

    bits^= mask;

    return bits;
}


template <typename T, size_t N>
std::bitset<N> invert_bits(std::bitset<N> bits, const T& num) {
    std::bitset<N> mask = ~std::bitset<N>();

    if constexpr (std::is_signed_v<T>) {
        mask>>= 1;
    }

    bits^= mask;

    return bits;
}

//template <typename T> 
//T from_bits(T var, std::string bits) { //тож слишком просто. from_chars не восстановит плавающую точку никак
//    var = std::from_chars(bits.data(), bits.data() + bits.size(), var, 2);
//
//    return var;
//}