# sistem-antrean-klinik
Aplikasi CLI berbasis C++ untuk mengelola antrean pasien klinik. Tugas Besar Praktikum Struktur Data, S1 Teknologi Informasi, Telkom University Kampus Jakarta.

NAMA KELOMPOK ANGGOTA (25-02):
1. Abdul Malik Isnan - 103062500143
2. Bayu Dahri Al Bukhori - 103062500107
3. Rafa Kiransyah Nurdin - 103062500045 
4. Muhammad Rasydan Syafi - 103062500051 
5. Chaylla Refa Zulfa Brilian - 103062500016 

*STRUKTUR DATA* 
Priority Queue : Antrean aktif, diurutkan Darurat, Prioritas, lalu Reguler. Pasien dengan prioritas sama dilayani sesuai urutan datang.
Singly Linked List : Riwayat pasien yang selesai dipanggil atau dibatalkan.

*FITUR*
1. Daftar pasien baru (Create)
2. Panggil pasien, dari semua poli atau poli tertentu
3. Lihat daftar antrean (View)
4. Cari pasien berdasarkan nama atau nomor antrean, dengan detail lengkap (Searching dan Read)
5. Batalkan antrean (Delete)
6. Riwayat dan statistik
7. Simpan laporan ke laporan_klinik.txt
8. Update nama, umur, dan keluhan pasien yang masih menunggu (Update)

*STRUKTUR BERKAS*
pasien.h : Tipe data pasien, enum poli dan prioritas
sistem_antrian.h : Deklarasi node dan ADT sistem antrean
sistem_antrian.cpp : Implementasi operasi antrean dan riwayat
main.cpp : Menu utama dan validasi input

*CARA MENJALANKANNYA*
Terminal : g++ -std=c++11 main.cpp sistem_antrian.cpp -o klinik 
Code Blocks : Buka folder tersebut dan tekan F9 (Build and run)
