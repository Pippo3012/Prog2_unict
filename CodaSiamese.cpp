#include <iostream>

using namespace std;

template<typename T>
class Node{
private:
    T chiave;
    Node<T> *next;
public:
    Node(T chiave, Node<T> *next = nullptr) : chiave(chiave), next(next) {}

    const T& get_chiave() const {return chiave;}
    Node<T> *get_next() const {return next;}
    void set_next(Node<T> *next) {this->next = next;}
    void set_chiave(const T& chiave) {this->chiave = chiave;}


    ~Node() {}
};

template<typename T>
ostream& operator<<(ostream& os, const Node<T>& nodo){
    os << nodo.get_chiave();
    return os;
}

template<typename T>
class Coda{
private:
    Node<T> *head;
    int size; 
public:
    Coda() : head(nullptr), size(0) {}
    Coda(const T& chiave){
        head = new Node<T>(chiave);
        size = 1; 
    } 

    bool isEmpty() const {return head == nullptr;}

    Node<T> *get_head() const {return head;}
    const int& get_size() const {return size;}
    void set_testa(Node<T> *head) {this->head = head;}

    void enqueue1(const T& chiave){
        Node<T> *newNode = new Node<T>(chiave);
        if(!head){
            head = newNode;
        }else{
            Node<T> *curr = head;
            while(curr->get_next()){
                curr = curr->get_next();
            }
            curr->set_next(newNode);
        }
        size++;
    }

    T dequeue1(){
        if(isEmpty()){
            cout << "Coda vuota" << endl;
        }
        Node<T> *tmp = head;
        T value = tmp->get_chiave();
        head = head->get_next();
        delete tmp;
        size--;
        return value;
    }

    virtual ~Coda(){
        while(this->get_head() != nullptr){
            this->dequeue1();
        }
    }

    friend ostream& operator<<(ostream& os, Coda<T>& c){
        Node<T> *tmp = c.get_head();
        while(tmp != nullptr){
            os << *tmp << " ";
            tmp = tmp->get_next();
        }
        return os;
    }
};

template<typename T>
class CodaSiamese{
private:
    Coda<T> *q1;
    Coda<T> *q2;
public:
    CodaSiamese(){
        q1 = new Coda<T>();
        q2 = new Coda<T>();
    }

    void enqueue(const T& chiave, const int& n_coda){
        if(n_coda == 1){
            q1->enqueue1(chiave);
        }else if(n_coda == 2){
            q2->enqueue1(chiave);
        }
    }

    T dequeue(){
        if(q1->get_size() != 0 && q1->get_size() <= q2->get_size()){
           return q1->dequeue1();
        }else{
            return q2->dequeue1();
        }
    }

    Node<T> *guarda_testa(){
        if(q1->get_size() != 0 && q1->get_size() <= q2->get_size()){
            return q1->get_head();    
        }else{
            return q2->get_head();
        }
    }

    int get_size(){
        return q1->get_size() + q2->get_size();
    }

    void stampa(){
        if(q1->get_size() != 0 && q1->get_size() <= q2->get_size()){
            cout << *q1 << "--";
            cout << *q2;
        }else{
            cout << *q2 << "--";
            cout << *q1;
        }
    }

    const T& operator[](const size_t& index){
        if(this->get_size() == 0 || index >= this->get_size()){
            cout << "Out of range" << endl;
        }
        if(index < q1->get_size()){
            return get_at_pos_from(q1->get_head(), index, 0);
        }else{
            return get_at_pos_from(q2->get_head(), index - q1->get_size(), 0);
        }
    }

    const T& get_at_pos_from(Node<T>* start, size_t index, size_t count){		
		while (count < index)
		{
			count ++;
			start = start->get_next();
		}
		return start->get_chiave();
	}
};

int main(){
    CodaSiamese<int> *cs = new CodaSiamese<int>();
    cs->enqueue(10, 1);
    cs->enqueue(120, 2);
    cs->enqueue(20, 1);
    cs->enqueue(100, 2);
    cs->stampa();
    cout << endl;
    for(size_t i = 0; i < cs->get_size(); i++){
        cout << "Chiave [" << i << "]:" << (*cs)[i] << endl;
    }
    return 0;
}