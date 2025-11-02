//
// Created by Александр on 02.10.2025.
//

#ifndef UNTITLED_COMPLEX_NUMBER_H
#define UNTITLED_COMPLEX_NUMBER_H
#include <cstdint>
#include <iostream>
#include <string>


class Complex_Number {
    private:
    char complex_numer_i;
    int real_number_a1;
    int real_number_a2;
    int imaginary_num_b1;
    int imaginary_num_b2;
    public:
    Complex_Number(int a1, int a2, int b1, int b2):
    real_number_a1(a1),real_number_a2(a2),imaginary_num_b1(b1), imaginary_num_b2(b2){this->complex_numer_i = 'i';};
    ~Complex_Number() = default;

    std::string sum_of_complex_number() const;
    std::string minus_complex_number() const;
    void get_complex_number() const;

};

inline std::string Complex_Number::sum_of_complex_number() const {
    int real_sum = real_number_a1 + real_number_a2;
    int imaginary_sum =  imaginary_num_b1 + imaginary_num_b2;
    int result = real_sum + imaginary_sum;
    return (std::to_string(result))+complex_numer_i;
}

inline std::string Complex_Number::minus_complex_number() const {
    int real_sum = real_number_a1 - real_number_a2;
    int imaginary_sum =  imaginary_num_b1 - imaginary_num_b2;
    int result = real_sum - imaginary_sum;
    return (std::to_string(result))+complex_numer_i;
}

inline void Complex_Number::get_complex_number() const {
    std::cout << "Твои комплексные числа " << real_number_a1 << " " << imaginary_num_b1 << " " << real_number_a2 <<
            " " << imaginary_num_b2 << std::endl;
}




#endif //UNTITLED_COMPLEX_NUMBER_H