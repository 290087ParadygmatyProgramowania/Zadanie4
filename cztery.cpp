#include <iostream>
#include <string>
using namespace std;

class osoba{
    private:
        string Imie;
        string Nazwisko;
        int Indeks;
        
    public:
        void setImie(string imie){
            Imie=imie;
        }
        void setNazwisko(string nazwisko){
            Nazwisko=nazwisko;
        }
        void setIndeks(int indeks){
            Indeks=indeks;
        }

        string getImie(){
            return Imie;
        }
        string getNazwisko(){
            return Nazwisko;
        }
        int getIndeks(){
            return Indeks;
        }
};

class ListaObecnosci{
    private:
        osoba *tabOsob;
        bool *tabObecnosc;
        int LiczbaOsob;
        int MaxOsob;

    public:
        ListaObecnosci(int max){
            MaxOsob=max;
            LiczbaOsob=0;

            tabOsob = new osoba[MaxOsob];
            tabObecnosc = new bool[MaxOsob];

            for(int i=0; i<MaxOsob; i++){
                tabObecnosc[i]=false;
            }
        }

    ~ListaObecnosci(){
        delete[] tabOsob;
        delete[] tabObecnosc;
    }


void dodaj_osobe(string imie, string nazwisko, int indeks){
    if(LiczbaOsob>=MaxOsob){
        cout << "Lista peka w szwach! \n";
        return;
    }

    tabOsob[LiczbaOsob].setImie(imie);
    tabOsob[LiczbaOsob].setNazwisko(nazwisko);
    tabOsob[LiczbaOsob].setIndeks(indeks);
    tabObecnosc[LiczbaOsob]=false;

    LiczbaOsob++;
}

void ustawianie_obecnosci(string nazwisko, bool obecnosc){
    for(int i=0; i<LiczbaOsob; i++){
        if(tabOsob[i].getNazwisko()==nazwisko){
            tabObecnosc[i] = obecnosc;
            return;
        }
    }

    cout << "Taka osoba nie istnieje\n";
}

void usuwanie(string nazwisko){
    for(int i=0; i<LiczbaOsob; i++){
        if(tabOsob[i].getNazwisko()==nazwisko){
            for(int j=i; j<LiczbaOsob-1; j++){
                tabOsob[j]=tabOsob[j+1];
                tabObecnosc[j]=tabObecnosc[j+1];
            }
            LiczbaOsob--;
            cout << "Usunieto osobe o nazwisku " << nazwisko << "\n";
            return;
        }
    }
    cout << "Nie znaleziomo osoby \n";
}

bool edytowanie(string nazwisko){
    for(int i=0; i<LiczbaOsob; i++){
        if(tabOsob[i].getNazwisko()==nazwisko){

            int wybor;
            cout << "Co edytowac?\n";
            cout << "1-imie \n 2-nazwisko \n 3-indeks \n 4-obecnosc\n";
            cin >> wybor;
            switch(wybor){
                case 1:{
                    string noweImie;
                    cout << "Podaj nowe imie: ";
                    cin >> noweImie;
                    tabOsob[i].setImie(noweImie);
                    break;
                }
                case 2:{
                    string noweNazwisko;
                    cout << "Podaj nowe nazwisko: ";
                    cin >> noweNazwisko;
                    tabOsob[i].setNazwisko(noweNazwisko);
                    break;
                }
                case 3:{
                    int nowyIndeks;
                    cout << "Podaj nowy indeks: ";
                    cin >> nowyIndeks;
                    tabOsob[i].setIndeks(nowyIndeks);
                    break;
                }
                case 4:{
                    bool nowaObecnosc;
                    cout << "Podaj obecnosc (1/0): ";
                    cin >> nowaObecnosc;
                    tabObecnosc[i]=nowaObecnosc;
                    break;
                }
                default:
                    cout << "\nTaka opcja nie istnieje\n";
                    return false;
            }
            return true;
        }
    }
    cout << "\nNie znaleziono osoby \n";
    return false;
}

    
    void drukowanie(){
        cout << "\n\n************************************\n\n";
        cout << "Lista obecnosci: \n";
        for(int i=0; i<LiczbaOsob; i++){
            cout << tabOsob[i].getImie() << " " << tabOsob[i].getNazwisko() << " " << tabOsob[i].getIndeks() << " " << tabObecnosc[i] << "\n";
        }
    }
};

class Interfejs{
    private:
    ListaObecnosci *lista;

    public:
    Interfejs(ListaObecnosci *nowaLista){
        lista=nowaLista;
    }

    void petla(){
        int wybieranie;

        do{
            cout << "\nMENU PROGRAMU\n";
            cout << "1-dodaj osobe\n2-ustaw obecnosc\n3-usun osobe\n4-edytuj dane\n5-wypisz liste\n0-koniec\n";
            cout << "Wybierz: ";
            cin >> wybieranie;

            switch (wybieranie){
                case 1:{
                    string imie;
                    string nazwisko;
                    int indeks;

                    cout << "\nPodaj imie, nazwisko, indeks: \n";
                    cin >> imie >> nazwisko >> indeks;

                    lista -> dodaj_osobe(imie, nazwisko, indeks);
                    break;
                }
                case 2:{
                    string nazwisko;
                    bool obecnosc;

                    cout << "\nPodaj nazwisko i obecnosc (1/0): \n";
                    cin >> nazwisko >> obecnosc;
                    lista ->ustawianie_obecnosci(nazwisko, obecnosc);
                    break;
                }
                case 3:{
                    string nazwisko;
                    cout << "\nPodaj nazwisko osoby do usuniecia: \n";
                    cin >> nazwisko;
                    lista -> usuwanie(nazwisko);
                    break;
                }
                case 4:{
                    string nazwisko;
                    cout << "\nPodaj nazwisko osoby do edycji: \n";
                    cin >> nazwisko;
                    lista -> edytowanie(nazwisko);
                    break;
                }
                case 5:{
                    lista -> drukowanie();
                    break;
                }
                case 0:{
                    cout << "\nKoniec programu.\n";
                    break;
                }
                default:
                    cout << "\nNie ma takiej opcji!\n";
            }
        } while (wybieranie!=0);
    }
};

int main(){
    int MaxOsob;

    cout << "Ile osob maksymalnie ma byc na liscie?\n";
    cin >> MaxOsob;

    ListaObecnosci lista(MaxOsob);
    Interfejs interek(&lista);
    interek.petla();

    return 0;

}