// 通讯录创建及操作
// 线性表的数组描述

#include <iostream>
#include <stdexcept>

using namespace std;

struct ContactPerson 
{
    string name;
    string telephone_number;
    int grade_class;
    int dormitory;

    ContactPerson() =default;
    ContactPerson(string _name, string _tele, int _grl, int _dorm) :
    name(_name), telephone_number(_tele), grade_class(_grl), dormitory(_dorm) {}

    ContactPerson(const ContactPerson& cp) {
        name = cp.name;
        telephone_number = cp.telephone_number;
        grade_class = cp.grade_class;
        dormitory = cp.dormitory;
    }

    ContactPerson& operator= (const ContactPerson& cp) {
        name = cp.name;
        telephone_number = cp.telephone_number;    
        grade_class = cp.grade_class;    
        dormitory = cp.dormitory;    
        return *this;
    }
    
};

class AddressBook
{
public:

    AddressBook(int initialCapacity = 100) : arrCapacity(initialCapacity), arrSize(0)
    {
        arr = new ContactPerson[arrCapacity];
    }
    // 0.插入
    void insert(string name, string tele, int grl, int dorm) {
        arr[arrSize++] = ContactPerson(name, tele, grl, dorm);
        if (arrSize == arrCapacity) resize();
    }

    // 1.删除
    void erase(string name) {
        for (int i = 0; i < arrSize; i++) {
            if (arr[i].name == name) {
                for (int j = i + 1; j < arrSize; j++) {
                    arr[j - 1] = arr[j];
                }
                arrSize--;
                return;
            }
        }
        throw invalid_argument("Not Found!");
    }

    // 2.修改
    void reset(string name) {
        for (int i = 0; i < arrSize; i++) {
            if (arr[i].name == name) {
                int id;
                cin >> id;
                if (id == 1) {
                    string tele;
                    cin >> tele;
                    arr[i].telephone_number = tele;
                } else if (id == 2) {
                    int grl;
                    cin >> grl;
                    arr[i].grade_class = grl;
                } else if (id == 3) {
                    int dorm;
                    cin >> dorm;
                    arr[i].dormitory = dorm;
                } else {
                    cout << id << " is not valid!" << endl;
                }
                return;
            }
        }
        throw invalid_argument("Not Found!");
    }

    // 3.查找姓名, 输出1或0
    int search(string name) {
        for (int i = 0; i < arrSize; i++) {
            if (arr[i].name == name) {
                return 1;
            }
        }
        return 0;
    }
    // 4.同一班级所有宿舍号的异或
    int nonsense(int grl) {
        int sum = 0;
        for (int i = 0; i < arrSize; i++) {
            if (arr[i].grade_class == grl) {
                sum ^= arr[i].dormitory;
            }
        }
        return sum;
    }

private:
    void resize() {
        ContactPerson* tmp = arr;
        int sz = arrCapacity;

        arrCapacity *= 2;
        
        arr = new ContactPerson[arrCapacity];
        for (int i = 0; i < sz; i++) {
            arr[i] = tmp[i];
        }
        delete[] tmp;
    }

    ContactPerson* arr;
    int arrCapacity;
    int arrSize;
};

void process(int n) {
    int* menu = new int[n];
    int* output = new int[n];
    AddressBook book;
    int idx = 0;
    string name, tele;
    int grl, dorm;
    for (int i = 0; i < n; i++) {
        cin >> menu[i];
        if (menu[i] == 0) {
            cin >> name >> tele >> grl >> dorm;
            book.insert(name, tele, grl, dorm);
        } else if (menu[i] == 1) {
            cin >> name;
            book.erase(name);
        } else if (menu[i] == 2) {
            cin >> name;
            book.reset(name);
        } else if (menu[i] == 3) {
            cin >> name;
            output[idx++] = book.search(name);
        } else if (menu[i] == 4) {
            cin >> grl;
            output[idx++] = book.nonsense(grl);
        }
    }
    for (int i = 0; i < idx; i++) {
        cout << output[i] << endl;
    }
}

int main() {
    AddressBook book;

    int n = 0;
    cin >> n;

    process(n);

    return 0;
}