// main.cpp - Program Utama Aplikasi Konsol SiPus (Sistem Peminjaman Perpustakaan Mini)
// Kelompok 11 - Pemrograman dan Struktur Data (Kelas E)
// Anggota 1: Putu Surya Giri Natha (260530911148)
// Anggota 2: Aura Yoshua Eka Putra Sarwanta (260530911132)

#include "sipus.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <sstream>

// ---------- Utilitas Validasi Masukan Pengguna ----------
static bool bacaInt(const string& prompt, int& hasil, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        string baris;
        if (!getline(cin, baris)) return false; // EOF
        stringstream ss(baris);
        int nilai;
        char sisa;
        if ((ss >> nilai) && !(ss >> sisa) && nilai >= minVal && nilai <= maxVal) {
            hasil = nilai;
            return true;
        }
        cout << ">> Masukan tidak valid. Masukkan angka antara "
             << minVal << " sampai " << maxVal << ".\n";
    }
}

static bool bacaTeks(const string& prompt, string& hasil) {
    while (true) {
        cout << prompt;
        if (!getline(cin, hasil)) return false;
        // Hapus spasi awal/akhir
        size_t awal = hasil.find_first_not_of(" \t\r\n");
        size_t akhir = hasil.find_last_not_of(" \t\r\n");
        if (awal != string::npos) {
            hasil = hasil.substr(awal, akhir - awal + 1);
            if (hasil.find('|') != string::npos) {
                cout << ">> Karakter '|' tidak diperbolehkan.\n";
                continue;
            }
            return true;
        }
        cout << ">> Masukan tidak boleh kosong.\n";
    }
}

static bool bacaTanggal(const string& prompt, Tanggal& tgl) {
    while (true) {
        cout << prompt << " (format: DD MM YYYY): ";
        string baris;
        if (!getline(cin, baris)) return false;
        stringstream ss(baris);
        char sisa;
        if ((ss >> tgl.hari >> tgl.bulan >> tgl.tahun) && !(ss >> sisa) && tanggalValid(tgl)) {
            return true;
        }
        cout << ">> Tanggal tidak valid. Contoh benar: 3 11 2026\n";
    }
}

static void muatDataContoh(DaftarBuku& buku, DaftarAnggota& anggota, DaftarTransaksi& transaksi) {
    // 6 buku (otomatis menguji pembesaran kapasitas dari 4 -> 8)
    tambahBuku(buku, {"BK-005", "Jaringan Komputer Dasar", "Tanenbaum", 2, 2021, 2, 0});
    tambahBuku(buku, {"BK-002", "Struktur Data C++", "Wati Putri", 0, 2024, 3, 0});
    tambahBuku(buku, {"BK-001", "Algoritma & Pemrograman", "Budi Santoso", 0, 2023, 2, 0});
    tambahBuku(buku, {"BK-004", "Matematika Diskrit", "Rosen", 3, 2020, 2, 0});
    tambahBuku(buku, {"BK-003", "Sistem Basis Data", "Sari Dewi", 1, 2022, 1, 0});
    tambahBuku(buku, {"BK-006", "Literasi Digital Kampus", "Made Surya", 4, 2025, 4, 0});

    // 5 anggota (otomatis menguji pembesaran kapasitas dari 4 -> 8)
    tambahAnggota(anggota, {"AG-001", "Putu Surya Giri Natha", "Teknologi Informasi", 0});
    tambahAnggota(anggota, {"AG-002", "Aura Yoshua Eka Putra", "Teknologi Informasi", 0});
    tambahAnggota(anggota, {"AG-003", "Ni Luh Ayu Kartika", "Teknik Elektro", 0});
    tambahAnggota(anggota, {"AG-004", "I Komang Adi Pratama", "Teknologi Informasi", 0});
    tambahAnggota(anggota, {"AG-005", "Kadek Bima Mahendra", "Teknik Sipil", 0});

    // Beberapa transaksi contoh lintas kategori & bulan
    pinjamBuku(transaksi, buku, anggota, "AG-001", "BK-001", {10, 1, 2026});
    kembalikanBuku(transaksi, buku, anggota, 1, {16, 1, 2026}); // Tepat waktu (6 hari)

    pinjamBuku(transaksi, buku, anggota, "AG-002", "BK-002", {5, 2, 2026});
    kembalikanBuku(transaksi, buku, anggota, 2, {15, 2, 2026}); // Terlambat 3 hari -> Rp3.000

    pinjamBuku(transaksi, buku, anggota, "AG-003", "BK-003", {12, 3, 2026});
    pinjamBuku(transaksi, buku, anggota, "AG-001", "BK-004", {3, 11, 2026});
    pinjamBuku(transaksi, buku, anggota, "AG-002", "BK-005", {4, 11, 2026});
}

// ---------- Submenu 1: Kelola Buku (F1) ----------
static void menuKelolaBuku(DaftarBuku& buku, const DaftarTransaksi& transaksi) {
    int sub = 0;
    cout << "\n--- Kelola Buku ---\n"
         << "1. Tambah Buku\n2. Ubah Buku\n3. Hapus Buku\n0. Kembali\n";
    if (!bacaInt("Pilih: ", sub, 0, 3) || sub == 0) return;

    if (sub == 1) {
        Buku b;
        b.totalDipinjam = 0;
        if (!bacaTeks("Kode buku (format BK-xxx): ", b.kode)) return;
        if (!validasiFormatKode(b.kode, "BK-")) {
            cout << ">> Gagal: Format kode harus BK- diikuti 3 angka (misal BK-007).\n";
            return;
        }
        if (cariKode(buku, b.kode) != nullptr) {
            cout << ">> Gagal: Kode buku sudah terdaftar.\n";
            return;
        }
        if (!bacaTeks("Judul   : ", b.judul)) return;
        if (!bacaTeks("Penulis : ", b.penulis)) return;
        cout << "Kategori (0=Pemrograman, 1=Basis Data, 2=Jaringan, 3=Matematika, 4=Umum)\n";
        if (!bacaInt("Pilih kategori (0-4): ", b.kategori, 0, JML_KATEGORI - 1)) return;
        if (!bacaInt("Tahun terbit (1900-2100): ", b.tahun, 1900, 2100)) return;
        if (!bacaInt("Stok eksemplar: ", b.stok, 0, 1000)) return;

        if (tambahBuku(buku, b)) {
            cout << ">> Buku " << b.kode << " berhasil ditambahkan.\n";
        } else {
            cout << ">> Gagal menambahkan buku.\n";
        }
    } else if (sub == 2) {
        string kode, judul, penulis;
        int kat = 0, thn = 0, stok = 0;
        if (!bacaTeks("Kode buku yang diubah: ", kode)) return;
        if (cariKode(buku, kode) == nullptr) {
            cout << ">> Gagal: Buku tidak ditemukan.\n";
            return;
        }
        if (!bacaTeks("Judul baru   : ", judul)) return;
        if (!bacaTeks("Penulis baru : ", penulis)) return;
        if (!bacaInt("Kategori baru (0-4): ", kat, 0, JML_KATEGORI - 1)) return;
        if (!bacaInt("Tahun baru (1900-2100): ", thn, 1900, 2100)) return;
        if (!bacaInt("Stok baru: ", stok, 0, 1000)) return;

        if (ubahBuku(buku, kode, judul, penulis, kat, thn, stok)) {
            cout << ">> Data buku " << kode << " berhasil diperbarui.\n";
        }
    } else if (sub == 3) {
        string kode;
        if (!bacaTeks("Kode buku yang dihapus: ", kode)) return;
        if (cariKode(buku, kode) == nullptr) {
            cout << ">> Gagal: Buku tidak ditemukan.\n";
        } else if (bukuSedangDipinjam(transaksi, kode)) {
            cout << ">> Ditolak: Buku " << kode << " masih sedang dipinjam dan tidak boleh dihapus.\n";
        } else if (hapusBukuAman(buku, transaksi, kode)) {
            cout << ">> Buku " << kode << " berhasil dihapus.\n";
        }
    }
}

// ---------- Submenu 2: Kelola Anggota (F2) ----------
static void menuKelolaAnggota(DaftarAnggota& anggota) {
    int sub = 0;
    cout << "\n--- Kelola Anggota ---\n"
         << "1. Tambah Anggota\n2. Ubah Anggota\n3. Tampilkan Daftar Anggota\n0. Kembali\n";
    if (!bacaInt("Pilih: ", sub, 0, 3) || sub == 0) return;

    if (sub == 1) {
        Anggota a;
        a.sedangPinjam = 0;
        if (!bacaTeks("ID anggota (format AG-xxx): ", a.id)) return;
        if (!validasiFormatKode(a.id, "AG-")) {
            cout << ">> Gagal: Format ID harus AG- diikuti 3 angka (misal AG-006).\n";
            return;
        }
        if (cariAnggota(anggota, a.id) != nullptr) {
            cout << ">> Gagal: ID anggota sudah terdaftar.\n";
            return;
        }
        if (!bacaTeks("Nama lengkap : ", a.nama)) return;
        if (!bacaTeks("Program studi: ", a.prodi)) return;
        if (tambahAnggota(anggota, a)) {
            cout << ">> Anggota " << a.id << " berhasil ditambahkan.\n";
        }
    } else if (sub == 2) {
        string id, nama, prodi;
        if (!bacaTeks("ID anggota yang diubah: ", id)) return;
        if (cariAnggota(anggota, id) == nullptr) {
            cout << ">> Gagal: Anggota tidak ditemukan.\n";
            return;
        }
        if (!bacaTeks("Nama baru         : ", nama)) return;
        if (!bacaTeks("Program studi baru: ", prodi)) return;
        if (ubahAnggota(anggota, id, nama, prodi)) {
            cout << ">> Data anggota " << id << " berhasil diperbarui.\n";
        }
    } else if (sub == 3) {
        tampilDaftarAnggota(anggota);
    }
}

// ---------- Submenu 3: Daftar & Pengurutan Buku (F1, F6 + Fitur Tambahan b) ----------
static void menuDaftarDanUrutBuku(DaftarBuku& buku) {
    if (buku.n == 0) {
        cout << ">> Belum ada data buku.\n";
        return;
    }
    int sub = 0;
    cout << "\n--- Daftar & Pengurutan Buku ---\n"
         << "1. Tampilkan Apa Adanya\n"
         << "2. Urutkan berdasarkan Kode (Naik)\n"
         << "3. Urutkan berdasarkan Judul (Naik)\n"
         << "4. Urutkan berdasarkan Jumlah Dipinjam (Turun)\n"
         << "5. Bandingkan Insertion Sort vs Merge Sort Rekursif\n"
         << "0. Kembali\n";
    if (!bacaInt("Pilih: ", sub, 0, 5) || sub == 0) return;

    if (sub == 1) {
        tampilDaftarBuku(buku);
    } else if (sub >= 2 && sub <= 4) {
        int kriteria = sub - 1;
        long long perb = urutkanMergeSort(buku, kriteria);
        tampilDaftarBuku(buku);
        cout << ">> Diurutkan dengan Merge Sort rekursif (" << perb << " perbandingan).\n";
    } else if (sub == 5) {
        int kriteria = 1;
        if (!bacaInt("Kriteria perbandingan (1=Kode, 2=Judul, 3=Dipinjam): ", kriteria, 1, 3)) return;

        // Salin data ke dua array sementara untuk perbandingan adil
        DaftarBuku salinIns, salinMrg;
        inisialisasi(salinIns, buku.n);
        inisialisasi(salinMrg, buku.n);
        for (int i = 0; i < buku.n; ++i) {
            salinIns.data[salinIns.n++] = buku.data[i];
            salinMrg.data[salinMrg.n++] = buku.data[i];
        }
        long long perbIns = urutkanInsertion(salinIns, kriteria);
        long long perbMrg = urutkanMergeSort(salinMrg, kriteria);

        cout << "\n--- Perbandingan Algoritma Pengurutan (n = " << buku.n << " buku) ---\n"
             << "Insertion Sort (O(n^2))     : " << perbIns << " perbandingan\n"
             << "Merge Sort Rekursif (n lg n): " << perbMrg << " perbandingan\n";

        // Terapkan hasil urut ke daftar utama
        for (int i = 0; i < buku.n; ++i) buku.data[i] = salinMrg.data[i];
        tampilDaftarBuku(buku);

        bebaskan(salinIns);
        bebaskan(salinMrg);
    }
}

// ---------- Submenu 4: Peminjaman Buku (F3) ----------
static void menuPinjamBuku(DaftarTransaksi& transaksi, DaftarBuku& buku, DaftarAnggota& anggota) {
    string idAg, kodeBk;
    Tanggal tgl;
    cout << "\n--- Peminjaman Buku ---\n";
    if (!bacaTeks("ID anggota : ", idAg)) return;
    if (!bacaTeks("Kode buku  : ", kodeBk)) return;
    if (!bacaTanggal("Tanggal    ", tgl)) return;

    Anggota* ag = cariAnggota(anggota, idAg);
    Buku* bk = cariKode(buku, kodeBk);
    if (ag == nullptr) {
        cout << ">> Gagal: ID anggota " << idAg << " tidak ditemukan.\n";
        return;
    }
    if (bk == nullptr) {
        cout << ">> Gagal: Kode buku " << kodeBk << " tidak ditemukan.\n";
        return;
    }
    if (ag->sedangPinjam >= MAKS_PINJAM) {
        cout << ">> Ditolak: Anggota " << idAg << " sudah mencapai batas maksimal "
             << MAKS_PINJAM << " buku.\n";
        return;
    }
    if (bk->stok <= 0) {
        cout << ">> Ditolak: Stok buku " << kodeBk << " sedang kosong (0).\n";
        return;
    }

    if (pinjamBuku(transaksi, buku, anggota, idAg, kodeBk, tgl)) {
        int noTrx = transaksi.data[transaksi.n - 1].nomor;
        Tanggal batas = tambahHari(tgl, LAMA_PINJAM);
        cout << ">> Berhasil. Nomor transaksi: " << noTrx << "\n";
        cout << ">> Batas kembali: " << setfill('0') << setw(2) << batas.hari << "/"
             << setw(2) << batas.bulan << "/" << batas.tahun << setfill(' ')
             << " (" << LAMA_PINJAM << " hari)\n";
    }
}

// ---------- Submenu 5: Pengembalian Buku (F4) ----------
static void menuKembalikanBuku(DaftarTransaksi& transaksi, DaftarBuku& buku, DaftarAnggota& anggota) {
    int nomor = 0;
    Tanggal tgl;
    cout << "\n--- Pengembalian Buku ---\n";
    if (!bacaInt("Nomor transaksi: ", nomor, 1, 1000000)) return;
    if (!bacaTanggal("Tanggal kembali", tgl)) return;

    // Cari transaksi terlebih dahulu untuk pesan kesalahan spesifik
    int idx = -1;
    for (int i = 0; i < transaksi.n; ++i) {
        if (transaksi.data[i].nomor == nomor) { idx = i; break; }
    }
    if (idx == -1) {
        cout << ">> Gagal: Nomor transaksi tidak ditemukan.\n";
        return;
    }
    if (transaksi.data[idx].selesai) {
        cout << ">> Gagal: Transaksi #" << nomor << " sudah pernah dikembalikan.\n";
        return;
    }
    if (selisihHari(transaksi.data[idx].tglPinjam, tgl) < 0) {
        cout << ">> Gagal: Tanggal kembali tidak boleh mendahului tanggal pinjam.\n";
        return;
    }

    int telat = 0, denda = 0;
    hitungDenda(transaksi.data[idx].tglPinjam, tgl, telat, denda);
    if (kembalikanBuku(transaksi, buku, anggota, nomor, tgl)) {
        cout << ">> Pengembalian transaksi #" << nomor << " berhasil.\n";
        if (telat > 0) {
            cout << ">> Terlambat " << telat << " hari. Denda: Rp" << denda << "\n";
        } else {
            cout << ">> Tepat waktu. Denda: Rp0\n";
        }
    }
}

// ---------- Submenu 6: Pencarian Buku (F5) ----------
static void menuCariBuku(DaftarBuku& buku) {
    int sub = 0;
    cout << "\n--- Pencarian Buku ---\n"
         << "1. Cari berdasarkan Kode (Binary Search Rekursif)\n"
         << "2. Cari berdasarkan Potongan Judul (Tidak Peka Kapital)\n"
         << "0. Kembali\n";
    if (!bacaInt("Pilih: ", sub, 0, 2) || sub == 0) return;

    if (sub == 1) {
        string kode;
        if (!bacaTeks("Masukkan kode buku (misal BK-002): ", kode)) return;
        urutkanKode(buku); // Pastikan terurut naik agar syarat Binary Search terpenuhi
        int pos = binarySearchKode(buku.data, 0, buku.n - 1, kode);
        if (pos != -1) {
            const Buku& b = buku.data[pos];
            cout << ">> Ditemukan pada indeks " << pos << ":\n"
                 << "   [" << b.kode << "] " << b.judul << " - " << b.penulis
                 << " (" << NAMA_KATEGORI[b.kategori] << ", " << b.tahun
                 << ", Stok: " << b.stok << ", Dipinjam: " << b.totalDipinjam << "x)\n";
        } else {
            cout << ">> Buku dengan kode " << kode << " tidak ditemukan.\n";
        }
    } else if (sub == 2) {
        string kata;
        if (!bacaTeks("Masukkan potongan judul: ", kata)) return;
        cariJudul(buku, kata);
    }
}

// ---------- Submenu 8: Riwayat & Total Denda Rekursif (F8) ----------
static void menuRiwayatDanDenda(const DaftarTransaksi& transaksi, const DaftarAnggota& anggota) {
    cout << "\n--- Riwayat Transaksi & Total Denda (Rekursif) ---\n";
    int totalDenda = totalDendaRekursif(transaksi.data, transaksi.n);
    cout << ">> Total denda seluruh transaksi (" << transaksi.n << " transaksi): Rp"
         << totalDenda << "\n";

    string idAg;
    if (!bacaTeks("Masukkan ID anggota untuk melihat riwayat (atau '-' untuk batal): ", idAg)) return;
    if (idAg == "-") return;

    const Anggota* ag = cariAnggota(anggota, idAg);
    if (ag == nullptr) {
        cout << ">> Anggota " << idAg << " tidak ditemukan.\n";
        return;
    }
    cout << "Riwayat transaksi " << ag->nama << " (" << ag->id << "):\n";
    int jml = tampilRiwayatRekursif(transaksi.data, 0, transaksi.n, idAg);
    if (jml == 0) {
        cout << ">> Belum memiliki riwayat transaksi.\n";
    } else {
        cout << ">> Total " << jml << " transaksi ditemukan.\n";
    }
}

// ---------- Submenu 9: Simpan / Muat Berkas (<fstream>) ----------
static void menuBerkas(DaftarBuku& buku, DaftarAnggota& anggota, DaftarTransaksi& transaksi) {
    int sub = 0;
    cout << "\n--- Manajemen Berkas (<fstream>) ---\n"
         << "1. Simpan Data ke Berkas (sipus_*.txt)\n"
         << "2. Muat Data dari Berkas (sipus_*.txt)\n"
         << "3. Muat Data Contoh Siap Demo\n"
         << "0. Kembali\n";
    if (!bacaInt("Pilih: ", sub, 0, 3) || sub == 0) return;

    if (sub == 1) {
        if (simpanData(buku, anggota, transaksi, "sipus")) {
            cout << ">> Data berhasil disimpan ke sipus_buku.txt, sipus_anggota.txt, sipus_transaksi.txt.\n";
        } else {
            cout << ">> Gagal menyimpan data ke berkas.\n";
        }
    } else if (sub == 2) {
        if (muatData(buku, anggota, transaksi, "sipus")) {
            cout << ">> Data berhasil dimuat (" << buku.n << " buku, "
                 << anggota.n << " anggota, " << transaksi.n << " transaksi).\n";
        } else {
            cout << ">> Gagal memuat data. Pastikan berkas sipus_*.txt sudah ada.\n";
        }
    } else if (sub == 3) {
        bebaskan(buku);      inisialisasi(buku, KAPASITAS_AWAL);
        bebaskan(anggota);   inisialisasi(anggota, KAPASITAS_AWAL);
        bebaskan(transaksi); inisialisasi(transaksi, KAPASITAS_AWAL);
        muatDataContoh(buku, anggota, transaksi);
        cout << ">> Data contoh berhasil dimuat (" << buku.n << " buku, "
             << anggota.n << " anggota, " << transaksi.n << " transaksi).\n";
    }
}

// ---------- Fungsi Utama ----------
int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;

    // Kapasitas awal 4 agar pembesaran array dinamis teruji saat demonstrasi
    inisialisasi(buku, KAPASITAS_AWAL);
    inisialisasi(anggota, KAPASITAS_AWAL);
    inisialisasi(transaksi, KAPASITAS_AWAL);

    if (muatData(buku, anggota, transaksi, "sipus")) {
        cout << "[Info] Data tersimpan otomatis dimuat dari berkas sipus_*.txt.\n";
    }

    // ============================================================
    //      TAMPILAN AWAL (BANNER KELOMPOK 11)
    // ============================================================
    cout << "==================================================================\n";
    cout << "[                            KELOMPOK 11                         ]\n";
    cout << "[            TUGAS BESAR PEMROGRAMAN DAN STRUKTUR DATA           ]\n";
    cout << "[          SiPus: Sistem Peminjaman Perpustakaan Mini            ]\n";
    cout << "==================================================================\n";
    cout << "[   Putu Surya Giri Natha                         260530911148   ]\n";
    cout << "[   Aura Yoshua Eka Putra Sarwanta                260530911132   ]\n";
    cout << "==================================================================\n";

    int pilihan = -1;
    do {
        cout << "\n===== SiPus: Perpustakaan Mini (Kelompok 11) =====\n"
             << "1. Kelola Buku           5. Kembalikan Buku\n"
             << "2. Kelola Anggota        6. Cari Buku\n"
             << "3. Daftar & Urut Buku    7. Laporan Bulanan (Rekap 2D)\n"
             << "4. Pinjam Buku           8. Riwayat & Total Denda\n"
             << "                         9. Simpan / Muat Berkas\n"
             << "0. Keluar\n";
        if (!bacaInt("Pilihan: ", pilihan, 0, 9)) {
            break; // Keluar aman saat EOF
        }

        switch (pilihan) {
            case 1: menuKelolaBuku(buku, transaksi); break;
            case 2: menuKelolaAnggota(anggota); break;
            case 3: menuDaftarDanUrutBuku(buku); break;
            case 4: menuPinjamBuku(transaksi, buku, anggota); break;
            case 5: menuKembalikanBuku(transaksi, buku, anggota); break;
            case 6: menuCariBuku(buku); break;
            case 7: {
                int rekap[JML_KATEGORI][JML_BULAN];
                isiRekap(transaksi, buku, rekap);
                tampilRekap(rekap, NAMA_KATEGORI);
                break;
            }
            case 8: menuRiwayatDanDenda(transaksi, anggota); break;
            case 9: menuBerkas(buku, anggota, transaksi); break;
            case 0: cout << ">> Terima kasih telah menggunakan SiPus.\n"; break;
        }
    } while (pilihan != 0);

    // Wajib: bebaskan seluruh memori dinamis agar 0 kebocoran
    bebaskan(buku);
    bebaskan(anggota);
    bebaskan(transaksi);
    return 0;
}