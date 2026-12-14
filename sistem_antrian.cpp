#include "sistem_antrian.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <ctime>
#include <cctype>

using namespace std;

string namaPoli(int poli) {
    switch (poli) {
        case POLI_UMUM: return "Poli Umum";
        case POLI_GIGI: return "Poli Gigi";
        case POLI_ANAK: return "Poli Anak";
        case POLI_IGD:  return "IGD";
        default:        return "Umum";
    }
}

string kodePoli(int poli) {
    switch (poli) {
        case POLI_UMUM: return "UMU";
        case POLI_GIGI: return "GIG";
        case POLI_ANAK: return "ANA";
        case POLI_IGD:  return "IGD";
        default:        return "UMU";
    }
}

string namaPrioritas(int prioritas) {
    switch (prioritas) {
        case DARURAT:   return "Darurat";
        case PRIORITAS: return "Prioritas";
        default:        return "Reguler";
    }
}

// Helper untuk mengubah string jadi huruf kecil saat pencarian
static string kecilkanHuruf(string teks) {
    for (int i = 0; i < (int)teks.length(); i++) {
        teks[i] = tolower((unsigned char)teks[i]);
    }
    return teks;
}

SistemAntrean::SistemAntrean() {
    front = NULL;
    rear  = NULL;
    jumlahAntrean = 0;

    headRiwayat = NULL;
    tailRiwayat = NULL;

    noUmum = 0;
    noGigi = 0;
    noAnak = 0;
    noIGD = 0;
}

SistemAntrean::~SistemAntrean() {
    // Hapus semua node antrean aktif
    while (front != NULL) {
        Node* temp = front;
        front = front->next;
        delete temp;
    }
    rear = NULL;

    // Hapus semua node riwayat
    while (headRiwayat != NULL) {
        Node* temp = headRiwayat;
        headRiwayat = headRiwayat->next;
        delete temp;
    }
    tailRiwayat = NULL;
}

bool SistemAntrean::isEmpty() {
    return front == NULL;
}

int SistemAntrean::getJumlahAntrean() {
    return jumlahAntrean;
}

string SistemAntrean::generateNomor(int poli) {
    int urut = 0;
    if (poli == POLI_UMUM) urut = ++noUmum;
    else if (poli == POLI_GIGI) urut = ++noGigi;
    else if (poli == POLI_ANAK) urut = ++noAnak;
    else if (poli == POLI_IGD) urut = ++noIGD;

    string angka = to_string(urut);
    while (angka.length() < 3) {
        angka = "0" + angka;
    }
    return kodePoli(poli) + "-" + angka;
}

string SistemAntrean::getWaktuSekarang() {
    time_t sekarang = time(0);
    tm* waktuLokal = localtime(&sekarang);
    char buffer[16];
    strftime(buffer, sizeof(buffer), "%H:%M:%S", waktuLokal);
    return string(buffer);
}

// Menambahkan node baru ke Queue (menyesuaikan urutan prioritas)
void SistemAntrean::enqueue(Pasien p) {
    Node* baru = new Node;
    baru->data = p;
    baru->next = NULL;

    // Jika antrean masih kosong
    if (isEmpty()) {
        front = rear = baru;
        jumlahAntrean++;
        return;
    }

    // Jika prioritas pasien baru lebih tinggi dari pasien paling depan
    if (p.prioritas < front->data.prioritas) {
        baru->next = front;
        front = baru;
        jumlahAntrean++;
        return;
    }

    // Jika prioritas sama atau lebih rendah dari antrean paling belakang (tambah di rear)
    if (p.prioritas >= rear->data.prioritas) {
        rear->next = baru;
        rear = baru;
        jumlahAntrean++;
        return;
    }

    // Sisipkan di tengah sesuai urutan prioritas
    Node* curr = front;
    while (curr->next != NULL && curr->next->data.prioritas <= p.prioritas) {
        curr = curr->next;
    }
    baru->next = curr->next;
    curr->next = baru;
    jumlahAntrean++;
}

// Mengambil node paling depan (atau pasien pertama dari poli yang dipilih)
bool SistemAntrean::dequeue(bool filterPoli, int poliTarget, Pasien& hasil) {
    if (isEmpty()) return false;

    Node* prev = NULL;
    Node* curr = front;

    while (curr != NULL) {
        if (!filterPoli || curr->data.poli == poliTarget) {
            hasil = curr->data;

            if (curr == front) {
                front = front->next;
                if (front == NULL) rear = NULL;
            } else {
                prev->next = curr->next;
                if (curr == rear) rear = prev;
            }

            delete curr;
            jumlahAntrean--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

// Menambah data pasien ke akhir Singly Linked List riwayat
void SistemAntrean::tambahRiwayat(Pasien p) {
    Node* baru = new Node;
    baru->data = p;
    baru->next = NULL;

    if (headRiwayat == NULL) {
        headRiwayat = tailRiwayat = baru;
    } else {
        tailRiwayat->next = baru;
        tailRiwayat = baru;
    }
}

Pasien SistemAntrean::daftarPasien(string nama, int umur, string keluhan, int poli, int prioritas) {
    if (poli == POLI_IGD) {
        prioritas = DARURAT;
    }

    Pasien p;
    p.nomorAntrean = generateNomor(poli);
    p.nama = nama;
    p.umur = umur;
    p.keluhan = keluhan;
    p.poli = poli;
    p.prioritas = prioritas;
    p.status = "Menunggu";
    p.waktuDaftar = getWaktuSekarang();
    p.waktuSelesai = "-";

    enqueue(p);
    return p;
}

bool SistemAntrean::panggilPasien(bool filterPoli, int poliTarget, Pasien& dipanggil) {
    if (dequeue(filterPoli, poliTarget, dipanggil)) {
        dipanggil.status = "Selesai";
        dipanggil.waktuSelesai = getWaktuSekarang();
        tambahRiwayat(dipanggil);
        return true;
    }
    return false;
}

void SistemAntrean::tampilkanAntrean() {
    cout << "\n=== DAFTAR ANTREAN AKTIF ===\n";
    if (isEmpty()) {
        cout << "Belum ada pasien dalam antrean.\n";
        return;
    }

    cout << left << setw(5) << "No"
         << setw(10) << "Kode"
         << setw(20) << "Nama Pasien"
         << setw(6) << "Umur"
         << setw(13) << "Poli"
         << setw(12) << "Prioritas"
         << "Estimasi\n";
    cout << "----------------------------------------------------------------------------\n";

    Node* curr = front;
    int no = 1;
    while (curr != NULL) {
        Pasien p = curr->data;
        string namaTampil = p.nama;
        if (namaTampil.length() > 18) {
            namaTampil = namaTampil.substr(0, 15) + "...";
        }

        int estimasi = (no - 1) * 10; // Asumsi 10 menit per pasien
        cout << left << setw(5) << no
             << setw(10) << p.nomorAntrean
             << setw(20) << namaTampil
             << setw(6) << p.umur
             << setw(13) << namaPoli(p.poli)
             << setw(12) << namaPrioritas(p.prioritas)
             << estimasi << " menit\n";

        curr = curr->next;
        no++;
    }
}

// Menampilkan detail lengkap pasien agar fitur Read tidak hanya menampilkan ringkasan.
static void tampilkanDetailPasien(const Pasien& p) {
    cout << "  Nomor antrean : " << p.nomorAntrean << "\n";
    cout << "  Nama          : " << p.nama << "\n";
    cout << "  Umur          : " << p.umur << " tahun\n";
    cout << "  Keluhan       : " << p.keluhan << "\n";
    cout << "  Poli          : " << namaPoli(p.poli) << "\n";
    cout << "  Prioritas     : " << namaPrioritas(p.prioritas) << "\n";
    cout << "  Status        : " << p.status << "\n";
    cout << "  Waktu daftar  : " << p.waktuDaftar << "\n";
    cout << "  Waktu selesai : " << p.waktuSelesai << "\n";
}

void SistemAntrean::cariPasien(string keyword) {
    string kunci = kecilkanHuruf(keyword);
    bool ketemu = false;

    cout << "\n=== HASIL PENCARIAN PASIEN ===\n";

    // Cari di antrean aktif.
    Node* curr = front;
    while (curr != NULL) {
        Pasien p = curr->data;
        if (kecilkanHuruf(p.nomorAntrean).find(kunci) != string::npos ||
            kecilkanHuruf(p.nama).find(kunci) != string::npos) {
            cout << "\n[ANTREAN AKTIF]\n";
            tampilkanDetailPasien(p);
            ketemu = true;
        }
        curr = curr->next;
    }

    // Cari juga di riwayat pasien yang sudah selesai atau dibatalkan.
    Node* r = headRiwayat;
    while (r != NULL) {
        Pasien p = r->data;
        if (kecilkanHuruf(p.nomorAntrean).find(kunci) != string::npos ||
            kecilkanHuruf(p.nama).find(kunci) != string::npos) {
            cout << "\n[RIWAYAT PASIEN]\n";
            tampilkanDetailPasien(p);
            ketemu = true;
        }
        r = r->next;
    }

    if (!ketemu) {
        cout << "Data pasien dengan kata kunci '" << keyword
             << "' tidak ditemukan.\n";
    }
}

// Update data dasar pasien yang masih berada dalam antrean aktif.
// Poli dan prioritas tidak diubah agar urutan antrean tetap konsisten.
bool SistemAntrean::updatePasien(string nomor, string namaBaru,
                                 int umurBaru, string keluhanBaru) {
    string target = kecilkanHuruf(nomor);
    Node* curr = front;

    while (curr != NULL) {
        if (kecilkanHuruf(curr->data.nomorAntrean) == target) {
            curr->data.nama = namaBaru;
            curr->data.umur = umurBaru;
            curr->data.keluhan = keluhanBaru;
            return true;
        }
        curr = curr->next;
    }

    return false;
}

bool SistemAntrean::batalkanAntrean(string nomor) {
    if (isEmpty()) return false;

    string target = kecilkanHuruf(nomor);
    Node* prev = NULL;
    Node* curr = front;

    while (curr != NULL) {
        if (kecilkanHuruf(curr->data.nomorAntrean) == target) {
            Pasien batal = curr->data;
            batal.status = "Dibatalkan";
            batal.waktuSelesai = getWaktuSekarang();

            if (curr == front) {
                front = front->next;
                if (front == NULL) rear = NULL;
            } else {
                prev->next = curr->next;
                if (curr == rear) rear = prev;
            }

            delete curr;
            jumlahAntrean--;
            tambahRiwayat(batal);
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void SistemAntrean::tampilkanRiwayat() {
    int selesai = 0, batal = 0;
    Node* curr = headRiwayat;
    while (curr != NULL) {
        if (curr->data.status == "Selesai") selesai++;
        else if (curr->data.status == "Dibatalkan") batal++;
        curr = curr->next;
    }

    cout << "\n=== STATISTIK & RIWAYAT HARI INI ===\n";
    cout << "Menunggu   : " << jumlahAntrean << " pasien\n";
    cout << "Selesai    : " << selesai << " pasien\n";
    cout << "Dibatalkan : " << batal << " pasien\n";

    if (headRiwayat != NULL) {
        cout << "\nDaftar Riwayat:\n";
        Node* r = headRiwayat;
        while (r != NULL) {
            Pasien p = r->data;
            cout << "- " << p.nomorAntrean << " | " << p.nama
                 << " (" << namaPoli(p.poli) << ") - "
                 << p.status << " [" << p.waktuSelesai << "]\n";
            r = r->next;
        }
    }
}

bool SistemAntrean::eksporLaporan(string namaFile) {
    ofstream file(namaFile);
    if (!file.is_open()) return false;

    file << "LAPORAN ANTREAN KLINIK (Dicetak: " << getWaktuSekarang() << ")\n";
    file << "====================================================\n\n";

    file << "1. ANTREAN AKTIF (" << jumlahAntrean << " pasien):\n";
    Node* curr = front;
    if (curr == NULL) file << "   - Kosong -\n";
    while (curr != NULL) {
        Pasien p = curr->data;
        file << "   " << p.nomorAntrean << " | " << p.nama << " (" << p.umur << " th) | "
             << namaPoli(p.poli) << " | " << namaPrioritas(p.prioritas) << "\n";
        curr = curr->next;
    }

    file << "\n2. RIWAYAT PELAYANAN:\n";
    Node* r = headRiwayat;
    if (r == NULL) file << "   - Belum ada riwayat -\n";
    while (r != NULL) {
        Pasien p = r->data;
        file << "   " << p.nomorAntrean << " | " << p.nama << " | "
             << namaPoli(p.poli) << " | " << p.status << " (" << p.waktuSelesai << ")\n";
        r = r->next;
    }

    file.close();
    return true;
}
