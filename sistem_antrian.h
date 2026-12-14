#ifndef SISTEM_ANTRIAN_H
#define SISTEM_ANTRIAN_H
#include "pasien.h"
#include <string>

// Node untuk Singly Linked List
struct Node {
    Pasien data;
    Node* next;
};

class SistemAntrean {
private:
    // Pointer Queue untuk antrean aktif
    Node* front;
    Node* rear;
    int jumlahAntrean;

    // Pointer Singly Linked List untuk riwayat pasien
    Node* headRiwayat;
    Node* tailRiwayat;

    // Counter nomor urut harian tiap poli
    int noUmum;
    int noGigi;
    int noAnak;
    int noIGD;

    string generateNomor(int poli);
    string getWaktuSekarang();
    void enqueue(Pasien p);
    bool dequeue(bool filterPoli, int poliTarget, Pasien& hasil);
    void tambahRiwayat(Pasien p);

public:
    SistemAntrean();
    ~SistemAntrean();

    bool isEmpty();
    int getJumlahAntrean();

    Pasien daftarPasien(string nama, int umur, string keluhan, int poli, int prioritas);
    bool panggilPasien(bool filterPoli, int poliTarget, Pasien& dipanggil);
    void tampilkanAntrean();
    void cariPasien(string keyword);
    bool updatePasien(string nomor, string namaBaru, int umurBaru, string keluhanBaru);
    bool batalkanAntrean(string nomor);
    void tampilkanRiwayat();
    bool eksporLaporan(string namaFile);
};

#endif
