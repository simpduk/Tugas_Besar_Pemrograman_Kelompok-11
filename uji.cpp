// uji.cpp - Pengujian Otomatis Modul SiPus (22 Kasus Uji F1-F8 & Fitur Tambahan)
// Pengujian Silang:
//   - Kasus Uji Modul Buku (F1, F5, F6) disusun oleh Aura Yoshua Eka Putra Sarwanta (Mhs B)
//   - Kasus Uji Modul Anggota, Transaksi, Laporan (F2, F3, F4, F7, F8) disusun oleh Putu Surya Giri Natha (Mhs A)

#include "sipus.h"
#include <iostream>
#include <cstdio>

static int lulus = 0;
static int gagal = 0;

static void cek(bool kondisi, const string& nama) {
    cout << (kondisi ? "[LULUS] " : "[GAGAL] ") << nama << "\n";
    kondisi ? lulus++ : gagal++;
}

int main() {
    cout << "===== PENGUJIAN OTOMATIS SiPus (KELOMPOK 11) =====\n\n";

    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi trx;
    inisialisasi(buku, 2);    // Kapasitas awal kecil (2) agar pembesaran pasti teruji
    inisialisasi(anggota, 2);
    inisialisasi(trx, 2);

    // --- F1: Kelola Buku & Pembesaran Array Dinamis ---
    cek(tambahBuku(buku, {"BK-004", "Matematika Diskrit", "Rosen", 3, 2020, 2, 0}),
        "U01 [F1] Tambah buku pertama valid");
    cek(tambahBuku(buku, {"BK-002", "Struktur Data C++", "Wati", 0, 2024, 1, 0}),
        "U02 [F1] Tambah buku kedua valid");
    tambahBuku(buku, {"BK-001", "Algoritma Pemrograman", "Budi", 0, 2023, 3, 0});
    tambahBuku(buku, {"BK-003", "Sistem Basis Data", "Sari", 1, 2022, 2, 0});
    tambahBuku(buku, {"BK-005", "Jaringan Komputer", "Tanenbaum", 2, 2021, 0, 0});
    cek(buku.n == 5 && buku.kapasitas >= 5,
        "U03 [F1] Array dinamis DaftarBuku membesar otomatis (2 -> 4 -> 8)");

    cek(!tambahBuku(buku, {"BK-001", "Duplikat", "Anonim", 0, 2020, 1, 0}),
        "U04 [F1] Kode buku ganda ditolak");
    cek(!tambahBuku(buku, {"BUKU-1", "Salah Format", "Anonim", 0, 2020, 1, 0}),
        "U05 [F1] Format kode buku tidak valid ditolak");
    cek(ubahBuku(buku, "BK-002", "Struktur Data Lanjut", "Wati Putri", 0, 2025, 1)
        && cariKode(buku, "BK-002")->judul == "Struktur Data Lanjut",
        "U06 [F1] Ubah data buku melalui pointer berhasil");

    // --- F2: Kelola Anggota & Pembesaran Array Dinamis ---
    tambahAnggota(anggota, {"AG-001", "Putu Surya", "Teknologi Informasi", 0});
    tambahAnggota(anggota, {"AG-002", "Aura Yoshua", "Teknologi Informasi", 0});
    tambahAnggota(anggota, {"AG-003", "Ayu Kartika", "Teknik Elektro", 0});
    cek(anggota.n == 3 && anggota.kapasitas >= 3,
        "U07 [F2] Array dinamis DaftarAnggota membesar otomatis (2 -> 4)");
    cek(!tambahAnggota(anggota, {"AG-001", "Ganda", "TI", 0}),
        "U08 [F2] ID anggota ganda ditolak");
    cek(ubahAnggota(anggota, "AG-002", "Aura Yoshua Eka Putra", "TI Unud")
        && cariAnggota(anggota, "AG-002")->prodi == "TI Unud",
        "U09 [F2] Ubah data anggota berhasil");

    // --- F3: Peminjaman Buku & Validasi Aturan Bisnis ---
    cek(!pinjamBuku(trx, buku, anggota, "AG-001", "BK-005", {1, 11, 2026}),
        "U10 [F3] Peminjaman ditolak saat stok buku = 0");
    cek(pinjamBuku(trx, buku, anggota, "AG-001", "BK-001", {1, 11, 2026})
        && pinjamBuku(trx, buku, anggota, "AG-001", "BK-002", {2, 11, 2026})
        && pinjamBuku(trx, buku, anggota, "AG-001", "BK-003", {3, 11, 2026}),
        "U11 [F3] Peminjaman 3 buku berturut-turut berhasil & update stok/sedangPinjam");
    cek(!pinjamBuku(trx, buku, anggota, "AG-001", "BK-004", {4, 11, 2026}),
        "U12 [F3] Peminjaman buku ke-4 oleh anggota yang sama ditolak (batas 3 buku)");
    cek(!hapusBukuAman(buku, trx, "BK-001"),
        "U13 [F1/F3] Hapus buku yang masih dipinjam ditolak");

    // --- F4: Pengembalian Buku & Perhitungan Denda ---
    // Transaksi #1: pinjam 1/11/2026, kembali 8/11/2026 (7 hari -> tepat waktu, denda Rp0)
    cek(kembalikanBuku(trx, buku, anggota, 1, {8, 11, 2026})
        && trx.data[0].denda == 0 && trx.data[0].selesai,
        "U14 [F4] Pengembalian tepat waktu (7 hari) menghasilkan denda Rp0");
    // Transaksi #2: pinjam 2/11/2026, kembali 14/11/2026 (12 hari -> terlambat 5 hari -> Rp5.000)
    cek(kembalikanBuku(trx, buku, anggota, 2, {14, 11, 2026})
        && trx.data[1].denda == 5000,
        "U15 [F4] Pengembalian terlambat 5 hari menghasilkan denda Rp5.000");
    cek(!kembalikanBuku(trx, buku, anggota, 2, {15, 11, 2026}),
        "U16 [F4] Pengembalian ulang transaksi yang sudah selesai ditolak");

    // Tambah transaksi pada bulan Januari untuk menguji matriks 2D
    pinjamBuku(trx, buku, anggota, "AG-002", "BK-001", {10, 1, 2026});
    kembalikanBuku(trx, buku, anggota, 4, {20, 1, 2026}); // 10 hari -> telat 3 hari -> Rp3.000

    // --- F5 & F6: Pengurutan Manual, Merge Sort Rekursif, Binary Search & Cari Judul ---
    DaftarBuku salin;
    inisialisasi(salin, buku.n);
    for (int i = 0; i < buku.n; ++i) salin.data[salin.n++] = buku.data[i];

    long long perbIns = urutkanInsertion(salin, 1);
    long long perbMrg = urutkanMergeSort(buku, 1);
    bool urutanIdentik = (salin.n == buku.n);
    for (int i = 0; i < buku.n && urutanIdentik; ++i) {
        if (salin.data[i].kode != buku.data[i].kode) urutanIdentik = false;
    }
    cek(urutanIdentik && buku.data[0].kode == "BK-001" && buku.data[4].kode == "BK-005"
        && perbIns > 0 && perbMrg > 0,
        "U17 [F6/Bonus] Pengurutan Insertion Sort & Merge Sort rekursif konsisten");
    bebaskan(salin);

    int posAda = binarySearchKode(buku.data, 0, buku.n - 1, "BK-004");
    int posTdk = binarySearchKode(buku.data, 0, buku.n - 1, "BK-999");
    cek(posAda == 3 && posTdk == -1,
        "U18 [F5] Binary search rekursif (kode ditemukan = indeks 3, tidak ada = -1)");

    cek(hitungCariJudul(buku, "struktur") == 1 && hitungCariJudul(buku, "SISTEM") == 1
        && hitungCariJudul(buku, "tidakada") == 0,
        "U19 [F5] Pencarian potongan judul tidak peka huruf besar/kecil");

    // --- F7 & F8: Rekap 2D & Fungsi Rekursif ---
    int rekap[JML_KATEGORI][JML_BULAN];
    isiRekap(trx, buku, rekap);
    // Kategori 0 (Pemrograman): Jan=1 (BK-001), Nov=2 (BK-001, BK-002)
    // Kategori 1 (Basis Data): Nov=1 (BK-003)
    cek(rekap[0][0] == 1 && rekap[0][10] == 2 && rekap[1][10] == 1,
        "U20 [F7] Rekap array 2D kategori x bulan terisi akurat");

    // Total denda: Rp0 + Rp5.000 + Rp0 + Rp3.000 = Rp8.000
    int totDenda = totalDendaRekursif(trx.data, trx.n);
    cek(totDenda == 8000,
        "U21 [F8] Total denda rekursif akurat (Rp8.000)");

    // --- Fitur Tambahan (a): Simpan & Muat Berkas (<fstream>) + Bebaskan Memori ---
    bool okSimpan = simpanData(buku, anggota, trx, "/tmp/uji_sipus");
    DaftarBuku bMuat; DaftarAnggota aMuat; DaftarTransaksi tMuat;
    inisialisasi(bMuat, 2); inisialisasi(aMuat, 2); inisialisasi(tMuat, 2);
    bool okMuat = muatData(bMuat, aMuat, tMuat, "/tmp/uji_sipus");
    cek(okSimpan && okMuat && bMuat.n == buku.n && aMuat.n == anggota.n && tMuat.n == trx.n,
        "U22 [Bonus] Simpan & muat berkas <fstream> mempertahankan seluruh data");

    // Bersihkan file uji sementara
    remove("/tmp/uji_sipus_buku.txt");
    remove("/tmp/uji_sipus_anggota.txt");
    remove("/tmp/uji_sipus_transaksi.txt");

    // Bebaskan seluruh memori dinamis
    bebaskan(bMuat); bebaskan(aMuat); bebaskan(tMuat);
    bebaskan(buku);  bebaskan(anggota); bebaskan(trx);
    cek(buku.data == nullptr && anggota.data == nullptr && trx.data == nullptr,
        "U23 [Memori] Seluruh pointer array dinamis dibebaskan (nullptr)");

    cout << "\nRingkasan: " << lulus << " LULUS, " << gagal << " GAGAL\n";
    return (gagal == 0) ? 0 : 1;
}
