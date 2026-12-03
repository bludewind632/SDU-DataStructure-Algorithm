#ifndef LINEARLIST_H
#define LINEARLIST_H

#include <iostream>

using std::size_t;

template<typename T>
class LinearList
{
public:
    virtual ~LinearList() {};
    virtual bool empty() const = 0;
    virtual size_t size() const = 0;
    virtual const T& get(int indexOfNode) const = 0;
    virtual T& get(int indexOfNode) = 0;
    virtual int indexOf(const T& element) const = 0;
    virtual void insert(int indexOfNode, const T& element) = 0;
    virtual void erase(int indexOfNode) = 0;
    virtual void output(std::ostream& out) const = 0;
};
#endif // LINEARLIST_H