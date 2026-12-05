#include "perpustakaan.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <sstream>
using namespace std;
static string teks(const string& p){ cout<<p; string s; getline(cin,s); return s; }
static int angka(const string& p,int min=0){ while(true){ cout<<p; string s; getline(cin,s); stringstream ss(s); int n; char c; if(ss>>n && !(ss>>c) && n>=min)return n; cout<<"Input angka tidak valid.\n"; } }
static int nextId(){int m=0;for(auto&b:daftarBuku)m=max(m,b.id);return m+1;}
static Buku* cari(int id){for(auto&b:daftarBuku)if(b.id==id)return &b;return nullptr;}
void tambahBuku(){Buku b; b.id=nextId(); b.judul=teks("Judul buku  : ");b.penulis=teks("Penulis     : ");b.kategori=teks("Kategori    : ");b.stok=angka("Jumlah stok : ");if(b.judul.empty()||b.penulis.empty()||b.kategori.empty()){cout<<"Data tidak boleh kosong.\n";return;}daftarBuku.push_back(b);simpanData();cout<<"Buku berhasil ditambahkan. ID: "<<b.id<<'\n';}
void tampilBuku(){cout<<left<<setw(6)<<"ID"<<setw(30)<<"JUDUL"<<setw(22)<<"PENULIS"<<setw(18)<<"KATEGORI"<<"STOK\n";cout<<string(82,'-')<<'\n';if(daftarBuku.empty())cout<<"Belum ada data buku.\n";for(auto&b:daftarBuku)cout<<left<<setw(6)<<b.id<<setw(30)<<b.judul.substr(0,28)<<setw(22)<<b.penulis.substr(0,20)<<setw(18)<<b.kategori.substr(0,16)<<b.stok<<'\n';}
void ubahBuku(){tampilBuku();int id=angka("ID buku yang diubah: ",1);auto*b=cari(id);if(!b){cout<<"Buku tidak ditemukan.\n";return;}string s=teks("Judul baru (Enter tetap): ");if(!s.empty())b->judul=s;s=teks("Penulis baru (Enter tetap): ");if(!s.empty())b->penulis=s;s=teks("Kategori baru (Enter tetap): ");if(!s.empty())b->kategori=s;s=teks("Stok baru (Enter tetap): ");if(!s.empty()){stringstream ss(s);int n;char c;if(ss>>n&&!(ss>>c)&&n>=0)b->stok=n;else cout<<"Stok tidak valid.\n";}simpanData();cout<<"Data buku diperbarui.\n";}
void hapusBuku(){tampilBuku();int id=angka("ID buku yang dihapus: ",1);for(auto&p:daftarPinjam)if(p.idBuku==id&&!p.dikembalikan){cout<<"Buku sedang dipinjam, tidak dapat dihapus.\n";return;}auto it=remove_if(daftarBuku.begin(),daftarBuku.end(),[&](auto&b){return b.id==id;});if(it==daftarBuku.end())cout<<"Buku tidak ditemukan.\n";else{daftarBuku.erase(it,daftarBuku.end());simpanData();cout<<"Buku berhasil dihapus.\n";}}
void cariBukuJudul(){string key=teks("Kata kunci judul: ");transform(key.begin(),key.end(),key.begin(),[](unsigned char c){return (char)tolower(c);});bool found=false;for(auto b:daftarBuku){string j=b.judul;transform(j.begin(),j.end(),j.begin(),[](unsigned char c){return (char)tolower(c);});if(j.find(key)!=string::npos){cout<<b.id<<" | "<<b.judul<<" | "<<b.penulis<<" | Stok: "<<b.stok<<'\n';found=true;}}if(!found)cout<<"Buku tidak ditemukan.\n";}
void urutkanBuku(){sort(daftarBuku.begin(),daftarBuku.end(),[](auto&a,auto&b){return a.judul<b.judul;});simpanData();cout<<"Buku diurutkan berdasarkan judul.\n";tampilBuku();}
