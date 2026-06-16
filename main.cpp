#ifndef KNYGA_H
#define KNYGA_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Konstantos
const string FAILO_PAVADINIMAS = "knygos.txt";
const char SKYRIKLIS = ';';

// Knygo struktura
struct Knyga {
    int id;
    string pavadinimas;
    string autorius;
    int metai;
    int kiekis;
};

// Funcikju prototipai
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

#endif // KNYGA_H