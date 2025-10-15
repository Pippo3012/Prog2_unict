#include<iostream>

using namespace std;

template<typename T>
class Node{
private:
    T data;
    Node<T> *next;
public:
    Node(T data, Node<T> *next = nullptr) : data(data), next(next) {}

    T& get_data() {return data;}
    Node<T> *get_next() const {return next;}
    void set_next(Node<T> *next) {this->next = next;}
};

class Elemento{
private:
    int clock;
    int scadenza;
public:
    Elemento(int scadenza) : clock(0), scadenza(scadenza) {}

    const int& get_clock() const {return clock;}
    const int& get_scadenza() const {return scadenza;}

    void incrementaClock() {clock++;};
    void decrementaClock() {clock--;}
    bool isScaduto() const {return clock >= scadenza;}

    friend ostream& operator<<(ostream& os, const Elemento& e){
        os << " Clock: " << e.get_clock() << ", scadenza: " << e.get_scadenza() << endl;
        return os;
    }

};

template<typename T> 
class Coda{
private:
    Node<T> *head;
public:
    Coda() : head(nullptr) {}

    ~Coda(){
        while(head){
            Node<T> *tmp = head;
            head = head->get_next();
            delete tmp;
        }
    }

    void incrementClockAll(){
        Node<T> *curr = head;
        while(curr){
            curr->get_data().incrementaClock();
            curr = curr->get_next();
        }
    }

    void rimuoviScaduti(){
        while(head && head->get_data().isScaduto()){
            Node<T> *tmp = head;
            head = head->get_next();
            delete tmp;
        }

        if(!head) return;

        Node<T> *curr = head;
        while(curr->get_next()){
            if(curr->get_next()->get_data().isScaduto()){
                Node<T> *tmp = curr->get_next();
                curr->set_next(tmp->get_next());
                delete tmp;
            }else{
                curr = curr->get_next();
            }
        }
    }

    void enqueue(const T& elemento){
        incrementClockAll();

        Node<T> *newNode = new Node<T>(elemento);
        if(!head){
            head = newNode;
        }else{
            Node<T> *curr = head;
            while(curr->get_next()){
                curr = curr->get_next();
            }
            curr->set_next(newNode);
        }
        rimuoviScaduti();
    }

    T dequeue(){
        if(!head){
            cout << "Coda vuota" << endl;
        }
        Node<T> *tmp = head;
        T value = tmp->get_data();
        head = head->get_next();
        delete tmp;
        enqueue(value);
        return value;
    }

    friend ostream& operator<<(ostream& os, const Coda& c){
        Node<T> *curr = c.head;
        while(curr){
            os << curr->get_data() << " ";
            curr = curr->get_next();
        }
        return os;
    }

};

int main(){

    Coda<Elemento> coda;

    coda.enqueue(Elemento(3));
    cout << "Dopo primo inserimento: " << coda << endl;

    coda.enqueue(Elemento(4));
    cout << "Dopo secondo inserimento: " << coda << endl;

    coda.enqueue(Elemento(2));
    cout << "Dopo secondo inserimento: " << coda << endl;

    coda.dequeue();
    cout << "Dopo dequeue" << coda << endl;

    return 0;
}