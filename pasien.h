#ifndef PASIEN_H
#define PASIEN_H

#include <string>

using namespace std;

enum JenisPoli {
    POLI_UMUM = 1,
    POLI_GIGI,
    POLI_ANAK,
    POLI_IGD
};

enum TingkatPrioritas {
    DARURAT = 1,
    PRIORITAS,
    REGULER
};

struct Pasien {
    string nomorAntrean;
    string nama;
    int umur;
    string keluhan;
    int poli;
    int prioritas;
    string status;
    string waktuDaftar;
    string waktuSelesai;
};

// Deklarasi fungsi bantu untuk label poli dan prioritas
string namaPoli(int poli);
string kodePoli(int poli);
string namaPrioritas(int prioritas);

#endif
