#ifndef PASIEN_H
#define PASIEN_H

#include <string>
using namespace std;

// Kode Poli: 1 = Umum, 2 = Gigi, 3 = Anak, 4 = IGD
// Kode Prioritas: 1 = Darurat, 2 = Prioritas (Lansia/Ibu Hamil), 3 = Reguler

struct Pasien {
    string noAntrean;
    string nama;
    int umur;
    string keluhan;
    int poli;
    int prioritas;
    string jamDaftar;
    string status;
};

string getNamaPoli(int kodePoli);
string getKodePoli(int kodePoli);
string getNamaPrioritas(int kodePrioritas);

#endif