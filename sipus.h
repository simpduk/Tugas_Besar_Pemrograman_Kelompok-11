// sipus.h - Definisi konstanta, tipe data struct, dan prototipe fungsi SiPus
// Kelompok 11 - Pemrograman dan Struktur Data (Kelas E)
// Anggota 1 (Mahasiswa A): Putu Surya Giri Natha (260530911148)
// Anggota 2 (Mahasiswa B): Aura Yoshua Eka Putra Sarwanta (260530911132)

#ifndef SIPUS_H
#define SIPUS_H

#include <string>
using namespace std;

// ==================== KONSTANTA GLOBAL ====================
const int JML_KATEGORI   = 5;     // Jumlah baris matriks rekap 2D
const int JML_BULAN      = 12;    // Jumlah kolom matriks rekap 2D
const int MAKS_PINJAM    = 3;     // Maksimal buku dipinjam per anggota
const int LAMA_PINJAM    = 7;     // Lama peminjaman normal (hari)
const int DENDA_HARIAN   = 1000;  // Denda keterlambatan (Rupiah/hari)
const int KAPASITAS_AWAL = 4;     // Kapasitas awal array dinamis (<= 4)

const string NAMA_KATEGORI[JML_KATEGORI] = {
    "Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"
};

// ==================== DEFINISI STRUCT ====================
struct Tanggal {
    int hari;
    int bulan;
    int tahun;
};

struct Buku {
    string kode;          // Format "BK-001"
    string judul;
    string penulis;
    int kategori;         // 0 .. JML_KATEGORI - 1
    int tahun;
    int stok;             // Eksemplar tersedia
    int totalDipinjam;    // Statistik jumlah peminjaman
};

struct Anggota {
    string id;            // Format "AG-001"
    string nama;
    string prodi;
    int sedangPinjam;     // 0 .. MAKS_PINJAM
};

struct Transaksi {
    int nomor;
    string idAnggota;
    string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali;   // Diisi saat buku dikembalikan
    bool selesai;
    int denda;
};

// Pembungkus array dinamis (alamat heap, jumlah elemen aktif, kapasitas)
struct DaftarBuku {
    Buku* data;
    int n;
    int kapasitas;
};

struct DaftarAnggota {
    Anggota* data;
    int n;
    int kapasitas;
};

struct DaftarTransaksi {
    Transaksi* data;
    int n;
    int kapasitas;
};

// ==================== MODUL BUKU (Mahasiswa A) ====================
void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool validasiFormatKode(const string& kode, const string& prefix);
string keHurufKecil(const string& s);

bool tambahBuku(DaftarBuku& d, const Buku& b);
bool ubahBuku(DaftarBuku& d, const string& kode, const string& judulBaru,
              const string& penulisBaru, int kategoriBaru, int tahunBaru, int stokBaru);
bool hapusBuku(DaftarBuku& d, const string& kode);
bool hapusBukuAman(DaftarBuku& d, const DaftarTransaksi& t, const string& kode);

Buku* cariKode(DaftarBuku& d, const string& kode);
const Buku* cariKode(const DaftarBuku& d, const string& kode);
void cariJudul(const DaftarBuku& d, const string& kata);
int hitungCariJudul(const DaftarBuku& d, const string& kata);

void urutkanKode(DaftarBuku& d);
long long urutkanInsertion(DaftarBuku& d, int kriteria);
long long urutkanMergeSort(DaftarBuku& d, int kriteria);
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode);
void tampilDaftarBuku(const DaftarBuku& d);

// ==================== MODUL ANGGOTA (Mahasiswa B) ====================
void inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void bebaskan(DaftarAnggota& d);

bool tambahAnggota(DaftarAnggota& d, const Anggota& a);
bool ubahAnggota(DaftarAnggota& d, const string& id,
                 const string& namaBaru, const string& prodiBaru);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
const Anggota* cariAnggota(const DaftarAnggota& d, const string& id);
void tampilDaftarAnggota(const DaftarAnggota& d);

// ==================== MODUL TRANSAKSI & LAPORAN (Mahasiswa B) ====================
void inisialisasi(DaftarTransaksi& d, int kapasitasAwal);
void bebaskan(DaftarTransaksi& d);

bool tanggalValid(const Tanggal& t);
int selisihHari(const Tanggal& awal, const Tanggal& akhir);
Tanggal tambahHari(const Tanggal& t, int hari);
void hitungDenda(const Tanggal& tglPinjam, const Tanggal& tglKembali,
                 int& hariTerlambat, int& denda);
bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kodeBuku);

bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl);

int totalDendaRekursif(const Transaksi arr[], int n);
int tampilRiwayatRekursif(const Transaksi arr[], int idx, int n,
                          const string& idAnggota);

void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN]);
void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]);

// ==================== FITUR TAMBAHAN: BERKAS (<fstream>) ====================
bool simpanData(const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t, const string& prefixBerkas);
bool muatData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
              const string& prefixBerkas);

#endif
