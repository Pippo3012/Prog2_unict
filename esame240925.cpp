#include <iostream>

using namespace std;

class Passeggero{
private:
    string nome;
    string cognome;
    int id;
public:
    Passeggero() : nome(""), cognome(""), id(0){}

    Passeggero(string nome, string cognome, int id) : nome(nome), cognome(cognome), id(id) {}

    virtual ~Passeggero() {}

    const string& get_nome() const {return nome;}
    const string& get_cognome() const {return cognome;}
    const int& get_id() const {return id;}

    virtual bool isEsigente() const {return false;}

    virtual void stampa() const {
        cout << "Passeggero: " << get_nome() 
        << " " << get_cognome() << ", ID: " <<
        get_id(); 
    }
};

class PasseggeroEsigente : public Passeggero{
private:
    string esigenza;
public:
    PasseggeroEsigente(string nome, string cognome, int id, string esigenza) 
        : Passeggero(nome, cognome, id), esigenza(esigenza) {}

    const string& get_esigenza() const {return esigenza;}

    bool isEsigente() const override {return true;}

    void stampa() const override{
        Passeggero::stampa();
        cout << ", esigenza: " << get_esigenza() << endl;
    }
};

class Volo{
private:
    int n_volo;
    string destinazione;
    int posti_disponibili;
    Passeggero* passeggeri[100];
    int countPasseggeri;
public:
    Volo() : n_volo(0), destinazione(""), posti_disponibili(0), countPasseggeri(0) {}

    Volo(int n_volo, string destinazione, int posti_disponibili) 
        : n_volo(n_volo), destinazione(destinazione),  posti_disponibili(posti_disponibili), countPasseggeri(0){}

    ~Volo(){}
    
    const int& get_n_volo() const {return n_volo;}
    const string& get_destinazione() const {return destinazione;}
    const int& get_post_disponibili() const {return posti_disponibili;}
    
    bool aggiungiPasseggero(Passeggero* p){
        if(posti_disponibili > 0 && countPasseggeri < 100){
            passeggeri[countPasseggeri++] = p;
            posti_disponibili--;
            return true;
        }
        return false;
    }

    bool rimuoviPasseggero(int id){
        for(int i = 0; i < countPasseggeri; i++){
            if(passeggeri[i]->get_id() == id){
                for(int j = i; j < countPasseggeri - 1; j++){
                    passeggeri[j] = passeggeri[j+1];
                }
                passeggeri[i - 1] = nullptr;  
                countPasseggeri--;
                posti_disponibili++;
                return true;
            }
        }
        return false;
    }

    void stampaPasseggeri(){
        for(int i = 0; i < countPasseggeri; i++){
            passeggeri[i]->stampa();
            cout << endl;
        }
    }

    void stampaDettagli() const {
        cout << "N. volo: " << get_n_volo()
        << " " << "Destinazione: " << get_destinazione()
        << " " << "posti disponibili: " << get_post_disponibili() << endl;
    }

    bool CercaPasseggeroEsigente() const {
        for(int i = 0; i < countPasseggeri; i++){
            if(passeggeri[i]->isEsigente()){
                cout << "Passeggero esigente: " ;
                passeggeri[i]->stampa();
                return true;
            }
        }
        return false;
    }
};

class SistemaPrenotazione{
private:
    string name;
    Volo voli[100];
    int countVoli;
public:
    SistemaPrenotazione(string name) : name(name), countVoli(0){}

    const string& get_name() const {return name;}

    bool addVolo(Volo v){
        if(countVoli < 100){
            voli[countVoli++] = v;
            return true;
        }
        return false;
    }

    bool remouveVolo(int n_volo){
        for(int i = 0; i < countVoli; i++){
            if(voli[i].get_n_volo() == n_volo){
                for(int j = i; j < countVoli - 1; j++){
                    voli[j] = voli [j+1];
                }
                countVoli--;
                return true;
            }
        }
        return false;
    }

    bool CercaVoloDestinazione(string destinazione){
        for(int i = 0; i < countVoli; i++){
            if(voli[i].get_post_disponibili() > 0 && voli[i].get_destinazione() == destinazione){
                cout << "Volo Trovato per: " << destinazione << endl;
                voli[i].stampaDettagli();
                return true;
            }
        }
        return false;
    }

    void stampaVoli() const{
        for(int i = 0; i < countVoli; i++){
            voli[i].stampaDettagli();
        }
    }

    bool CercaPasseggeriEsigenti() const{
        for(int i = 0; i < countVoli; i++){
            if(voli[i].CercaPasseggeroEsigente()){
                cout << "Passeggero esigente: " ;
                voli[i].CercaPasseggeroEsigente();
                return true;
            }
        }
        return false;
    }

};

int main(){

    SistemaPrenotazione s1("RyanAir");

    cout << s1.get_name() << endl;

    Volo v1(12, "Dubai", 25);
    Volo v2(14, "Milano", 43);

    Passeggero p1("Pippo", "Riolo", 34);
    Passeggero p2("Fede", "Riolo", 56);
    PasseggeroEsigente p3("Martina", "Cartia", 89, "sedile largo");
    PasseggeroEsigente p4("Elisabetta", "Calogero", 13, "bustina del vomito");

    s1.addVolo(v1);
    s1.addVolo(v2);

    v1.aggiungiPasseggero(&p1);
    v1.aggiungiPasseggero(&p3);
    v2.aggiungiPasseggero(&p4);
    v2.aggiungiPasseggero(&p2);

    s1.CercaVoloDestinazione("Dubai");
    s1.CercaVoloDestinazione("Milano");

    cout << endl;

    v1.stampaPasseggeri();
    v2.stampaPasseggeri();

    cout << endl;

    s1.stampaVoli();

    cout << endl;

    s1.CercaPasseggeriEsigenti();

    cout << endl;

    s1.remouveVolo(12);
    s1.remouveVolo(14);

    s1.stampaVoli();

}