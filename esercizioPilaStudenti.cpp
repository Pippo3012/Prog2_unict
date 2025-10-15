#include<iostream>
#include<fstream>

using namespace std;

class Studente{
private:
    string matricola;
    string nome;
    string cognome;
    float media;
public:
    Studente(string matricola, string nome, string cognome, float media) 
        : matricola(matricola), nome(nome), cognome(cognome), media(media) {}
    ~Studente(){}

    const string& get_matricola() const {return matricola;}
    const string& get_nome() const {return nome;}
    const string& get_cognome() const {return cognome;}
    const float& get_media() const {return media;}

    virtual float get_importo_borsa() const {return 0;}

    virtual void stampa() const{
        cout << get_matricola() << " " 
        << get_nome() << " " 
        << get_cognome() << " "
        << get_media() << endl;
    }
};

class BorsaDiStudio{
private:
    float importo;
    int durata; // in mesi
public:
    BorsaDiStudio(float importo, int durata) : importo(importo), durata(durata) {}
    
    ~BorsaDiStudio(){}

    const float& get_importo() const {return importo;}
    const int& get_durata() const {return durata;}

};

class StudenteBorsista : public Studente{
private:
    BorsaDiStudio* borsa;
public:
    StudenteBorsista(string matricola, string nome, string cognome, float media, float importo, int durata) 
        : Studente(matricola, nome, cognome, media) {
            borsa = new BorsaDiStudio(importo, durata);
        }

    ~StudenteBorsista(){
        delete borsa;
        borsa = nullptr;
    }

    float get_importo_borsa() const override {return borsa->get_importo();}

    void stampa() const override{
        Studente::stampa();
        cout << " [Borsa di studio di: " << get_importo_borsa() << " euro]" << endl;
    }
};

template<typename T>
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

template<typename T>
class Pila{
private:    
    Node<T> *head;
public:
    Pila() : head(nullptr){}

    bool isEmpty() const {return head == nullptr;}

    ~Pila() {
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

    void filtraStudenti(){
        Pila<T> tmp;

        while(!isEmpty()){
            T s = pop();
            if(s && s->get_media() < 25){
                cout << "Studente rimosso: " 
                << s->get_nome() << " " 
                << s->get_cognome() << " "
                << s->get_matricola() << endl;
                delete s;
            }else{
                tmp.push(s);
            }
        }

        while(!tmp.isEmpty()){
            push(tmp.pop());
        }
    }

    float calcolaImportoBorse(){   
        float somma = 0;
        Node<T> *tmp = head;
        while(tmp){
            somma += tmp->get_data()->get_importo_borsa();
            tmp = tmp->get_next();
        }
        return somma;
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

    ifstream file("input.txt");
    if(!file){
        cout << "Errore: errore durante l'apertura del file" << endl;
    }

    Pila<Studente*> Pila;

    string matricola;
    string nome;
    string cognome;
    float media;
    float importo;
    int durata;

    while(file >> matricola >> nome >> cognome >> media >> importo >> durata){
        if(importo > 0){
            Pila.push(new StudenteBorsista(matricola, nome, cognome, media, importo, durata));
        }else{
            Pila.push(new Studente(matricola, nome, cognome, media));
        }
    }

    file.close();

    Pila.filtraStudenti();

    Pila.stampa();

    cout << "Totale importi borse di studio: " << Pila.calcolaImportoBorse() << " euro" << endl;

    
}