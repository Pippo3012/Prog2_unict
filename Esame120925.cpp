#include <iostream>

using namespace std;

class Item{
private:
    string title;
    string publicationDate;
    int id;
    bool borrowed;
public:
    Item(string title, string publicationDate, int id) : title(title), publicationDate(publicationDate), id(id), borrowed(false){}

    ~Item(){}

    const string& get_title() const {return title;}
    const string& get_publicationDate() const {return publicationDate;}
    const int& get_id() const {return id;}

    bool isBorrowed() const {return borrowed;} // falso
    void setBorrowed(bool borrowed) {this->borrowed = borrowed;}

    virtual void stampa() const{
        cout << get_title() << ", id: " << get_id();
    }
};

class Book : public Item{
private:
    string author;
public:
    Book(string title, string publicationDate, int id, string author) : Item(title, publicationDate, id), author(author) {}

    ~Book(){}

    const string& get_author() const {return author;}

    void stampa() const override{
        Item::stampa();
        cout << ", author: " << get_author() << endl;
    }
};

class DVD : public Item{
private:
    int duration;
public:
    DVD(string title, string publicationDate, int id, int duration) : Item(title, publicationDate, id), duration(duration){}

    ~DVD(){}

    const int& get_duration() const {return duration;}

    void stampa() const override{
        Item::stampa();
        cout << ", duration: " << get_duration() << ", minutes" << endl;
    }
};

class Person{
private:
    string name;
    string surname;
protected:
    Item* borrowed[10];
    int countBorrowed;
    int maxItems;
public:
    Person(string name, string surname, int maxItems = 5) : name(name), surname(surname), countBorrowed(0), maxItems(maxItems){
        for(int i = 0; i < 10; i++) borrowed[i] = nullptr;
    }

    ~Person(){}

    const string& get_name() const {return name;}
    const string& get_surname() const {return surname;}

    Item* borrowItem(Item* item){
        if(countBorrowed >= maxItems){
            cout << "Non è possibile aggiungere altri oggetti (limite raggiunto)." << endl;
            return nullptr;            
        }
        for(int i = 0; i < 10; i++){
            if(borrowed[i] == nullptr){
                borrowed[i] = item;
                countBorrowed++;
                item->setBorrowed(true);
                return item;
            }
        }
        return nullptr;
    }

    bool returnItem(int id){
        for(int i = 0; i < 10; i++){
            if(borrowed[i] != nullptr && borrowed[i]->get_id() == id){
                borrowed[i]->setBorrowed(false);
                borrowed[i] = nullptr;
                countBorrowed--;
                return true;
            }
        }
        cout << "Nessun oggetto con ID " << id << " trovato tra i prestiti." << endl;
        return false;
    }

    void printItems() const {
        cout << "Items borrowed by " << get_name() << " " << get_surname() << ":" << endl;
        for(int i = 0; i < 10; i++){
            if(borrowed[i] != nullptr){
                borrowed[i]->stampa();
            }
        }
    }

    virtual void stampa() const {
        cout << get_name() << " " << get_surname() << endl;
    }
};

class Student : public Person{
public:
    Student(string name, string surname, int maxItems = 5) : Person(name, surname, maxItems) {}

    ~Student(){}

    void stampa() const override{
        Person::printItems();
        cout << " (student)" << endl;
    }
};

class Professor : public Person{
public:
    Professor(string name, string surname, int maxItems = 10) : Person(name, surname, maxItems) {}

    ~Professor(){}

    void stampa() const override{
        Person::printItems();
        cout << " (professor)" << endl;
    }
};

class Library{
private:
    string name;
protected:
    Item* items[100];
    int countItems;
    Student* students[20];
    int countStudents;
    Professor* professors[20];
    int countProfessors;
public:
    Library(string name) : name(name), countItems(0), countStudents(0), countProfessors(0){
        for(int i = 0; i < 100; i++) items[i] = nullptr;
        for(int i = 0; i < 20; i++) students[i] = nullptr;
        for(int i = 0; i < 20; i++) professors[i] = nullptr;
    }

    ~Library(){}

    const string& get_name() const {return name;}

    bool addItem(Item* item){
        if(countItems < 100){
            items[countItems++] = item;
            return true;
        }
        return false;
    }

    bool addStudent(Student* student){
        if(countStudents < 20){
            students[countStudents++] = student;
            return true;
        }
        return false;
    }

    bool addProfessor(Professor* professor){
        if(countProfessors < 20){
            professors[countProfessors++] = professor;
            return true;
        }
        return false;
    }

    bool borrowItem(int id, Person* person){
        for(int i = 0; i < countItems; i++){
            if(items[i] != nullptr && items[i]->get_id() == id && !items[i]->isBorrowed()){
                person->borrowItem(items[i]);
                items[i]->setBorrowed(true);
                return true;
            }
        }
        return false;
    }

    bool returnItems(int id, Person* person){
        for(int i = 0; i < countItems; i++){
            if(items[i] != nullptr && items[i]->get_id() == id){
                if(items[i]->isBorrowed()){
                    person->returnItem(id);
                    items[i]->setBorrowed(false);
                    return true;
                }
            }
        }
        return false;
    }

    void stampaDettagli() const{
        for(int i = 0; i < 20; i++){
            if(students[i] != nullptr){
                students[i]->stampa();
            }
        }
        cout << endl;
        for(int i = 0; i < 20; i++){
            if(professors[i] != nullptr){
                professors[i]->stampa();
            }
        }
        cout << endl;
        for(int i = 0; i < 100; i++){
            if(items[i] != nullptr){
                items[i]->stampa();
            }
        }  
        cout << endl;      
    }
};

int main(){

    Library lib("Unict Library");

    int size1 = 4;
    Person** persone = new Person*[size1];
    persone[0] = new Student("Pippo", "Riolo", 5);
    persone[1] = new Student("Calogero", "Sorbetto", 5);
    persone[2] = new Professor("Niko", "Pandetta", 10);
    persone[3] = new Professor("Mirko", "Barbagallo", 10);

    int size2 = 7;
    Item** items = new Item*[size2];
    items[0] = new Book("1984", "1948", 12, "Orwell");
    items[1] = new Book("One Piece", "1948", 76, "Oda");
    items[2] = new DVD("Shrek", "2001", 53, 120);
    items[3] = new DVD("Spongebob", "2015", 70, 90);
    items[4] = new Book("Il nome della rosa", "1980", 34, "Eco");
    items[5] = new DVD("Inception", "2010", 88, 148);
    items[6] = new Book("Il Signore degli Anelli", "1954", 45, "Tolkien");

    lib.addStudent(dynamic_cast<Student*>(persone[0]));
    lib.addStudent(dynamic_cast<Student*>(persone[1]));
    lib.addProfessor(dynamic_cast<Professor*>(persone[2]));
    lib.addProfessor(dynamic_cast<Professor*>(persone[3]));

    lib.addItem(items[0]);
    lib.addItem(items[1]);
    lib.addItem(items[2]);
    lib.addItem(items[3]);
    lib.addItem(items[4]);
    lib.addItem(items[5]);
    lib.addItem(items[6]);

    lib.borrowItem(12, persone[0]);
    lib.borrowItem(76, persone[2]);
    lib.borrowItem(76, persone[3]); // già preso

    cout << endl;

    lib.borrowItem(53, persone[0]);
    lib.borrowItem(70, persone[0]);
    lib.borrowItem(12, persone[0]);
    lib.borrowItem(45, persone[0]);

    lib.returnItems(53, persone[0]);
    lib.returnItems(76, persone[2]);

    cout << endl;

    lib.stampaDettagli();
}