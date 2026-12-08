// buku.cpp - Implementasi Modul Buku (F1, F5, F6, Merge Sort Rekursif)
// Penanggung Jawab: Putu Surya Giri Natha (NIM 260530911148) - Mahasiswa A

#include "sipus.h"
#include <iostream>
#include <iomanip>
#include <cctype>

// ---------- Utilitas Internal ----------
static void perbesarKapasitas(DaftarBuku& d) {
    int kapBaru = (d.kapasitas <= 0) ? KAPASITAS_AWAL : d.kapasitas * 2;
    Buku* blokBaru = new Buku[kapBaru];
    for (int i = 0; i < d.n; ++i) {
        blokBaru[i] = d.data[i];
    }
    delete[] d.data;
    d.data = blokBaru;
    d.kapasitas = kapBaru;
}

// Pembanding dua record Buku sesuai kriteria:
// 1 = kode (naik), 2 = judul (naik, case-insensitive), 3 = totalDipinjam (turun)
static bool lebihDahulu(const Buku& a, const Buku& b, int kriteria) {
    if (kriteria == 1) {
        return a.kode < b.kode;
    } else if (kriteria == 2) {
        string ja = keHurufKecil(a.judul);
        string jb = keHurufKecil(b.judul);
        if (ja != jb) return ja < jb;
        return a.kode < b.kode;
    } else {
        if (a.totalDipinjam != b.totalDipinjam) {
            return a.totalDipinjam > b.totalDipinjam;
        }
        return a.kode < b.kode;
    }
}

// ---------- Manajemen Memori Dinamis ----------
void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// ---------- Validasi & Utilitas String ----------
bool validasiFormatKode(const string& kode, const string& prefix) {
    if (kode.size() != prefix.size() + 3) return false;
    if (kode.compare(0, prefix.size(), prefix) != 0) return false;
    for (size_t i = prefix.size(); i < kode.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(kode[i]))) return false;
    }
    return true;
}

string keHurufKecil(const string& s) {
    string hasil = s;
    for (size_t i = 0; i < hasil.size(); ++i) {
        hasil[i] = static_cast<char>(tolower(static_cast<unsigned char>(hasil[i])));
    }
    return hasil;
}

// ---------- F1: Kelola Buku ----------
bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!validasiFormatKode(b.kode, "BK-")) return false;
    if (b.judul.empty() || b.penulis.empty()) return false;
    if (b.kategori < 0 || b.kategori >= JML_KATEGORI) return false;
    if (b.tahun < 1500 || b.tahun > 2100 || b.stok < 0) return false;
    if (cariKode(d, b.kode) != nullptr) return false; // Tolak kode ganda

    if (d.n >= d.kapasitas) {
        perbesarKapasitas(d);
    }
    d.data[d.n] = b;
    d.n++;
    return true;
}

bool ubahBuku(DaftarBuku& d, const string& kode, const string& judulBaru,
              const string& penulisBaru, int kategoriBaru, int tahunBaru, int stokBaru) {
    Buku* bk = cariKode(d, kode);
    if (bk == nullptr) return false;
    if (judulBaru.empty() || penulisBaru.empty()) return false;
    if (kategoriBaru < 0 || kategoriBaru >= JML_KATEGORI) return false;
    if (tahunBaru < 1500 || tahunBaru > 2100 || stokBaru < 0) return false;

    bk->judul = judulBaru;
    bk->penulis = penulisBaru;
    bk->kategori = kategoriBaru;
    bk->tahun = tahunBaru;
    bk->stok = stokBaru;
    return true;
}

bool hapusBuku(DaftarBuku& d, const string& kode) {
    int idx = -1;
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].kode == kode) {
            idx = i;
            break;
        }
    }
    if (idx == -1) return false;

    for (int i = idx; i < d.n - 1; ++i) {
        d.data[i] = d.data[i + 1];
    }
    d.n--;
    return true;
}

bool hapusBukuAman(DaftarBuku& d, const DaftarTransaksi& t, const string& kode) {
    if (bukuSedangDipinjam(t, kode)) {
        return false; // Aturan bisnis: buku yang masih dipinjam dilarang dihapus
    }
    return hapusBuku(d, kode);
}

void tampilDaftarBuku(const DaftarBuku& d) {
    if (d.n == 0) {
        cout << ">> Belum ada data buku.\n";
        return;
    }
    cout << "\n" << left
         << setw(9)  << "Kode"
         << setw(26) << "Judul"
         << setw(18) << "Penulis"
         << setw(14) << "Kategori"
         << setw(6)  << "Thn"
         << setw(6)  << "Stok"
         << setw(8)  << "Dipinjam" << "\n";
    cout << string(87, '-') << "\n";
    for (int i = 0; i < d.n; ++i) {
        const Buku& b = d.data[i];
        string jdl = (b.judul.size() > 24) ? b.judul.substr(0, 21) + "..." : b.judul;
        string pnl = (b.penulis.size() > 16) ? b.penulis.substr(0, 13) + "..." : b.penulis;
        cout << left
             << setw(9)  << b.kode
             << setw(26) << jdl
             << setw(18) << pnl
             << setw(14) << NAMA_KATEGORI[b.kategori]
             << setw(6)  << b.tahun
             << setw(6)  << b.stok
             << setw(8)  << b.totalDipinjam << "\n";
    }
    cout << "Total buku: " << d.n << " (Kapasitas array dinamis: " << d.kapasitas << ")\n";
}

// ---------- F5: Pencarian Buku ----------
Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].kode == kode) {
            return &d.data[i];
        }
    }
    return nullptr;
}

const Buku* cariKode(const DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].kode == kode) {
            return &d.data[i];
        }
    }
    return nullptr;
}

int hitungCariJudul(const DaftarBuku& d, const string& kata) {
    if (kata.empty()) return 0;
    string pola = keHurufKecil(kata);
    int ketemu = 0;
    for (int i = 0; i < d.n; ++i) {
        if (keHurufKecil(d.data[i].judul).find(pola) != string::npos) {
            ketemu++;
        }
    }
    return ketemu;
}

void cariJudul(const DaftarBuku& d, const string& kata) {
    string pola = keHurufKecil(kata);
    int ketemu = 0;
    cout << "\nHasil pencarian judul \"" << kata << "\":\n";
    for (int i = 0; i < d.n; ++i) {
        if (!pola.empty() && keHurufKecil(d.data[i].judul).find(pola) != string::npos) {
            cout << " - [" << d.data[i].kode << "] " << d.data[i].judul
                 << " (" << d.data[i].penulis << ", " << NAMA_KATEGORI[d.data[i].kategori]
                 << ", Stok: " << d.data[i].stok << ")\n";
            ketemu++;
        }
    }
    if (ketemu == 0) {
        cout << ">> Tidak ditemukan buku yang cocok.\n";
    } else {
        cout << ">> Ditemukan " << ketemu << " buku.\n";
    }
}

// Binary Search Rekursif (prasyarat: arr[kiri..kanan] terurut naik berdasarkan kode)
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode) {
    if (kiri > kanan) {
        return -1; // Basis rekursi: rentang kosong, tidak ditemukan
    }
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) {
        return tengah; // Basis rekursi: ditemukan
    }
    if (kode < arr[tengah].kode) {
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    }
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

// ---------- F6: Pengurutan Manual & Fitur Tambahan (b) Merge Sort Rekursif ----------
long long urutkanInsertion(DaftarBuku& d, int kriteria) {
    long long perbandingan = 0;
    for (int i = 1; i < d.n; ++i) {
        Buku kunci = d.data[i]; // Salin record utuh
        int j = i - 1;
        while (j >= 0) {
            perbandingan++;
            if (lebihDahulu(kunci, d.data[j], kriteria)) {
                d.data[j + 1] = d.data[j];
                j--;
            } else {
                break;
            }
        }
        d.data[j + 1] = kunci;
    }
    return perbandingan;
}

void urutkanKode(DaftarBuku& d) {
    urutkanInsertion(d, 1);
}

static void gabungMerge(Buku arr[], int kiri, int tengah, int kanan,
                        int kriteria, long long& perbandingan) {
    int nKiri = tengah - kiri + 1;
    int nKanan = kanan - tengah;

    Buku* L = new Buku[nKiri];
    Buku* R = new Buku[nKanan];

    for (int i = 0; i < nKiri; ++i)  L[i] = arr[kiri + i];
    for (int j = 0; j < nKanan; ++j) R[j] = arr[tengah + 1 + j];

    int i = 0, j = 0, k = kiri;
    while (i < nKiri && j < nKanan) {
        perbandingan++;
        if (lebihDahulu(L[i], R[j], kriteria)) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < nKiri)  arr[k++] = L[i++];
    while (j < nKanan) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

static void mergeSortRekursif(Buku arr[], int kiri, int kanan,
                              int kriteria, long long& perbandingan) {
    if (kiri >= kanan) return; // Basis rekursi: sub-array <= 1 elemen
    int tengah = kiri + (kanan - kiri) / 2;
    mergeSortRekursif(arr, kiri, tengah, kriteria, perbandingan);
    mergeSortRekursif(arr, tengah + 1, kanan, kriteria, perbandingan);
    gabungMerge(arr, kiri, tengah, kanan, kriteria, perbandingan);
}

long long urutkanMergeSort(DaftarBuku& d, int kriteria) {
    long long perbandingan = 0;
    if (d.n > 1) {
        mergeSortRekursif(d.data, 0, d.n - 1, kriteria, perbandingan);
    }
    return perbandingan;
}
