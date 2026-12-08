// anggota.cpp - Implementasi Modul Anggota (F2)
// Penanggung Jawab: Aura Yoshua Eka Putra Sarwanta (NIM 260530911132) - Mahasiswa B

#include "sipus.h"
#include <iostream>
#include <iomanip>

// ---------- Utilitas Internal ----------
static void perbesarKapasitas(DaftarAnggota& d) {
    int kapBaru = (d.kapasitas <= 0) ? KAPASITAS_AWAL : d.kapasitas * 2;
    Anggota* blokBaru = new Anggota[kapBaru];
    for (int i = 0; i < d.n; ++i) {
        blokBaru[i] = d.data[i];
    }
    delete[] d.data;
    d.data = blokBaru;
    d.kapasitas = kapBaru;
}

// ---------- Manajemen Memori Dinamis ----------
void inisialisasi(DaftarAnggota& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Anggota[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarAnggota& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// ---------- F2: Kelola Anggota ----------
bool tambahAnggota(DaftarAnggota& d, const Anggota& a) {
    if (!validasiFormatKode(a.id, "AG-")) return false;
    if (a.nama.empty() || a.prodi.empty()) return false;
    if (a.sedangPinjam < 0 || a.sedangPinjam > MAKS_PINJAM) return false;
    if (cariAnggota(d, a.id) != nullptr) return false; // Tolak ID ganda

    if (d.n >= d.kapasitas) {
        perbesarKapasitas(d);
    }
    d.data[d.n] = a;
    d.n++;
    return true;
}

bool ubahAnggota(DaftarAnggota& d, const string& id,
                 const string& namaBaru, const string& prodiBaru) {
    Anggota* ag = cariAnggota(d, id);
    if (ag == nullptr) return false;
    if (namaBaru.empty() || prodiBaru.empty()) return false;

    ag->nama = namaBaru;
    ag->prodi = prodiBaru;
    return true;
}

Anggota* cariAnggota(DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].id == id) {
            return &d.data[i];
        }
    }
    return nullptr;
}

const Anggota* cariAnggota(const DaftarAnggota& d, const string& id) {
    for (int i = 0; i < d.n; ++i) {
        if (d.data[i].id == id) {
            return &d.data[i];
        }
    }
    return nullptr;
}

void tampilDaftarAnggota(const DaftarAnggota& d) {
    if (d.n == 0) {
        cout << ">> Belum ada data anggota.\n";
        return;
    }
    cout << "\n" << left
         << setw(9)  << "ID"
         << setw(28) << "Nama"
         << setw(22) << "Program Studi"
         << setw(14) << "Sedang Pinjam" << "\n";
    cout << string(73, '-') << "\n";
    for (int i = 0; i < d.n; ++i) {
        const Anggota& a = d.data[i];
        cout << left
             << setw(9)  << a.id
             << setw(28) << a.nama
             << setw(22) << a.prodi
             << a.sedangPinjam << "/" << MAKS_PINJAM << "\n";
    }
    cout << "Total anggota: " << d.n << " (Kapasitas array dinamis: " << d.kapasitas << ")\n";
}
