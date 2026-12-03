#include <iostream>

using namespace std;

template<typename T>
class my_array
{
private:
    T* arr;
    int arrSize;
    int arrCapacity;
    void resize() {
        T* tmp = arr;
        int sz = arrCapacity;
        arrCapacity *= 2;
        arr = new T[arrCapacity];
        for (int i = 0; i < sz; i++) {
            arr[i] = tmp[i];
        }
        delete[] tmp;
    }
public:
    my_array(int _capacity = 50) : arrSize(0), arrCapacity(_capacity) {
        arr = new T[arrCapacity];
    }
    
    // 深拷贝
    my_array(const my_array& other) : arrSize(other.arrSize), arrCapacity(other.arrCapacity) {
        arr = new T[arrCapacity];
        for (int i = 0; i < arrSize; i++) {
            arr[i] = other.arr[i];
        }
    }

    // 拷贝赋值
    my_array& operator= (const my_array& other) {
        if (this == &other) {
            return *this;
            // 避免自赋值
        }
        delete[] arr;
        arrSize = other.arrSize;
        arrCapacity = other.arrCapacity;
        arr = new T[arrCapacity];
        for (int i = 0; i < other.arrSize; i++) {
            arr[i] = other.arr[i];
        }
        return *this;
    }

    ~my_array() {
        delete[] arr;
        arrSize = 0;
        arrCapacity = 0;
    }

    void push_back(T ele) {
        arr[arrSize++] = ele;
        if (arrSize == arrCapacity) {
            resize();
        }
    }
    void pop_back() {
        arrSize--;
    }
    void clear() {
        arrSize = 0;
    }
    // void sort();
    // void sort(int* rank);
    int size() { return arrSize; }
    int size() const { return arrSize; }
    int capacity() { return arrCapacity; }
    T& operator[](int i) { return arr[i]; };
    const T& operator[](int i) const { return arr[i]; };
};
