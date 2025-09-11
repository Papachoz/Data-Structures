#include <iostream>
using namespace std;

template<typename Q>
struct Nodo{
    Q value;
    Nodo<Q>* prev;
    Nodo<Q>* next;

    Nodo():value(Q()), prev(this), next(this){}
    Nodo(Q _value): value(_value), prev(nullptr), next(nullptr){}
};

template<typename T>
class Circular_List{
    private:
        Nodo<T>* head;
    public:
        Circular_List(): head(new Nodo<T>()){}

        Circular_List(T value){
            head = new Nodo<T>();
            Nodo<T>* nuevo = new Nodo<T>(value);
            head->prev->next = nuevo;
            nuevo->prev = head->prev;
            nuevo->next = head;
            head->prev = nuevo;
        }

        T front(){
            if(head->next!=head){
                return head->next->value;
            }
            return T();
        }

        T back(){
            if(head->prev!=head){
                return head->prev->value;
            }
            return T();
        }

        void push_front(T value){
            Nodo<T>* nuevo = new Nodo<T>(value);
            if(head->next!=head){
                head->next->prev = nuevo;
                nuevo->next = head->next;
                nuevo->prev = head;
                head->next = nuevo;
            }
            else{
                nuevo->prev = head;
                nuevo->next = head;
                head->next = nuevo;
                head->prev = nuevo;
            }
        }

        void push_back(T value){
            Nodo<T>* nuevo = new Nodo<T>(value);
            head->prev->next = nuevo;
            nuevo->prev = head->prev;
            nuevo->next = head;
            head->prev = nuevo;
        }

        T pop_front(){
            if(head->next==head){
                return T();
            }
            else if(head->next->next==head){
                T num;
                Nodo<T>* temp = head->next;
                num = temp->value;
                head->next = head;
                head->prev = head;
                delete temp;
                return num;
            }
            else{
                T num;
                Nodo<T>* temp = head->next;
                head->next = temp->next;
                temp->next->prev = head;
                num = temp->value;
                delete temp;
                return num;
            }
        }

        T pop_back(){
            if(head->prev==head){
                return T();
            }
            else if(head->prev->prev==head){
                T num;
                Nodo<T>* temp = head->prev;
                head->prev = head;
                head->next = head;
                num = temp->value;
                delete temp;
                return num;
            }
            else{
                T num;
                Nodo<T>* temp = head->prev;
                head->prev = temp->prev;
                temp->prev->next = head;
                num = temp->value;
                delete temp;
                return num;
            }
        }

        void insert(T value, int pos){
            if(pos < 0 || pos > size()) return;

            Nodo<T>* nuevo = new Nodo<T>(value);
            Nodo<T>* temp = head;

            for(int i = 0; i < pos; i++){
                temp = temp->next;
            }

            nuevo->next = temp->next;
            nuevo->prev = temp;
            temp->next->prev = nuevo;
            temp->next = nuevo;
        }

        void remove(int pos){
            if(pos < 0 || pos >= size()) return;

            Nodo<T>* temp = head->next;
            for(int i = 0; i < pos; i++){
                temp = temp->next;
            }

            temp->prev->next = temp->next;
            temp->next->prev = temp->prev;
            delete temp;
        }

        T operator[](int pos){
            if(pos < 0 || pos >= size()) return T();

            Nodo<T>* temp = head->next;
            for(int i = 0; i < pos; i++){
                temp = temp->next;
            }
            return temp->value;
        }

        bool empty(){
            return head->next==head;
        }

        int size(){
            int sz = 0;
            Nodo<T>* temp = head->next;
            while(temp!=head){
                sz++;
                temp = temp->next;
            }
            return sz;
        }

        void clear(){
            Nodo<T>* temp = head->next;
            while(temp != head){
                Nodo<T>* borrar = temp;
                temp = temp->next;
                delete borrar;
            }
            head->next = head;
            head->prev = head;
        }

        void reverse(){
            Nodo<T>* temp = head;
            Nodo<T>* actual = head;

            while(true){
                Nodo<T>* cambio = actual->next;
                actual->next = actual->prev;
                actual->prev = cambio;
                actual = cambio;               
                if(actual == head) break;
            }
        }

        void imprimir(){
            Nodo<T>* temp = head->next;
            while(temp!=head){
                cout << temp->value << " ";
                temp = temp->next;
            } cout << endl;
        }
};