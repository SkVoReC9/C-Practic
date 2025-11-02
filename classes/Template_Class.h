//
// Created by Александр on 02.10.2025.
//

#ifndef UNTITLED_TEMPLATE_CLASS_H
#define UNTITLED_TEMPLATE_CLASS_H
#include <iostream>
#include <ostream>
#include <vector>

template <typename T>
class Template_Class {
private:
    std::vector<T> array;
public:
    Template_Class(const int n) {this->array.reserve(n); };
    ~Template_Class() = default;

    T& operator[](int index) {return this->array[index];};
    int getSize() const {return array.size();};

    void add(const T& elem);
    T& get_elem(int index);
    void clear();
    void removeAt(int index);

};

template<typename T>
void Template_Class<T>::add(const T& elem) {
    if (array.size()==array.capacity()) {
        array.reserve(array.capacity()>0? array.capacity()*2:1);
    }
    array.push_back(elem);
}

template<typename T>
T &Template_Class<T>::get_elem(const int index) {
    if (index<0 || index>array.size()) {
        throw std::out_of_range("Index is out of range");
    }
    return array[index];
}

template<typename T>
void Template_Class<T>::clear() {
    array.clear();
}

template<typename T>
void Template_Class<T>::removeAt(int index) {
    if (index<0 || index>array.size()) {
        throw std::out_of_range("Index is out of range");
    }
    std::cout << "Удален элемент: "<<array[index] << std::endl;
    array.erase(array.begin()+index);
}


#endif //UNTITLED_TEMPLATE_CLASS_H