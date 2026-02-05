#include <iostream>

template<typename T>
class Queue {

private:
    class QueueElement {
    public:
        T m_value;
        QueueElement* m_next;
        QueueElement(T value):
            m_value(value),
            m_next(nullptr) {}
        ~QueueElement() {
            std::cout << "Poziva se ~QueueElement, vrijednost = " 
                << m_value << std::endl;
        }
    };

    QueueElement* m_head;
    QueueElement* m_tail;
    std::size_t m_size;

public:
    Queue(): m_head(nullptr), m_tail(nullptr), m_size(0) {}

    Queue(const Queue& q) {
        std::cout << "copy constructor\n";

        m_head = nullptr;
        m_tail = nullptr;
        m_size = 0;

        auto t = q.m_head;
        while (t != nullptr) {
            Push(t->m_value);
            t = t->m_next;
        }
    }

    Queue& operator=(const Queue& q) {
        if (this == &q)
            return *this;

        std::cout << "assignment operator\n";

        while (!Empty())
            Pop();

        auto t = q.m_head;
        while (t != nullptr) {
            Push(t->m_value);
            t = t->m_next;
        }        

        return *this;
    }

    bool Empty() {
        return m_head == nullptr;
    }

    ~Queue() {
        std::cout << "Poziva se ~Queue" << std::endl;
        auto t = m_head;
        while (t != nullptr) {
            auto p = t;
            t = t->m_next;
            delete p;
        }

        // while (m_head != nullptr)
        //    Pop();
    }

    void Push(T value) {
        auto ptr = new QueueElement(value);

        if (m_head == nullptr) {
            m_head = ptr;
            m_tail = ptr;
        } else {
            m_tail->m_next = ptr;
            m_tail = ptr;
        }
        m_size++;
    }

    T& Front() {
        if (m_head == nullptr)
            throw std::runtime_error("Queue is empty!");

        return m_head->m_value;
    }

    T& Back() {
        if (m_tail == nullptr)
            throw std::runtime_error("Queue is empty!");

        return m_tail->m_value;
    }

    void Pop() {
        if (m_head == nullptr) 
            throw std::runtime_error("Empty queue");

        auto temp = m_head;
        m_head = m_head->m_next;
        if (m_head == nullptr)
            m_tail = nullptr;

        delete temp;

        m_size--;
    }

    std::size_t Size() { return m_size; }

    void Test() {
        auto t = m_head;
        while (t != nullptr) {
            std::cout << t->m_value << " "; 
            t = t->m_next;
        }
        std::cout << std::endl;
    }
};

int main() {
    Queue<int> q;
    q.Push(10);
    q.Push(20);
    q.Push(30);

    // std::cout << "Front = " << q.Front() << std::endl;
    // q.Front() = 123;
    // q.Back() = 234;

    q.Test();

    q.Pop();

    q.Test();

    Queue<int> p(q);
    p.Front()++;
    p.Back()++;
    p.Test();

    std::cout << q.Size() << std::endl;

    q = p;

    return 0;
}