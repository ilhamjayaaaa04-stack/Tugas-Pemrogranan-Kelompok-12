#ifndef PERPUSTAKAAN_H
#define PERPUSTAKAAN_H
#include <string>
#include <vector>

struct Buku { int id{}; std::string judul, penulis, kategori; int stok{}; };
struct Anggota { int id{}; std::string nama, alamat, telepon; };
struct Peminjaman { int id{}, idBuku{}, idAnggota{}; std::string tanggalPinjam, tanggalKembali; bool dikembalikan{}; };

extern std::vector<Buku> daftarBuku;
extern std::vector<Anggota> daftarAnggota;
extern std::vector<Peminjaman> daftarPinjam;

void muatData();
void simpanData();
void tambahBuku();
void tampilBuku();
void ubahBuku();
void hapusBuku();
void cariBukuJudul();
void urutkanBuku();
void tambahAnggota();
void tampilAnggota();
void ubahAnggota();
void hapusAnggota();
void pinjamBuku();
void kembalikanBuku();
void riwayatPinjam();
void laporan();
#endif