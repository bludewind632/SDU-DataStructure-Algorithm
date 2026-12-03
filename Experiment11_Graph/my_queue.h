#pragma once

#ifndef MY_QUEUE_H
#define MY_QUEUE_H

#include <stdexcept>

using namespace std;

// Queue(FILO)
template<typename T>
class my_queue
{
private:
    T* que;
    int queLength;
    int idx_front, idx_back;
    // idx_front指向首元素的前一个位置
    // idx_back指向末尾元素所在位置
    void resize() {
        // 队列长度为queLength - 1时为满队列
        T* newQue = new T[queLength * 2];
        int start = (idx_front + 1) % queLength;
        if (start <= idx_back) {
            // 没有形成环
            copy(que + start, que + idx_back + 1, newQue);
        } else {
            // 形成环
            copy(que + start, que + queLength, newQue);
            copy(que, que + idx_back + 1, newQue + queLength - start);
        }
        idx_front = 2 * queLength - 1;
        idx_back = queLength - 2;
        queLength *= 2;
        delete[] que;
        que = newQue;
    }
public:
    my_queue(int _queLength = 50) : queLength(_queLength), idx_front(0), idx_back(0) {
        que = new T[queLength];
    }
    ~my_queue() {
        delete[] que;
        queLength = 0;
        idx_front = 0; idx_back = 0;
    }
    my_queue(const my_queue<T>& other) : queLength(other.queLength) {
        que = new T[queLength];
        idx_front = other.idx_front;
        idx_back = other.idx_back;
        if (idx_front == idx_back) return;
        int start = (idx_front + 1) % queLength;
        if (start <= idx_back) {
            for (int i = start; i <= idx_back; i++) {
                que[i] = other.que[i];
            }
        } else {
            for (int i = start; i < queLength; i++) {
                que[i] = other.que[i];
            }
            for (int i = 0; i <= idx_back; i++) {
                que[i] = other.que[i];
            }
        }
    }
    my_queue& operator= (const my_queue<T>& other) {
        if (this == &other) {
            return *this;
        }
        queLength = other.queLength;
        idx_front = other.idx_front;
        idx_back = other.idx_back;
        T* newQue = new T[queLength];
        if (idx_front != idx_back) {
            int start = (idx_front + 1) % queLength;
            if (start <= idx_back) {
                for (int i = start; i <= idx_back; i++) {
                    newQue[i] = other.que[i];
                }
            } else {
                for (int i = start; i < queLength; i++) {
                    newQue[i] = other.que[i];
                }
                for (int i = 0; i <= idx_back; i++) {
                    newQue[i] = other.que[i];
                }
            }
        }
        delete[] que;
        que = newQue;
        return *this;
    }
    int size() {
        if (idx_front < idx_back) {
            return idx_back - idx_front;
        } else {
            return idx_back + queLength - idx_front;
            // (idx_back + 1) + (queLength - idx_front - 1);
        }
    }
    bool empty() { return idx_front == idx_back; }
    T& front() { return que[(idx_front + 1) % queLength]; }
    T& back() {return que[idx_back]; }
    const T& front() const { return que[(idx_front + 1) % queLength]; }
    const T& back() const {return que[idx_back]; }
    void push(T val) {
        if ((idx_back + 1) % queLength == idx_front) {
            resize();
        }
        idx_back = (idx_back + 1) % queLength;
        que[idx_back] = val;
    }
    void pop() {
        if (idx_front == idx_back) {
            throw domain_error("队列不能为空！");
        }
        idx_front = (idx_front + 1) % queLength;
        que[idx_front].~T();
    }
};

#endif // MY_QUEUE_H