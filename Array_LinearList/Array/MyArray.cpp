
#include <iostream>
#include <stdexcept>

using namespace std;

template<typename T>
class LinearList
{
public:
    virtual ~LinearList() {};
    virtual bool empty() const = 0;
    virtual int size() const = 0;
    virtual const T& get(int index) const = 0;
    virtual T& get(int index) = 0;
    virtual int indexOf(const T& element) const = 0;
    virtual void insert(int index, const T& element) = 0;
    virtual void erase(int index) = 0;
    virtual void output(ostream& out) const = 0;
};

// array doubling(数组倍增)
template<typename T>
void changeLength(T* arr, int oldLength, int newLength) {
    // parameter check
    if (newLength < 0) {
        throw invalid_argument("new length have to be >= 0");
    }

    T* tmp = new T[newLength];
    // copy (can't out of range)
    int length = min(oldLength, newLength);
    copy(arr, arr + length, tmp);
    delete[] arr;
    arr = tmp;
}

template<typename T>
class ArrayList : public LinearList<T>
{
public:

    ArrayList(int initialCapacity = 100) : arrCapacity(100), arrSize(0) {
        arr = new T[arrCapacity];
    }
    ~ArrayList() {
        delete[] arr;
    }

    bool empty() const {
        return arrSize == 0;
    }
    int size() const {
        return arrSize;
    }
    int capacity() const {
        return arrCapacity;
    }

    T& get(int index);
    const T& get(int index) const;
    int indexOf(const T& element) const;
    void insert(int index, const T& element);
    void erase(int index);
    void output(ostream& out);

    friend void operator<< (ostream& out, const ArrayList<T>& list);

private:
    void checkIndex(int index) const {
        if (index < 0 || index >= arrSize) {
            ostringstream ss;
            ss << index << " is out of range!\n";
            throw out_of_range(ss.str());
        }
    }
    T* arr;
    int arrCapacity;
    int arrSize;
};

template<typename T>
T& get(int index) {
    checkIndex(index);
}

// 未遂