#include <iostream>

using namespace std;

class Veicolo{
private:
    string targa;
public:
    Veicolo(string targa) : targa(targa){}

    const string& get_targa() const {return targa;}

    virtual ~Veicolo(){}

    virtual void stampa() const {
        cout << "Targa: " << get_targa();
    } 
};

class Auto : public Veicolo{
public:
    Auto(string targa) : Veicolo(targa){}

    void stampa() const override{
        Veicolo::stampa();
        cout << ", auto" << endl;
    }
};

class Ciclomotore : public Veicolo{
public:
    Ciclomotore(string targa) : Veicolo(targa) {}

    void stampa() const override{
        Veicolo::stampa();
        cout << ", ciclomotore" << endl;
    }
};

class Parcheggio{
private:
    int id;
    Veicolo *veicolo;
    bool occupato;
public:
    Parcheggio(int id) : id(id), occupato(false) {}

    ~Parcheggio() {}

    const int& get_id() const {return id;}
    bool is_Libero() const {return !occupato;}
    Veicolo* get_veicolo() const {return veicolo;}

    void addVeicolo(Veicolo* v){
        if(v != nullptr && is_Libero()){
            veicolo = v;
            occupato = true;
            cout << "Parcheggio occupato da: ";
            v->stampa();
        }else{
            cout << "Errore: parcheggio gia occupato" << endl;
        }
    }

    void liberaVeicolo(Veicolo *v){
        if(veicolo != nullptr && veicolo == v){
            veicolo = nullptr;
            occupato = false;
            cout << "Parcheggio liberato da: ";
            v->stampa();
        }else{
            cout << "Errore: Veicolo non trovato" << endl;
        }
    }

    bool ricercaPerTarga(const string& targa){
        if(veicolo != nullptr && veicolo->get_targa() == targa){
            cout << "Veicolo trovato: ";
            veicolo->stampa();
            return true;
        }
        cout << "Veicolo non trovato" << endl;
        return false;
    }

    void stampa() const{
        if(veicolo != nullptr){
            veicolo->stampa();
        }else{
            cout << "Parcheggio vuoto" << endl;
        }
    }
};

class Autorimessa{
private:
    int id;
    Parcheggio* parcheggi[10];
public:
    Autorimessa(int id) : id(id) {
        for(int i = 0; i < 10; i++) parcheggi[i] = nullptr;
    }

    ~Autorimessa(){
        for(int i = 0; i < 10; i++) delete parcheggi[i];
    }

    const int& get_id() const {return id;}

    bool addParcheggio(Parcheggio* p){
        for(int i = 0; i < 10; i++){
            if(parcheggi[i] == nullptr ){
                parcheggi[i] = p;
                return true;
            }
        }
        cout << "Errore: nessun posto disponibile nella rimessa" << endl;
        return false; 
    }

    bool assegnaVeicolo(Veicolo *v){
        for(int i = 0; i < 10; i++){
            if(parcheggi[i] != nullptr && parcheggi[i]->is_Libero()){
                parcheggi[i]->addVeicolo(v);
                return true;
            }
        }
        cout << "Errore: nessun parcheggio disponibile per questo veicolo" << endl;
        return false;
    }

    bool rilasciaVeicolo(Veicolo* v){
        for(int i = 0; i < 10; i++){
            if(parcheggi[i] != nullptr && parcheggi[i]->get_veicolo() == v){
                parcheggi[i]->liberaVeicolo(v);
                return true;
            }
        }
        cout << "Errore: veicolo non trovato" << endl;
        return false;
    }

    void stampaAutorimessa() const{
        int idx = 1;
        for(int i = 0; i < 10; i++){
            if(parcheggi[i] != nullptr){
                cout << "Parcheggio: " << idx << ": ";
                parcheggi[i]->stampa();
                idx++;
            }else{
                cout << "Parcheggio " << idx << ": " << endl;
                idx++;
            }
        }   
    }
};

template<class T>
class Node{
private:
    T data;
    Node<T> *next;
public:
    Node(T data, Node<T> *next) : data(data), next(next){}

    T get_data() const {return data;}
    Node<T> *get_next() const {return next;}
    void set_next(Node<T> *next) {this->next = next;} 
};

template<class T>
class Pila{
private:
    Node<T> *head;
public:
    Pila() : head(nullptr){}

    bool isEmpty() const {return head == nullptr;}

    ~Pila(){
        while(!isEmpty()){
            pop();
        }
    }

    void push(T data){
        Node<T> *newNode = new Node<T>(data, head);
        head = newNode;
    }

    T pop(){
        if(isEmpty()){
            return nullptr;
        }
        Node<T> *tmp = head;
        T value = tmp->get_data();
        head = head->get_next();
        delete tmp;
        return value;
    }
};

int main(){

    Autorimessa A1(43);
    Parcheggio *p1 = new Parcheggio(87);
    Parcheggio *p2 = new Parcheggio(90);

    Pila<Veicolo*> pila;

    Auto a1("GR919NC");
    Ciclomotore c1("FR765BV");

    pila.push(&a1);
    pila.push(&c1); 

    A1.addParcheggio(p1);
    A1.addParcheggio(p2);

    while(!pila.isEmpty()){
        A1.assegnaVeicolo(pila.pop());
    }

    cout << endl;

    A1.stampaAutorimessa();

    cout << endl;

    A1.rilasciaVeicolo(&c1);
    A1.rilasciaVeicolo(&a1);

    cout << endl;

    A1.stampaAutorimessa();

    
}