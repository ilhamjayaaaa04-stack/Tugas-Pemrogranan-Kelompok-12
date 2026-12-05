#include "perpustakaan.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>
#include <ctime>
#include <iomanip>
#include <limits>
using namespace std;

vector<Buku> daftarBuku;
vector<Anggota> daftarAnggota;
vector<Peminjaman> daftarPinjam;

static bool splitLine(const string& line, vector<string>& out) {
    string item; stringstream ss(line); out.clear();
    while (getline(ss, item, '|')) out.push_back(item);
    return !out.empty();
}
void simpanData() {
    ofstream fb("buku.txt"), fa("anggota.txt"), fp("peminjaman.txt");
    for (const auto& b : daftarBuku) fb << b.id << '|' << b.judul << '|' << b.penulis << '|' << b.kategori << '|' << b.stok << '\n';
    for (const auto& a : daftarAnggota) fa << a.id << '|' << a.nama << '|' << a.alamat << '|' << a.telepon << '\n';
    for (const auto& p : daftarPinjam) fp << p.id << '|' << p.idBuku << '|' << p.idAnggota << '|' << p.tanggalPinjam << '|' << p.tanggalKembali << '|' << p.dikembalikan << '\n';
}
void muatData() {
    string line; vector<string> v;
    ifstream fb("buku.txt");
    while (getline(fb,line)) try { if(splitLine(line,v) && v.size()==5) daftarBuku.push_back({stoi(v[0]),v[1],v[2],v[3],stoi(v[4])}); } catch(...) {}
    ifstream fa("anggota.txt");
    while (getline(fa,line)) try { if(splitLine(line,v) && v.size()==4) daftarAnggota.push_back({stoi(v[0]),v[1],v[2],v[3]}); } catch(...) {}
    ifstream fp("peminjaman.txt");
    while (getline(fp,line)) try { if(splitLine(line,v) && v.size()==6) daftarPinjam.push_back({stoi(v[0]),stoi(v[1]),stoi(v[2]),v[3],v[4],v[5]=="1"}); } catch(...) {}
}
