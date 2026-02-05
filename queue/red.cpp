// Red (Misli se na queue)
#include <iostream>

using namespace std;

template<typename T>
class Queue {
private:
    class QueueElement {
       public: 
            T m_value;
            QueueElement* m_next;

            QueueElement(T value):
                m_value(value),
                m_next(nullptr)
            {}

            ~QueueElement(){}
    };

    QueueElement* m_head;
    QueueElement* m_tail;
public:
    Queue(): m_head(nullptr), m_tail(nullptr) {}

    ~Queue(){
        auto t = m_head;
        while (t != nullptr){
            auto temp = t;
            t = t->m_next;
            delete temp;
        }
    }

    void dodaj(T v){
        auto ptr = new QueueElement(v);
        if (m_head == nullptr){
            m_head = ptr;
            m_tail = ptr;
        }
        else {
            m_tail->m_next = ptr;
            m_tail = ptr;
        }
    }

    T uzmi(){
        auto element = m_head->m_value;
        auto first = m_head;
        m_head = m_head->m_next;
        delete first;
        return element;
    }

    bool prazan(){
        return m_head == nullptr;
    }

    T getTail(){
        return m_tail->m_value;
    }

    void staviNaPocetak(T v){
        if (m_head->m_value == v){
            return;
        }
        else {
            auto ptr = m_head;
            auto pointer_to_previous = &m_head;

            while (ptr != nullptr){
                if (ptr->m_next == m_tail && ptr->m_next->m_value == v){
                    m_tail = ptr;
                }
                if (ptr->m_value == v){
                    *pointer_to_previous = ptr->m_next;
                    ptr->m_next = m_head;
                    m_head = ptr;
                    return;
                }

                pointer_to_previous = &ptr->m_next;
                ptr = ptr->m_next;
            }
        }
    }

    void staviNaKraj(T v){
        if (m_tail->m_value == v){
            return;
        }
        else {
            auto ptr = m_head;
            auto pointer_to_previous = &m_head;

            while (ptr != nullptr){
                if (ptr->m_value == v){
                    if (ptr == m_tail) return;
                    else {
                        *pointer_to_previous = ptr->m_next;
                        m_tail->m_next = ptr;
                        ptr->m_next = nullptr;
                        m_tail = ptr;
                        return;
                    }
                }

                pointer_to_previous = &ptr->m_next;
                ptr = ptr->m_next;
            }
        }
    }

    friend Queue<T> operator+(Queue<T> &q1, Queue<T> &q2){
        Queue<T> result;
        auto ptr1 = q1.m_head;
        auto ptr2 = q2.m_head;

        while (ptr1 != nullptr && ptr2 != nullptr){
            result.dodaj(ptr1->m_value);
            ptr1 = ptr1->m_next;
            result.dodaj(ptr2->m_value);
            ptr2 = ptr2->m_next;
        }

        while (ptr1 != nullptr){
            result.dodaj(ptr1->m_value);
            ptr1 = ptr1->m_next;
        }

        while (ptr2 != nullptr){
            result.dodaj(ptr2->m_value);
            ptr2 = ptr2->m_next;
        }

        return result;
    }

    void Test(){
        auto t = m_head;
        while (t != nullptr){
            cout << t->m_value << " ";
            t = t->m_next;
        }

        cout << endl;
    }
};

int main(){
    Queue<int> q;
    q.dodaj(1);
    q.dodaj(3);
    q.dodaj(5);
    q.dodaj(7);
    q.dodaj(9);

    Queue<int> q2;
    q2.dodaj(2);
    q2.dodaj(4);
    q2.dodaj(6);
    q2.dodaj(8);
    q2.dodaj(10);

    Queue<int> q3 = q + q2;
    q3.Test();

    q.Test();

    //q.uzmi();
    q.staviNaKraj(1);
    q.staviNaPocetak(3);
    q.staviNaKraj(5);

    q.Test();
    cout << q.getTail() << endl;
    return 0;
}