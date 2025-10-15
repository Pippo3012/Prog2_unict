#include <iostream>

using namespace std;

class Nodo{
protected:
    int id;
public:
    Nodo(int id) : id(id){}

    virtual ~Nodo(){}

    const int& get_id() const {return id;}

    virtual void stampa() const {
        cout << "Nodo " << get_id();
    }
};

class Client : public Nodo{
public:
    Client(int id) : Nodo(id){}

    ~Client(){}

    void processMessage(const string& message){
        cout << "Client " << id << " ha ricevuto il messaggio: " << message << endl;
    }

    void stampa() const override{
        Nodo::stampa();
        cout << " Client "; 
    }
};

class Server : public Nodo{
protected:
    Client *client[10];
    int countClient;
    string* buffer;
    int countMGS;
public:
    Server(int id) : Nodo(id), countClient(0), countMGS(0){
        for(int i = 0; i < 10; i++) client[i] = nullptr;
    } 

    ~Server(){}

    int sendMessage(int id1, int id2, const string& messaggio){
        int count = 0;
        for(int i = 0; i < 10; i++){
            if( client[i] != nullptr && client[i]->get_id() == id1){
                for(int j = 0; j < 10; j++){
                    if( client[j] != nullptr && client[j]->get_id() == id2){
                        buffer[countMGS++] = messaggio;
                        count++;
                        cout << "Messaggio accodato" << endl;
                    }
                }
            }
        }
        return count;
    }


    bool sendAllMessages(int id1, int id2, const string& messaggio){
        for(int i = 0; i < countMGS; i++){
            int count = sendMessage(id1, id2, messaggio);
            if(count == 5){
                cout << buffer[i] << endl;
                return true;
            }
        }
        return false; 
    }
    

    bool registerClient(Client* c){
        for(int i = 0; i < 10; i++){
            if(client[i] == nullptr){
                client[i] = c;
                countClient++; 
                cout << "Client registrato sul server" << endl;
                return true;
            }
        }
        cout << "Client non registrato, Errore" << endl;
        return false;
    }

    bool unregisterClient(Client *c){
        for(int i = 0; i < 10; i++){
            if(client[i] != nullptr && client[i] == c){
                client[i] = nullptr;
                countClient--;
                cout << "Client rimosso con successo" << endl;
                return true;
            }
        }
        cout << "Client non rimosso, Errore" << endl;
        return false;
    }

    void stampa() const override{
        Nodo::stampa();
        cout << " Server: " << endl;
        for(int i = 0; i < countClient; i++){
            if(client[i] != nullptr){
                client[i]->stampa();
                cout << endl;
            }
        }
    }


};

class Rete{
private:
    int id;
    Nodo *nodi[10];
public:
    Rete(int id) : id(id) {
        for(int i = 0; i < 10; i++) nodi[i] = nullptr;
    } 

    ~Rete(){
        for(int i = 0; i < 10; i++) nodi[i] = nullptr;
    }
};

int main(){

    Server s1(65);

    Client c1(12);
    Client c2(76);
    Client c3(43);

    s1.registerClient(&c1);
    s1.registerClient(&c2);
    s1.registerClient(&c3);

    s1.sendMessage(12, 76, "Ciao Mondo");
    

    s1.stampa();
}