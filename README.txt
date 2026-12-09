====================================================================
SiPus: SISTEM PEMINJAMAN PERPUSTAKAAN MINI
Tugas Besar Proyek - Pemrograman dan Struktur Data (Kelas E)
Program Studi Teknologi Informasi, Fakultas Teknik, Universitas Udayana
====================================================================

IDENTITAS KELOMPOK 11
---------------------
1. Putu Surya Giri Natha           (NIM 260530911148) - (Modul Data: F1, F5, F6)
2. Aura Yoshua Eka Putra Sarwanta  (NIM 260530911132) - (Modul Transaksi & Laporan: F2, F3, F4, F7, F8)

STRUKTUR BERKAS SUMBER (kode/)
------------------------------
- sipus.h        : Konstanta global, definisi struct (Tanggal, Buku, Anggota, Transaksi,
                   DaftarBuku, DaftarAnggota, DaftarTransaksi), dan prototipe seluruh fungsi.
- buku.cpp       : Manajemen array dinamis DaftarBuku, CRUD buku (F1), pencarian kode & judul,
                   binary search rekursif (F5), Insertion Sort & Merge Sort rekursif (F6 + Bonus).
- anggota.cpp    : Manajemen array dinamis DaftarAnggota dan CRUD anggota (F2).
- transaksi.cpp  : Manajemen array dinamis DaftarTransaksi, validasi tanggal & denda,
                   peminjaman (F3), pengembalian (F4), rekap 2D 5x12 (F7), total denda & riwayat
                   rekursif (F8), serta simpan/muat berkas teks <fstream> (Bonus).
- main.cpp       : Antarmuka konsol berbasis menu dengan validasi masukan lengkap.
- uji.cpp        : 23 kasus uji otomatis mencakup F1-F8, fitur tambahan, dan kasus batas.

PERINTAH KOMPILASI (GCC / MinGW - C++17, tanpa warning -Wall)
-------------------------------------------------------------
1. Kompilasi Program Utama:
   g++ -std=c++17 -Wall -Wextra main.cpp buku.cpp anggota.cpp transaksi.cpp -o sipus

2. Kompilasi Program Pengujian Otomatis:
   g++ -std=c++17 -Wall -Wextra uji.cpp buku.cpp anggota.cpp transaksi.cpp -o uji

3. Kompilasi dengan AddressSanitizer (Pengujian Memori):

  g++ -std=c++17 -Wall -Wextra -g -fsanitize=address uji.cpp buku.cpp anggota.cpp transaksi.cpp -o uji_asan./uji_asan

  g++ -std=c++17 -Wall -Wextra -g -fsanitize=address main.cpp buku.cpp anggota.cpp transaksi.cpp -o sipus_asan./sipus_asan

CARA MENJALANKAN PROGRAM
------------------------
- Linux / macOS:
  ./sipus
  ./uji

- Windows (MinGW):
  sipus.exe
  uji.exe

- Pengujian Kebocoran Memori (Linux/macOS):
  ASAN_OPTIONS=detect_leaks=1 ./uji_asan
  ASAN_OPTIONS=detect_leaks=1 ./sipus_asan

CATATAN FITUR TAMBAHAN (Nilai Maksimal)
---------------------------------------
1. Penyimpanan Berkas (<fstream>): Menu 9 menyimpan/memuat data ke berkas teks
   sipus_buku.txt, sipus_anggota.txt, dan sipus_transaksi.txt (juga tersedia opsi
   Muat Data Contoh Siap Demo pada Menu 9 -> 3).
2. Merge Sort Rekursif: Menu 3 -> 5 membandingkan langsung jumlah operasi perbandingan
   antara Insertion Sort manual dan Merge Sort rekursif pada data buku aktif.
