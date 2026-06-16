#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// konstantos

const string failo_pavadinimas = "knygos.txt";
const char Skirtukas = ';';

// struktura

// knyga - struktura, kaip atrodo bibliotekos knyga

struct Knyga {

        int id;
        string pavadinimas;
        string autorius;
        int metai;
        int kiekis;

    };
 // prototipai
vector<Knyga> nuskaitytiKnygas(const string& failoPavadinimas);
void irasytiKnygas(const string& failoPavadinimas, const vector<Knyga>& knygos);

void rodytiMeniu();
void rodytiKnygosEilute(const Knyga& k);
void rodytiVisasKnygas(const vector<Knyga>& knygos);
void rodytiVienaKnyga(const vector<Knyga>& knygos);

int gautiNaujaId(const vector<Knyga>& knygos);
int rastiIndeksaPagalId(const vector<Knyga>& knygos, int id);

void pridetiKnyga(vector<Knyga>& knygos);
void redaguotiKnyga(vector<Knyga>& knygos);
void istrintiKnyga(vector<Knyga>& knygos);

void paieskaPagalAutoriu(const vector<Knyga>& knygos);
void rikiuotiPagalMetus(vector<Knyga>& knygos);

int main() {
        vector<Knyga> knygos = nuskaitytiKnygas(failo_pavadinimas);
    int pasirinkimas;

    do {
        rodytiMeniu();
        cin >> pasirinkimas;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Netinkama ivestis. Iveskite skaiciu nuo 0 iki 7." << endl;
            continue;
        }

        switch (pasirinkimas) {
            case 1:
                rodytiVisasKnygas(knygos);
                break;
            case 2:
                rodytiVienaKnyga(knygos);
                break;
            case 3:
                pridetiKnyga(knygos);
                break;
            case 4:
                redaguotiKnyga(knygos);
                break;
            case 5:
                istrintiKnyga(knygos);
                break;
            case 6:
                paieskaPagalAutoriu(knygos);
                break;
            case 7:
                rikiuotiPagalMetus(knygos);
                break;
            case 0:
                irasytiKnygas(failo_pavadinimas, knygos);
                cout << "Duomenys issaugoti. Viso gero!" << endl;
                break;
            default:
                cout << "Neteisingas pasirinkimas. Bandykite vel." << endl;
        }
    } while (pasirinkimas != 0);

    return 0;
}

// darbas su failu

// Nuskaito knygu sarasa is tekstinio failo.
// Kiekviena eilute faile atitinka viena knyga, laukai atskirti SKYRIKLIS simboliu:
// id;pavadinimas;autorius;metai;kiekis
vector<Knyga> nuskaitytiKnygas(const string& failoPavadinimas) {
    vector<Knyga> knygos;
    ifstream failas(failoPavadinimas);

    if (!failas.is_open()) {
        cout << "Nepavyko atidaryti failo \"" << failoPavadinimas << "\". Pradedama su tuscia knygu sarasu." << endl;
        return knygos;
    }

    string eilute;
    while (getline(failas, eilute)) {
        if (eilute.empty()) {
            continue;
        }

        stringstream ss(eilute);
        string dalis;
        Knyga knyga;

        getline(ss, dalis, Skirtukas);
        knyga.id = stoi(dalis);

        getline(ss, knyga.pavadinimas, Skirtukas);
        getline(ss, knyga.autorius, Skirtukas);

        getline(ss, dalis, Skirtukas);
        knyga.metai = stoi(dalis);

        getline(ss, dalis, Skirtukas);
        knyga.kiekis = stoi(dalis);

        knygos.push_back(knyga);
    }

    failas.close();
    return knygos;
}

// Irasoma visa knygu sarasa atgal i tekstini faila (perraso sena turini nauju).
void irasytiKnygas(const string& failoPavadinimas, const vector<Knyga>& knygos) {
    ofstream failas(failoPavadinimas);

    for (const Knyga& k : knygos) {
        failas << k.id << Skirtukas
               << k.pavadinimas << Skirtukas
               << k.autorius << Skirtukas
               << k.metai << Skirtukas
               << k.kiekis << endl;
    }

    failas.close();
}

// vartotojo sasaja

// Pagrindinio meniu atvaizdavimas.
void rodytiMeniu() {
    cout << "\n**********BIBLIOTEKOS KNYGU APSKAITA**********" << endl;
    cout << "1. Rodyti visas knygas" << endl;
    cout << "2. Rodyti viena knyga pagal ID" << endl;
    cout << "3. Prideti nauja knyga" << endl;
    cout << "4. Redaguoti knyga" << endl;
    cout << "5. Istrinti knyga" << endl;
    cout << "6. Paieska pagal autoriu" << endl;
    cout << "7. Rikiuoti knygas pagal leidimo metus" << endl;
    cout << "0. Issaugoti ir baigti darba" << endl;
    cout << "*************************************" << endl;
    cout << "Jusu pasirinkimas: ";
}

// Atspausdina viena knygos eilute. Naudojama keliose vietose, kad nesikartotu kodas.
void rodytiKnygosEilute(const Knyga& k) {
    cout << k.id << " | " << k.pavadinimas << " | " << k.autorius
         << " | " << k.metai << " | " << k.kiekis << endl;
}

// READ (visi irasai) - atspausdina visu knygu sarasa.
void rodytiVisasKnygas(const vector<Knyga>& knygos) {
    if (knygos.empty()) {
        cout << "\nKnygu sarase nera irasu." << endl;
        return;
    }

    cout << "\nID | Pavadinimas | Autorius | Metai | Kiekis" << endl;
    cout << "--------------------------------------------------" << endl;

    for (const Knyga& k : knygos) {
        rodytiKnygosEilute(k);
    }
}

// READ (vienas irasas) - atspausdina viena knyga pagal vartotojo ivesta ID.
void rodytiVienaKnyga(const vector<Knyga>& knygos) {
    int id;
    cout << "\nIveskite knygos ID: ";
    cin >> id;

    int indeksas = rastiIndeksaPagalId(knygos, id);

    if (indeksas == -1) {
        cout << "Knyga su ID " << id << " nerasta." << endl;
        return;
    }

    cout << "\nID | Pavadinimas | Autorius | Metai | Kiekis" << endl;
    cout << "--------------------------------------------------" << endl;
    rodytiKnygosEilute(knygos[indeksas]);
}

// Pagalbines funkcijos

int gautiNaujaId(const vector<Knyga>& knygos) {
    int didziausiasId = 0;
    for (const Knyga& k : knygos) {
        if (k.id > didziausiasId) {
            didziausiasId = k.id;
        }
    }
    return didziausiasId + 1;
}

int rastiIndeksaPagalId(const vector<Knyga>& knygos, int id) {
    for (int i = 0; i < (int)knygos.size(); i++) {
        if (knygos[i].id == id) {
            return i;
        }
    }
    return -1;
}

// crud funkcijos

void pridetiKnyga(vector<Knyga>& knygos) {
    Knyga nauja;
    nauja.id = gautiNaujaId(knygos);

    cin.ignore();

    cout << "\nKnygos pavadinimas: ";
    getline(cin, nauja.pavadinimas);

    cout << "Autorius: ";
    getline(cin, nauja.autorius);

    cout << "Leidimo metai: ";
    cin >> nauja.metai;

    cout << "Kiekis bibliotekoje: ";
    cin >> nauja.kiekis;

    knygos.push_back(nauja);
    cout << "Knyga sekmingai pridetai. Jos ID: " << nauja.id << endl;
}

void redaguotiKnyga(vector<Knyga>& knygos) {
    int id;
    cout << "\nIveskite knygos ID, kuria norite redaguoti: ";
    cin >> id;

    int indeksas = rastiIndeksaPagalId(knygos, id);

    if (indeksas == -1) {
        cout << "Knyga su ID " << id << " nerasta." << endl;
        return;
    }

    cin.ignore();

    cout << "Naujas pavadinimas: ";
    getline(cin, knygos[indeksas].pavadinimas);

    cout << "Naujas autorius: ";
    getline(cin, knygos[indeksas].autorius);

    cout << "Nauji leidimo metai: ";
    cin >> knygos[indeksas].metai;

    cout << "Naujas kiekis: ";
    cin >> knygos[indeksas].kiekis;

    cout << "Knyga sekmingai atnaujinta." << endl;
}

void istrintiKnyga(vector<Knyga>& knygos) {
    int id;
    cout << "\nIveskite knygos ID, kuria norite istrinti: ";
    cin >> id;

    int indeksas = rastiIndeksaPagalId(knygos, id);

    if (indeksas == -1) {
        cout << "Knyga su ID " << id << " nerasta." << endl;
        return;
    }

    knygos.erase(knygos.begin() + indeksas);
    cout << "Knyga sekmingai istrinta." << endl;
}

// papildomos funkcijos

void paieskaPagalAutoriu(const vector<Knyga>& knygos) {
    cin.ignore();

    string ieskomasAutorius;
    cout << "\nIveskite autoriaus varda (ar dali varda): ";
    getline(cin, ieskomasAutorius);

    bool rasta = false;
    cout << "\nPaieskos rezultatai:" << endl;

    for (const Knyga& k : knygos) {
        if (k.autorius.find(ieskomasAutorius) != string::npos) {
            rodytiKnygosEilute(k);
            rasta = true;
        }
    }

    if (!rasta) {
        cout << "Knygu su tokiu autoriumi nerasta." << endl;
    }
}

void rikiuotiPagalMetus(vector<Knyga>& knygos) {
    for (int i = 0; i < (int)knygos.size() - 1; i++) {
        for (int j = 0; j < (int)knygos.size() - 1 - i; j++) {
            if (knygos[j].metai > knygos[j + 1].metai) {
                Knyga laikina = knygos[j];
                knygos[j] = knygos[j + 1];
                knygos[j + 1] = laikina;
            }
        }
    }

    cout << "\nKnygos surikiuotos pagal leidimo metus." << endl;
    rodytiVisasKnygas(knygos);
}