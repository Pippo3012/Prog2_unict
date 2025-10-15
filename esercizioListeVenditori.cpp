#include <iostream>

using namespace std;

class Prodotto{
private:
    int codice;
    double prezzo;
public:
    Prodotto() : codice(0), prezzo(0.0) {}
    Prodotto(int codice, double prezzo) 
        : codice(codice), prezzo(prezzo) {}
    
    const int& get_codice() const {return codice;}
    const double& get_prezzo() const {return prezzo;}

    void set_codice(int codice) {this->codice = codice;}
    void set_prezzo(double prezzo) {this->prezzo = prezzo;}

    virtual void stampa() const{
        cout << "ID Prodotto: " << get_codice()
        << " prezzo: " << get_prezzo()
        << endl;
    }

    friend ostream& operator<<(ostream& os, const Prodotto& p){
        p.stampa();
        return os;
    }

    bool operator<(const Prodotto& other) {return this->prezzo < other.prezzo;}

    virtual bool verifica(int mese_corrente) const {return true;}

    virtual ~Prodotto() {}

};

class ProdottoAlimentare : public Prodotto{
private:
    int scadenza; // in mesi
public:
    ProdottoAlimentare(int codice, double prezzo, int scadenza) 
        : Prodotto(codice, prezzo), scadenza(scadenza) {}

    const int& get_scadenza() const {return scadenza;}

    void stampa() const override{
        Prodotto::stampa();
        cout << " scadenza: " << get_scadenza() << endl;
    }

    bool verifica(int mese_corrente) const override{
        return scadenza >= mese_corrente;
    }

    friend ostream& operator<<(ostream& os, const ProdottoAlimentare& p){
        p.stampa();
        return os;
    }
};

class ProdottoPerBambini : public Prodotto{
private: 
    int fasciaEta; // 0 = 0-3 / 1 = 3-6 / 2 = 6-9 / 3 = 9-12
public:
    ProdottoPerBambini(int codice, double prezzo, int fasciaEta)
        : Prodotto(codice, prezzo), fasciaEta(fasciaEta) {}

    const int& get_fasciaEta() const {return fasciaEta;}

    void stampa() const override{
        Prodotto::stampa();
        cout << "Fascia eta :";
        switch(fasciaEta){
            case 0 : cout << "0-3"; break;
            case 1 : cout << "3-6"; break;
            case 2 : cout << "6-9"; break;
            case 3 : cout << "9-12"; break;
            default : cout << "N/A"; break;
        }
        cout << endl;
    }

    friend ostream& operator<<(ostream& os, const ProdottoPerBambini& p){
        p.stampa();
        return os;
    }
};


class Venditore{
private:
    int codiceVenditore;
    Prodotto** prodottiVenduti;
    int numProdotti;
    int maxProdotti;
public:
    // Venditore() : codiceVenditore(0), prodottiVenduti(nullptr), numProdotti(0) {}
    Venditore(int codice, int maxProdotti = 50) : codiceVenditore(codiceVenditore) {
        prodottiVenduti = new Prodotto*[maxProdotti];
        this->maxProdotti = maxProdotti;
    }

    ~Venditore() {
        for(size_t i = 0; i < numProdotti; i++){
            delete prodottiVenduti[i];
        }
        delete[] prodottiVenduti;
    }

    const int& get_codiceVenditore() const {return codiceVenditore;}
    Prodotto** get_prodottiVenduti() const {return prodottiVenduti;}
    const int& get_numProdotti() const {return numProdotti;}

    void stampa() const{
        cout << "Codice Venditore: " << get_codiceVenditore() << endl;
        for(size_t i = 0; i < numProdotti; i++){
            cout << "  - ";
            prodottiVenduti[i]->stampa();
            cout << endl;
        }
    }

    friend ostream& operator<<(ostream& os, const Venditore& v){
        v.stampa();
        return os;
    }

    void aggiungiProdotto(Prodotto* p){
        if(numProdotti < maxProdotti){
            prodottiVenduti[numProdotti++] = p;
        }else{
            cout << "Errore magazzino pieno" << endl;
        }
    }

    double calcolaPrezzoTotale() const {
        double somma = 0.0;
        for(size_t i = 0; i < numProdotti; i++){
            somma += prodottiVenduti[i]->get_prezzo();
        }
        return somma;
    }

    double calcolaValoreMagazzino(int mese_corrente) const {
        double sommaM = 0.0;
        for(size_t i = 0; i < numProdotti; i++){
            if(prodottiVenduti[i]->verifica(mese_corrente)){
                sommaM += prodottiVenduti[i]->get_prezzo();
            }
        }
        return sommaM;
    }
};

template<typename T>
void selectionSort(T arr, int n){
    for(int i = 0; i < n; i++){
        int minIdx = i;
        for(int j = i + 1; j < n; j++){
            if(*arr[j] < *arr[minIdx]){
                minIdx = j;
            }
        }
        swap(arr[i], arr[minIdx]);
    }
}

int main(){

    int size1 = 5;
    Prodotto **prodotti = new Prodotto*[size1];
    prodotti[0] = new ProdottoPerBambini(31, 25.55, 3);
    prodotti[1] = new ProdottoAlimentare(67, 12.50, 8);
    prodotti[2] = new ProdottoAlimentare(84, 5.70, 10);
    prodotti[3] = new ProdottoPerBambini(12, 56.99, 1);
    prodotti[4] = new ProdottoAlimentare(54, 32.50, 4);

    int size2 = 3;
    Venditore **venditori = new Venditore*[size2];
    venditori[0] = new Venditore(1, 50);
    venditori[1] = new Venditore(2, 50);
    venditori[2] = new Venditore(3, 50);

    venditori[0]->aggiungiProdotto(prodotti[0]);
    venditori[0]->aggiungiProdotto(prodotti[1]);
    venditori[1]->aggiungiProdotto(prodotti[2]);
    venditori[1]->aggiungiProdotto(prodotti[3]);
    venditori[2]->aggiungiProdotto(prodotti[4]);

    selectionSort(prodotti, size1);

    for(size_t i = 0; i < size2; i++){
        venditori[i]->stampa();
    }

    return 0;
}