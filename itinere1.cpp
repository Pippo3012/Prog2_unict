#include<iostream>

using namespace std;

class Persona{
private:
    string cf;
public:
    Persona(string cf) : cf(cf) {}

    virtual ~Persona() {}

    const string& get_cf() const {return cf;}
    
    virtual void stampa() const {cout << "Codice fiscale: " << get_cf();}

    friend ostream& operator<<(ostream& os, const Persona& p){
        p.stampa();
        return os;
    }
};

class Medico : public Persona{
private:
    int codUnivoco;
public:
    Medico(string cf, int codUnivoco) : Persona(cf), codUnivoco(codUnivoco) {
        if(codUnivoco != 1 && codUnivoco != 2){
            cout << "Il codice univoco deve essere 1 o 2" << endl;
        }
    }

    const int& get_codUnivoco() const {return codUnivoco;}

    void stampa() const override{
        Persona::stampa();
        switch(codUnivoco){
            case 1: 
                cout << ", Cardiologia" << endl;
                break;
            case 2: 
                cout << ", Ostetricia" << endl;
                break; 
            default:
                cout << ", codUnivoco non valido" << endl;
                break;
        }
    }


};

class VisitaMedica{
private:
    int turno;
    Medico* medico;
    Persona* persona;
public:
    VisitaMedica(int turno, Persona* persona, Medico* medico) : turno(turno), medico(medico), persona(persona){}

    ~VisitaMedica() {}

    const int& get_turno() const {return turno;}
    Medico* get_medico() const {return medico;}
    Persona* get_persona() const {return persona;}

    void stampa() const {
        cout << "Turno: " << get_turno() << endl;
        cout << "Paziente: ";
        persona->stampa();
        cout << endl;
        cout << "Medico: " ;
        medico->stampa();
        cout << endl;
    }
};

void MediciImpegnati(VisitaMedica** turni, int n){
    cout << "I medici di cardiologia impegnati sono: "<< endl; 
    for(size_t i = 0; i < n; i++){
        if(turni[i]->get_medico()->get_codUnivoco() == 1){
            turni[i]->get_medico()->stampa();
        }
    }
   
}

int main(){
    int size1 = 6;
    Persona** persone = new Persona*[size1];
    persone[0] = new Persona("MR104");
    persone[1] = new Persona("MC903");
    persone[2] = new Medico("TR543", 1);
    persone[3] = new Medico("MB321", 1);
    persone[4] = new Medico("PR875", 2);
    persone[5] = new Persona("FR560");

    int size2 = 3;
    VisitaMedica** turni = new VisitaMedica*[size2];
    turni[0] = new VisitaMedica(1, persone[0], dynamic_cast<Medico*>(persone[3]));
    turni[1] = new VisitaMedica(2, persone[1], dynamic_cast<Medico*>(persone[4]));
    turni[2] = new VisitaMedica(3, persone[5], dynamic_cast<Medico*>(persone[2]));

    for(size_t i = 0; i < size2; i++){
        turni[i]->stampa();
    }

    MediciImpegnati(turni, size2);

    return 0;
}