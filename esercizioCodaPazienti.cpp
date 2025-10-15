#include <iostream>

using namespace std;

class Patient{
private:
    int id;
    string name;
    string condition;
public:
    Patient(int id, string name, string condition) : id(id), name(name), condition(condition) {}

    virtual ~Patient() {}

    const int& get_id() const {return id;}
    const string& get_name() const {return name;}
    const string& get_condition() const {return condition;}

    void set_id(int id) {this->id = id;}
    void set_condition(string condition) {this->condition = condition;}

    void stampa() const {
        cout << "ID: " << get_id()
        << " " << " Name: " << get_name()
        << " " << ", condition: " << get_condition() << endl; 
    }
}; 

template<typename T>
class Node{
private:
    T data;
    Node<T> *next;
public:
    Node(T data, Node<T> *next) : data(data), next(next) {}

    T get_data() const {return data;}
    Node<T> *get_next() const {return next;}
    void set_next(Node<T> *next) {this->next = next;}

};

template<typename T>
class Queue{
private:
    Node<T> *head;
    Node<T> *tail;
public:
    Queue() : head(nullptr), tail(nullptr) {}

    bool isEmpty() const {return head == nullptr;}

    ~Queue(){
        while(!isEmpty()){
            dequeue();
        }
    }

    void enqueue(T data){
        Node<T> *newNode = new Node<T>(data, nullptr);
        if(isEmpty()){
            tail = head = newNode;
        }else{
            tail->set_next(newNode);
            tail = newNode;
        }
    }

    T dequeue(){
        if(isEmpty()){
            return nullptr;
        }
        Node<T> *tmp = head;
        T value = tmp->get_data();
        head = head->get_next();
        if(head == nullptr){
            tail = nullptr;
        }
        delete tmp;
        return value;
    }

    void enqueuePriority(T data){
        Queue<T> tmp;

        int moves = 3;
        while(!isEmpty() && moves > 0){
            tmp.enqueue(dequeue());
            moves--;
        }

        enqueue(data);

        while(!tmp.isEmpty()){
            enqueue(tmp.dequeue());
        }
    }

    void stampa() const{
        Node<T> *curr = head;
        while(curr){
            curr->get_data()->stampa();
            curr = curr->get_next();
        }
    }
};

int main(){

    Queue<Patient*> coda;

    Patient p1(12, "Filippo Riolo", "Contusione");
    Patient p2(89, "Michael Jordan", "Frattura");
    Patient p3(78, "Lebron James", "Storta");
    Patient p4(90, "Niko pandetta", "Coma");
    Patient p5(34, "Napolethanos", "Microfrattura");

    coda.enqueue(&p1);
    coda.enqueue(&p2);
    coda.enqueue(&p3);
    coda.enqueuePriority(&p4);
    coda.enqueue(&p5);

    cout << "Queue Contents: " << endl;
    coda.stampa();


}

