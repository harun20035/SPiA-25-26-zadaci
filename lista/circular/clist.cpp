#include <iostream>

template<typename T>
class CList {
private:
    class CLElement {
    public:
        T value;
        CLElement* prev;
        CLElement* next;
        
        CLElement(T aValue): value(aValue), prev(nullptr), next(nullptr) {}
    };

    CLElement* head;
    CLElement* tail;
    std::size_t sz;

public:
    class CLIterator{
    public:
        CLElement* ptr;

        CLIterator(CLElement* aPtr): ptr(aPtr) {}

        inline bool operator==(const CLIterator rhs) {
            return this->ptr == rhs.ptr;
        }

        inline bool operator!=(const CLIterator rhs) {
            return !(*this == rhs);
        }

        CLIterator& operator++() { // ++it
            if (ptr == nullptr)
                throw std::runtime_error("Invalid pointer");
            ptr = ptr->next;
            return *this;
        }

        CLIterator operator++(int) { // it++ (postfix)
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

    CList(): head(nullptr), tail(nullptr), sz(0) {}

    ~CList() {
        // TODO
    }


    void PushBack(T aValue) {
        CLElement* tempElement = new CLElement(aValue);
        if (head == nullptr) {
            head = tail = tempElement;
            tempElement->next = tempElement;
            tempElement->prev = tempElement;
        } else {
            tempElement->next = head;
            tempElement->prev = tail;
            tail->next = tempElement;
            head->prev = tempElement;
            tail = tempElement;
        }
        sz++;
    }

    CLIterator remove(CLIterator it) {
        CLElement* node = it.ptr;

        if (node == head && node == tail) {
            head = tail = nullptr;
            delete node;
            sz--;
            return CLIterator(nullptr);
        }

        node->prev->next = node->next;
        node->next->prev = node->prev;

        if (head == node) 
            head = node->next;

        if (tail == node) 
            tail = node->prev;

        auto ret = CLIterator(node->next);

        delete node;
        sz--;
        return ret;
    }

    std::size_t Size() { return sz; }

    CLIterator begin() { return CLIterator(head); }
    CLIterator end() { return CLIterator(nullptr); }
};

int main() {
    CList<int> l;
    for (int i = 1; i <= 41; i++)
        l.PushBack(i);

    auto it = l.begin();
    while (l.Size() > 2) {
        ++it;
        ++it;
        it = l.remove(it);
    }
    std::cout << *it++ << std::endl;
    std::cout << *it << std::endl;

    return 0;
}   