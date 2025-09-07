#include <iostream>
using namespace std;

template<typename Q>
struct Nodo{
    Q value;
    Nodo<Q>* next;

    Nodo():value(), next(nullptr){}
    Nodo(Q _value): value(_value), next(nullptr){};
};

template<typename T>
class List{
    private:
        Nodo<T>* head;

    public:
        List():head(nullptr){}

        List(T value){
            head = new Nodo<T>(value);
        }

        T front(){
            if(head==nullptr) return T();
            return head->value;
        }

        T back(){
            if(head==nullptr) return T();

            Nodo<T>* temp = head;
            while(temp->next!=nullptr){
                temp = temp->next;
            }
            return temp->value;
        }

        void push_front(T value){
            Nodo<T>* nuevo = new Nodo<T>(value);
            nuevo->next = head;
            head = nuevo;
        }

        void push_back(T value){
            Nodo<T>* nuevo = new Nodo<T>(value);

            if(head==nullptr){
                head = nuevo;
            }
            else{
                Nodo<T>* temp = head;

                while(temp->next!=nullptr){
                    temp = temp->next;
                }
                temp->next = nuevo;
            }
        }

        T pop_front(){
            if(head==nullptr) return T();
            else{
                T num = head->value;
                Nodo<T>* temp = head;
                head = head->next;
                delete temp;
                return num;
            }
        }

        T pop_back(){
            T num;
            if(head==nullptr) return T();
            else if(head->next==nullptr){
                num = head->value;
                delete head;
                head = nullptr;
                return num;
            }
            else{
                Nodo<T>* temp = head;
                while(temp->next->next!=nullptr){
                    temp = temp->next;
                }
                num = temp->next->value;
                delete temp->next;
                temp->next = nullptr;
                return num;
            }
        }

        T operator [] (int pos){
            if(pos > size()-1) return T();
            else{
                Nodo<T>* temp = head;
                for(int i=0;i<pos;i++){
                    temp = temp->next;
                }
                return temp->value;
            }
        }

        bool empty(){
            return (head==nullptr);
        }

        int size(){
            int num = 0;
            Nodo<T>* temp = head;
            while(temp!=nullptr){
                temp = temp->next;
                num++;
            }
            return num;
        }

        void clear(){
            Nodo<T>* temp = head;
            while(head!=nullptr){
                head = head->next;
                delete temp;
                temp = head;
            }
        }

        void sort(){
            if (!head) return;
            bool swaped = true;

            while (swaped) {
                swaped = false;
                Nodo<T>* temp = head;

                while (temp->next) {
                    if (temp->value > temp->next->value) {
                        swap(temp->value, temp->next->value);
                        swaped = true;
                    }
                    temp = temp->next;
                }
            }
        }

        void reverse(){
            if(head == nullptr || head->next==nullptr) return;

            Nodo<T>* prev = nullptr;
            Nodo<T>* actual = head;
            Nodo<T>* sig = head;

            while(actual!=nullptr){
                sig = actual->next;
                actual->next = prev;
                prev = actual;
                actual = sig;
            }
            head = prev;
        }
};
