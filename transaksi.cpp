// transaksi.cpp - Implementasi Modul Transaksi, Laporan 2D, Rekursi, & Berkas (F3, F4, F7, F8)
// Penanggung Jawab: Aura Yoshua Eka Putra Sarwanta (NIM 260530911132) - Mahasiswa B

#include "sipus.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>

// ---------- Utilitas Internal ----------
static void perbesarKapasitas(DaftarTransaksi& d) {
    int kapBaru = (d.kapasitas <= 0) ? KAPASITAS_AWAL : d.kapasitas * 2;
    Transaksi* blokBaru = new Transaksi[kapBaru];
    for (int i = 0; i < d.n; ++i) {
        blokBaru[i] = d.data[i];
    }
    delete[] d.data;
    d.data = blokBaru;
    d.kapasitas = kapBaru;
}

static bool isKabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
}

static int jumlahHariBulan(int bulan, int tahun) {
    static const int hariBulan[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (bulan < 1 || bulan > 12) return 0;
    if (bulan == 2 && isKabisat(tahun)) return 29;
    return hariBulan[bulan - 1];
}

// Konversi tanggal Gregorian ke nomor hari absolut (algoritma Howard Hinnant)
static int keNomorHari(const Tanggal& t) {
    int y = t.tahun - (t.bulan <= 2 ? 1 : 0);
    int era = (y >= 0 ? y : y - 399) / 400;
    int yoe = y - era * 400;
    int doy = (153 * (t.bulan + (t.bulan > 2 ? -3 : 9)) + 2) / 5 + t.hari - 1;
    int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

static Tanggal dariNomorHari(int z) {
    z += 719468;
    int era = (z >= 0 ? z : z - 146096) / 146097;
    int doe = z - era * 146097;
    int yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    int y = yoe + era * 400;
    int doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    int mp = (5 * doy + 2) / 153;
    int d = doy - (153 * mp + 2) / 5 + 1;
    int m = mp + (mp < 10 ? 3 : -9);
    y += (m <= 2 ? 1 : 0);
    return {d, m, y};
}

// ---------- Manajemen Memori Dinamis ----------
void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Transaksi[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// ---------- Utilitas Tanggal & Perhitungan Denda ----------
bool tanggalValid(const Tanggal& t) {
    if (t.tahun < 1900 || t.tahun > 2100) return false;
    if (t.bulan < 1 || t.bulan > 12) return false;
    return t.hari >= 1 && t.hari <= jumlahHariBulan(t.bulan, t.tahun);
}

int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return keNomorHari(akhir) - keNomorHari(awal);
}

Tanggal tambahHari(const Tanggal& t, int hari) {
    return dariNomorHari(keNomorHari(t) + hari);
}

// Fungsi dengan parameter keluaran (reference) untuk F4
void hitungDenda(const Tanggal& tglPinjam, const Tanggal& tglKembali,
                 int& hariTerlambat, int& denda) {
    int lama = selisihHari(tglPinjam, tglKembali);
    if (lama > LAMA_PINJAM) {
        hariTerlambat = lama - LAMA_PINJAM;
        denda = hariTerlambat * DENDA_HARIAN;
    } else {
        hariTerlambat = 0;
        denda = 0;
    }
}

bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kodeBuku) {
    for (int i = 0; i < t.n; ++i) {
        if (!t.data[i].selesai && t.data[i].kodeBuku == kodeBuku) {
            return true;
        }
    }
    return false;
}

// ---------- F3: Peminjaman Buku ----------
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl) {
    if (!tanggalValid(tgl)) return false;

    Anggota* ag = cariAnggota(a, idAg);
    Buku* bk = cariKode(b, kodeBk);

    if (ag == nullptr || bk == nullptr) return false;
    if (ag->sedangPinjam >= MAKS_PINJAM) return false;
    if (bk->stok <= 0) return false;

    if (t.n >= t.kapasitas) {
        perbesarKapasitas(t);
    }

    int nomorBaru = (t.n == 0) ? 1 : (t.data[t.n - 1].nomor + 1);
    Transaksi tr;
    tr.nomor = nomorBaru;
    tr.idAnggota = idAg;
    tr.kodeBuku = kodeBk;
    tr.tglPinjam = tgl;
    tr.tglKembali = {0, 0, 0};
    tr.selesai = false;
    tr.denda = 0;

    t.data[t.n] = tr;
    t.n++;

    // Perbarui stok buku & jumlah pinjaman anggota melalui pointer
    bk->stok--;
    bk->totalDipinjam++;
    ag->sedangPinjam++;
    return true;
}

// ---------- F4: Pengembalian Buku ----------
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl) {
    if (!tanggalValid(tgl)) return false;

    Transaksi* tr = nullptr;
    for (int i = 0; i < t.n; ++i) {
        if (t.data[i].nomor == nomor) {
            tr = &t.data[i];
            break;
        }
    }
    if (tr == nullptr || tr->selesai) return false;
    if (selisihHari(tr->tglPinjam, tgl) < 0) return false; // Tanggal kembali < pinjam

    int hariTelat = 0;
    int dendaHit = 0;
    hitungDenda(tr->tglPinjam, tgl, hariTelat, dendaHit);

    tr->tglKembali = tgl;
    tr->selesai = true;
    tr->denda = dendaHit;

    Buku* bk = cariKode(b, tr->kodeBuku);
    Anggota* ag = cariAnggota(a, tr->idAnggota);
    if (bk != nullptr) bk->stok++;
    if (ag != nullptr && ag->sedangPinjam > 0) ag->sedangPinjam--;

    return true;
}

// ---------- F8: Fungsi Rekursif pada Array of Struct ----------
int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n <= 0) {
        return 0; // Basis rekursi
    }
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

int tampilRiwayatRekursif(const Transaksi arr[], int idx, int n,
                          const string& idAnggota) {
    if (idx >= n) {
        return 0; // Basis rekursi
    }
    int hitungSaatIni = 0;
    if (arr[idx].idAnggota == idAnggota) {
        const Transaksi& tr = arr[idx];
        cout << " - No#" << setw(3) << tr.nomor
             << " | Buku: " << tr.kodeBuku
             << " | Pinjam: " << setfill('0') << setw(2) << tr.tglPinjam.hari << "/"
             << setw(2) << tr.tglPinjam.bulan << "/" << tr.tglPinjam.tahun << setfill(' ');
        if (tr.selesai) {
            cout << " | Kembali: " << setfill('0') << setw(2) << tr.tglKembali.hari << "/"
                 << setw(2) << tr.tglKembali.bulan << "/" << tr.tglKembali.tahun << setfill(' ')
                 << " | Denda: Rp" << tr.denda << "\n";
        } else {
            cout << " | Status: DIPINJAM\n";
        }
        hitungSaatIni = 1;
    }
    return hitungSaatIni + tampilRiwayatRekursif(arr, idx + 1, n, idAnggota);
}

// ---------- F7: Laporan Rekap 2D (Kategori x Bulan) ----------
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN]) {
    for (int k = 0; k < JML_KATEGORI; ++k) {
        for (int bln = 0; bln < JML_BULAN; ++bln) {
            rekap[k][bln] = 0;
        }
    }
    for (int i = 0; i < t.n; ++i) {
        const Buku* bk = cariKode(b, t.data[i].kodeBuku);
        int blnIdx = t.data[i].tglPinjam.bulan - 1;
        if (bk != nullptr && bk->kategori >= 0 && bk->kategori < JML_KATEGORI
            && blnIdx >= 0 && blnIdx < JML_BULAN) {
            rekap[bk->kategori][blnIdx]++;
        }
    }
}

void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[]) {
    static const string NAMA_BLN[JML_BULAN] = {
        "Jan","Feb","Mar","Apr","Mei","Jun","Jul","Agu","Sep","Okt","Nov","Des"
    };

    cout << "\n==================== REKAP PEMINJAMAN PER KATEGORI x BULAN ====================\n";
    cout << left << setw(13) << "Kategori";
    for (int m = 0; m < JML_BULAN; ++m) {
        cout << right << setw(5) << NAMA_BLN[m];
    }
    cout << right << setw(7) << "Total" << "\n";
    cout << string(80, '-') << "\n";

    int totalKolom[JML_BULAN] = {0};
    int grandTotal = 0;
    int idxPopuler = 0;
    int maksKategori = -1;

    for (int k = 0; k < JML_KATEGORI; ++k) {
        int totalBaris = 0;
        cout << left << setw(13) << namaKategori[k];
        for (int m = 0; m < JML_BULAN; ++m) {
            cout << right << setw(5) << rekap[k][m];
            totalBaris += rekap[k][m];
            totalKolom[m] += rekap[k][m];
        }
        cout << right << setw(7) << totalBaris << "\n";
        grandTotal += totalBaris;
        if (totalBaris > maksKategori) {
            maksKategori = totalBaris;
            idxPopuler = k;
        }
    }

    cout << string(80, '-') << "\n";
    cout << left << setw(13) << "Total";
    for (int m = 0; m < JML_BULAN; ++m) {
        cout << right << setw(5) << totalKolom[m];
    }
    cout << right << setw(7) << grandTotal << "\n";

    if (grandTotal > 0) {
        cout << ">> Kategori terpopuler: " << namaKategori[idxPopuler]
             << " (" << maksKategori << " peminjaman)\n";
    } else {
        cout << ">> Kategori terpopuler: Belum ada transaksi.\n";
    }
}

// ---------- Fitur Tambahan (a): Penyimpanan Berkas (<fstream>) ----------
bool simpanData(const DaftarBuku& b, const DaftarAnggota& a,
                const DaftarTransaksi& t, const string& prefixBerkas) {
    ofstream fBuku(prefixBerkas + "_buku.txt");
    ofstream fAng(prefixBerkas + "_anggota.txt");
    ofstream fTrx(prefixBerkas + "_transaksi.txt");
    if (!fBuku.is_open() || !fAng.is_open() || !fTrx.is_open()) return false;

    for (int i = 0; i < b.n; ++i) {
        fBuku << b.data[i].kode << '|' << b.data[i].judul << '|'
              << b.data[i].penulis << '|' << b.data[i].kategori << '|'
              << b.data[i].tahun << '|' << b.data[i].stok << '|'
              << b.data[i].totalDipinjam << '\n';
    }
    for (int i = 0; i < a.n; ++i) {
        fAng << a.data[i].id << '|' << a.data[i].nama << '|'
             << a.data[i].prodi << '|' << a.data[i].sedangPinjam << '\n';
    }
    for (int i = 0; i < t.n; ++i) {
        const Transaksi& tr = t.data[i];
        fTrx << tr.nomor << '|' << tr.idAnggota << '|' << tr.kodeBuku << '|'
             << tr.tglPinjam.hari << '|' << tr.tglPinjam.bulan << '|' << tr.tglPinjam.tahun << '|'
             << tr.tglKembali.hari << '|' << tr.tglKembali.bulan << '|' << tr.tglKembali.tahun << '|'
             << (tr.selesai ? 1 : 0) << '|' << tr.denda << '\n';
    }
    return true;
}

bool muatData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
              const string& prefixBerkas) {
    ifstream fBuku(prefixBerkas + "_buku.txt");
    ifstream fAng(prefixBerkas + "_anggota.txt");
    ifstream fTrx(prefixBerkas + "_transaksi.txt");
    if (!fBuku.is_open() || !fAng.is_open() || !fTrx.is_open()) return false;

    // Reset daftar sebelum memuat
    bebaskan(b); inisialisasi(b, KAPASITAS_AWAL);
    bebaskan(a); inisialisasi(a, KAPASITAS_AWAL);
    bebaskan(t); inisialisasi(t, KAPASITAS_AWAL);

    auto bacaIntFld = [](stringstream& ss, int& out) -> bool {
        string fld;
        if (!getline(ss, fld, '|')) return false;
        try {
            out = stoi(fld);
        } catch (...) {
            return false;
        }
        return true;
    };

    string baris;
    while (getline(fBuku, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        Buku bk;
        if (!getline(ss, bk.kode, '|')) continue;
        if (!getline(ss, bk.judul, '|')) continue;
        if (!getline(ss, bk.penulis, '|')) continue;
        if (!bacaIntFld(ss, bk.kategori)) continue;
        if (!bacaIntFld(ss, bk.tahun)) continue;
        if (!bacaIntFld(ss, bk.stok)) continue;
        if (!bacaIntFld(ss, bk.totalDipinjam)) continue;
        tambahBuku(b, bk);
    }

    while (getline(fAng, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        Anggota ag;
        if (!getline(ss, ag.id, '|')) continue;
        if (!getline(ss, ag.nama, '|')) continue;
        if (!getline(ss, ag.prodi, '|')) continue;
        if (!bacaIntFld(ss, ag.sedangPinjam)) continue;
        tambahAnggota(a, ag);
    }

    while (getline(fTrx, baris)) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        Transaksi tr;
        int selesaiInt = 0;
        if (!bacaIntFld(ss, tr.nomor)) continue;
        if (!getline(ss, tr.idAnggota, '|')) continue;
        if (!getline(ss, tr.kodeBuku, '|')) continue;
        if (!bacaIntFld(ss, tr.tglPinjam.hari)) continue;
        if (!bacaIntFld(ss, tr.tglPinjam.bulan)) continue;
        if (!bacaIntFld(ss, tr.tglPinjam.tahun)) continue;
        if (!bacaIntFld(ss, tr.tglKembali.hari)) continue;
        if (!bacaIntFld(ss, tr.tglKembali.bulan)) continue;
        if (!bacaIntFld(ss, tr.tglKembali.tahun)) continue;
        if (!bacaIntFld(ss, selesaiInt)) continue;
        if (!bacaIntFld(ss, tr.denda)) continue;
        tr.selesai = (selesaiInt != 0);

        if (t.n >= t.kapasitas) {
            perbesarKapasitas(t);
        }
        t.data[t.n++] = tr;
    }
    return true;
}
