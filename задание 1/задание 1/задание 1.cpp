#include <iostream>
using namespace std;

class Permutation {
private:
    unsigned int size;
    unsigned int* perm;

public:
    // конструкторы
    Permutation(unsigned int n = 0) : size(n) {
        perm = new unsigned int[size];
        for (unsigned int i = 0; i < size; i++) {
            perm[i] = i+1;
        }
    }

    Permutation(unsigned int n, unsigned int* arr) : size(n) {

        perm = new unsigned int[size];
        for (unsigned int i = 0; i < size; i++) {
            perm[i] = arr[i];

        }
    }

    // деструктор
    ~Permutation() {
        delete[] perm;
    }

    // следующая перестановка
    void next() {
        unsigned int i = size - 1;
        while (i > 0 && perm[i - 1] >= perm[i]) {
            i--;
        }
        if (i == 0) {
            return;
        }

        unsigned int j = size - 1;
        while (perm[j] <= perm[i - 1]) {
            j--;
        }

        swap(perm[i - 1], perm[j]);

        j = size - 1;
        while (i < j) {
            swap(perm[i], perm[j]);
            i++;
            j--;
        }
    }
    // предыдущая перестановка
    void prev() {
        unsigned int i = size - 1;
        while (i > 0 && perm[i - 1] < perm[i]) {
            i--;
        }

        if (i == 0) {
            // это наименьшая перестановка, возвращаем ее в виде стандартной перестановки 0, 1, ..., n-1
            for (unsigned int k = 0; k < size; k++) {
                perm[k] = k;
            }
        }
        else {
            // находим наибольший j > i такой, что perm[j] < perm[i-1]
            unsigned int j = size - 1;
            while (perm[j] >= perm[i - 1]) {
                j--;
            }

            // меняем perm[i-1] и perm[j] местами
            swap(perm[i - 1], perm[j]);

            // переставляем элементы с порядковыми номерами от i до size-1 в обратном порядке
            unsigned int left = i, right = size - 1;
            while (left < right) {
                swap(perm[left], perm[right]);
                left++;
                right--;
            }
        }
    }

    // операторы сравнения
    bool operator<(const Permutation& other) const {
        for (unsigned int i = 0; i < size; i++) {
            if (perm[i] < other.perm[i]) return true;
            if (perm[i] > other.perm[i]) return false;
        }
        return false;
    }

    bool operator>(const Permutation& other) const {
        return other < *this;
    }

    bool operator==(const Permutation& other) const {
        for (unsigned int i = 0; i < size; i++) {
            if (perm[i] != other.perm[i]) return false;
        }
        return true;
    }

    bool operator!=(const Permutation& other) const {
        return !(*this == other);
    }

    bool operator<=(const Permutation& other) const {
        return *this < other || *this == other;
    }

    bool operator>=(const Permutation& other) const {
        return *this > other || *this == other;
    }
    // оператор ++ -- и умножение
    Permutation operator*(const Permutation& other) {
        size = other.size;
        unsigned int* result = new unsigned int[size];
        for (unsigned int i = 0; i < size; i++) {
            result[i] = other.perm[perm[i]];
        }
        Permutation ans(size, result);
        delete[] result;
        return ans;
    }
    Permutation& operator++() {
        next();
        return *this;
    }
    Permutation& operator--() {
        prev();
        return *this;
    }
    // вывод перестановки
    void print() const {
        for (unsigned int i = 0; i < size; i++) {
            cout << perm[i] << " ";
        }
        cout << '\n';
    }
};
int main() {
    unsigned int arr1[] = { 3,2,1,0 };
    unsigned int arr2[] = { 1,2,0,3 };

    Permutation p1(4, arr1);
    Permutation p2(4, arr2);

 
    Permutation p3 = p1 * p2;


    cout << "p1: ";
    p1.print();
    cout << '\n';
    cout << "p2: ";
    p2.print();
    cout << '\n';
    cout << "p3=(p1*p2): ";
    p3.print();
    cout << '\n';
    cout << "++p3: ";
    ++p3;
    cout << '\n';
    p3.print();
  
    if (p1 < p2) {
        cout << "p1 < p2" << '\n';
    }
    else {
        cout << "p1 >= p2" << '\n';
    }

    if (p2 > p3) {
        cout << "p2 > p3" << '\n';
    }
    else {
        cout << "p2 <= p3" << '\n';
    }
    cout << '\n';

    p1.prev();
    cout << "prev p1: ";
    p1.print();
    cout << '\n';
    p2.next();
    cout << "next p2: ";
    p2.print();
    cout << '\n';


}