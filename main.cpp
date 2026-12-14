#include "sistem_antrian.h"
#include <iostream>
#include <limits>
#include <string>
#include <sstream>
#include <cctype>

using namespace std;

string rapikanTeks(string teks) {
    size_t awal = teks.find_first_not_of(" \t\r\n");
    if (awal == string::npos) return "";
    size_t akhir = teks.find_last_not_of(" \t\r\n");
    return teks.substr(awal, akhir - awal + 1);
}

int inputAngka(string pesan, int min, int max) {
    string baris;
    int angka;

    while (true) {
        cout << pesan;
        if (!getline(cin, baris)) {
            cin.clear();
            continue;
        }

        // Pastikan seluruh input benar-benar berupa angka, bukan "12abc".
        stringstream ss(baris);
        char sisa;
        if ((ss >> angka) && !(ss >> sisa) && angka >= min && angka <= max) {
            return angka;
        }

        cout << "Input tidak valid. Masukkan angka bulat " << min
             << "-" << max << " tanpa karakter tambahan.\n";
    }
}

string inputTeks(string pesan) {
    string teks;
    while (true) {
        cout << pesan;
        if (!getline(cin, teks)) {
            cin.clear();
            continue;
        }

        teks = rapikanTeks(teks);
        if (!teks.empty()) return teks;

        cout << "Input tidak boleh kosong atau hanya berisi spasi.\n";
    }
}

int main() {
    SistemAntrean klinik;
    int pilihan;

    do {
        cout << "\n==============================\n";
        cout << "    SISTEM ANTREAN KLINIK\n";
        cout << "    Antrean Aktif: " << klinik.getJumlahAntrean() << " pasien\n";
        cout << "==============================\n";
        cout << "1. Daftar Pasien Baru\n";
        cout << "2. Panggil Pasien\n";
        cout << "3. Lihat Daftar Antrean\n";
        cout << "4. Cari Pasien\n";
        cout << "5. Batalkan Antrean\n";
        cout << "6. Riwayat & Statistik\n";
        cout << "7. Simpan Laporan (.txt)\n";
        cout << "8. Update Data Pasien\n";
        cout << "0. Keluar\n";
        cout << "------------------------------\n";

        pilihan = inputAngka("Pilih menu: ", 0, 8);

        if (pilihan == 1) {
            cout << "\n--- Daftar Pasien Baru ---\n";
            string nama = inputTeks("Nama pasien   : ");
            int umur = inputAngka("Umur          : ", 0, 130);
            string keluhan = inputTeks("Keluhan       : ");

            cout << "Poli (1. Umum | 2. Gigi | 3. Anak | 4. IGD)\n";
            int poli = inputAngka("Pilih poli    : ", 1, 4);

            int prioritas = REGULER;
            if (poli == POLI_IGD) {
                prioritas = DARURAT;
                cout << "Catatan: Pasien IGD otomatis masuk prioritas Darurat.\n";
            } else {
                cout << "Kategori (1. Darurat | 2. Prioritas/Lansia | 3. Reguler)\n";
                prioritas = inputAngka("Pilih kategori: ", 1, 3);
            }

            Pasien p = klinik.daftarPasien(nama, umur, keluhan, poli, prioritas);
            cout << "\nBerhasil terdaftar! Nomor antrean Anda: " << p.nomorAntrean
                 << " (" << namaPoli(p.poli) << " - " << namaPrioritas(p.prioritas) << ")\n";
        }
        else if (pilihan == 2) {
            cout << "\n--- Panggil Pasien ---\n";
            cout << "1. Panggil antrean terdepan (Semua Poli)\n";
            cout << "2. Panggil berdasarkan poli tertentu\n";
            int mode = inputAngka("Pilihan: ", 1, 2);

            bool filter = (mode == 2);
            int poliTarget = POLI_UMUM;
            if (filter) {
                poliTarget = inputAngka("Pilih poli (1. Umum | 2. Gigi | 3. Anak | 4. IGD): ", 1, 4);
            }

            Pasien dipanggil;
            if (klinik.panggilPasien(filter, poliTarget, dipanggil)) {
                cout << "\nPanggilan untuk nomor " << dipanggil.nomorAntrean
                     << " atas nama " << dipanggil.nama
                     << ", silakan menuju " << namaPoli(dipanggil.poli) << ".\n";
            } else {
                cout << "\nTidak ada antrean yang sesuai.\n";
            }
        }
        else if (pilihan == 3) {
            klinik.tampilkanAntrean();
        }
        else if (pilihan == 4) {
            string cari = inputTeks("\nMasukkan nama atau nomor antrean: ");
            klinik.cariPasien(cari);
        }
        else if (pilihan == 5) {
            string kode = inputTeks("\nMasukkan nomor antrean yang dibatalkan: ");
            if (klinik.batalkanAntrean(kode)) {
                cout << "Antrean " << kode << " berhasil dibatalkan.\n";
            } else {
                cout << "Nomor antrean tidak ditemukan.\n";
            }
        }
        else if (pilihan == 6) {
            klinik.tampilkanRiwayat();
        }
        else if (pilihan == 7) {
            if (klinik.eksporLaporan("laporan_klinik.txt")) {
                cout << "\nLaporan tersimpan ke laporan_klinik.txt\n";
            } else {
                cout << "\nGagal menyimpan laporan.\n";
            }
        }
        else if (pilihan == 8) {
            cout << "\n--- Update Data Pasien ---\n";
            cout << "Update hanya tersedia untuk pasien yang masih menunggu.\n";
            string nomor = inputTeks("Nomor antrean pasien: ");

            cout << "\nMasukkan data pasien yang baru.\n";
            string nama = inputTeks("Nama pasien baru : ");
            int umur = inputAngka("Umur baru         : ", 0, 130);
            string keluhan = inputTeks("Keluhan baru      : ");

            if (klinik.updatePasien(nomor, nama, umur, keluhan)) {
                cout << "\nData pasien berhasil diperbarui.\n";
            } else {
                cout << "\nPasien tidak ditemukan pada antrean aktif. "
                     << "Pastikan nomor antrean benar dan pasien belum selesai/dibatalkan.\n";
            }
        }

    } while (pilihan != 0);

    cout << "Program selesai.\n";
    return 0;
}
