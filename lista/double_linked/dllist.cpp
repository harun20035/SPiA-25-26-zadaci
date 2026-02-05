#include <iostream>

template<typename T>
class DLList {
private:
    class DLLElement {
    public:
        T value;
        DLLElement* prev;
        DLLElement* next;
        
        DLLElement(T aValue): value(aValue), prev(nullptr), next(nullptr) {}
    };

    DLLElement* head;
    DLLElement* tail;

public:
    class DLLIterator{
    public:
        DLLElement* ptr;

        DLLIterator(DLLElement* aPtr): ptr(aPtr) {}

        inline bool operator==(const DLLIterator rhs) {
            return this->ptr == rhs.ptr;
        }

        inline bool operator!=(const DLLIterator rhs) {
            return !(*this == rhs);
        }

        DLLIterator& operator++() { // ++it
            if (ptr == nullptr)
                throw std::runtime_error("Invalid pointer");
            ptr = ptr->next;
            return *this;
        }

        DLLIterator operator++(int) { // it++ (postfix)
            if (ptr == nullptr)
                throw std::runtime_error("Invalid pointer");
            
            auto temp = *this;
            ptr = ptr->next;
            return temp;
        }

        T& operator*() {
            if (ptr == nullptr)
                throw std::runtime_error("Invalid pointer");
            
            return ptr->value;
        }
    };

    DLList(): head(nullptr), tail(nullptr) {}

    ~DLList() {
        // TODO
    }

    void PushFront(T aValue) {
        DLLElement* tempElement = new DLLElement(aValue);
        if (head == nullptr) {
            head = tail = tempElement;
        } else {
            tempElement->next = head;
            head->prev = tempElement;
            head = tempElement;
        }
    }

    void PushBack(T aValue) {
        DLLElement* tempElement = new DLLElement(aValue);
        if (head == nullptr) {
            head = tail = tempElement;
        } else {
            tempElement->prev = tail;
            tail->next = tempElement;
            tail = tempElement;
        }
    }

    void Test() {
        auto p = head;
        while (p != nullptr) {
            std::cout << p->value << std::endl;
            p = p->next;
        }
    }

    DLLIterator begin() { return DLLIterator(head); }
    DLLIterator end() { return DLLIterator(nullptr); }
};

int main() {
    DLList<int> l;
    l.PushFront(10);
    l.PushFront(20);
    l.PushFront(30);
    l.PushBack(40);

    for (auto x: l) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
    // l.Test();

    auto it = l.begin();
    while (it != l.end()) {
        std::cout << *it++ << " ";
    }

    return 0;
}   