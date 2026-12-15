#ifndef SISTEM_ANTRIAN_H
#define SISTEM_ANTRIAN_H

#include "pasien.h"
#include <string>

typedef Pasien infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
};

// Struktur Data 1: Queue untuk antrean aktif
struct Queue {
    address head;
    address tail;
    int count;
};

// Struktur Data 2: Singly Linked List untuk riwayat pasien
struct ListRiwayat {
    address first;
};

// Primitif Queue & Singly Linked List
void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
void createList(ListRiwayat &L);
bool isEmptyList(ListRiwayat L);
address alokasi(infotype data);
void enqueue(Queue &Q, address P);
address dequeue(Queue &Q, bool filterPoli, int poliTarget);
void insertLast(ListRiwayat &L, address P);
void bersihkanMemori(Queue &Q, ListRiwayat &L);

// Operasi Utama Sistem Klinik (CRUD, Searching, View)
string buatNomorAntrean(int poli, int &cUmum, int &cGigi, int &cAnak, int &cIGD);
string getJamSekarang();
void tambahPasien(Queue &Q, infotype dataBaru);
void tampilAntrean(Queue Q);
void detailPasien(Queue Q, ListRiwayat L, string noAntrean);
void cariPasien(Queue Q, ListRiwayat L, string keyword);
address cariNodeAntrean(Queue Q, string noAntrean);
bool updatePasien(Queue &Q, string noAntrean, string namaBaru, int umurBaru, string keluhanBaru, int prioritasBaru);
bool panggilPasien(Queue &Q, ListRiwayat &L, bool filterPoli, int poliTarget, infotype &dataDipanggil);
bool hapusAntrean(Queue &Q, ListRiwayat &L, string noAntrean);
void tampilRiwayat(Queue Q, ListRiwayat L);

#endif