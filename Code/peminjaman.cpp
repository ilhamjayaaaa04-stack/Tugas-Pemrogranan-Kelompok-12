#include "perpustakaan.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <sstream>
#include <ctime>
using namespace std;
static string teksP(const string&p){cout<<p;string s;getline(cin,s);return s;}
static int angkaP(const string&p){while(true){cout<<p;string s;getline(cin,s);stringstream ss(s);int n;char c;if(ss>>n&&!(ss>>c)&&n>0)return n;cout<<"Masukkan angka yang benar.\n";}}
static Buku* buku(int id){for(auto&b:daftarBuku)if(b.id==id)return &b;return nullptr;}
static Anggota* anggota(int id){for(auto&a:daftarAnggota)if(a.id==id)return &a;return nullptr;}
static string hariIni(){time_t now=time(nullptr);tm*t=localtime(&now);ostringstream o;o<<setfill('0')<<setw(2)<<t->tm_mday<<'-'<<setw(2)<<t->tm_mon+1<<'-'<<t->tm_year+1900;return o.str();}
static int nextPinjam(){int m=0;for(auto&p:daftarPinjam)m=max(m,p.id);return m+1;}
static int aktif(int id){int n=0;for(auto&p:daftarPinjam)if(p.idAnggota==id&&!p.dikembalikan)++n;return n;}
static bool parseTanggal(const string&s,tm&out){int d,m,y;char a,b;stringstream ss(s);if(!(ss>>d>>a>>m>>b>>y)||a!='-'||b!='-'||d<1||d>31||m<1||m>12||y<1900)return false;out={};out.tm_mday=d;out.tm_mon=m-1;out.tm_year=y-1900;out.tm_hour=12;out.tm_isdst=-1;time_t t=mktime(&out);if(t==(time_t)-1)return false;tm*c=localtime(&t);return c&&c->tm_mday==d&&c->tm_mon==m-1&&c->tm_year==y-1900;}
static long long selisih(const string&a,const string&b){tm x{},y{};if(!parseTanggal(a,x)||!parseTanggal(b,y))return -1;return (long long)(difftime(mktime(&y),mktime(&x))/86400.0);}
void pinjamBuku(){tampilBuku();int idb=angkaP("ID buku: ");Buku*b=buku(idb);if(!b){cout<<"Buku tidak ditemukan.\n";return;}if(b->stok<=0){cout<<"Stok buku habis.\n";return;}tampilAnggota();int ida=angkaP("ID anggota: ");if(!anggota(ida)){cout<<"Anggota tidak ditemukan.\n";return;}if(aktif(ida)>=3){cout<<"Maksimal 3 buku untuk setiap anggota.\n";return;}Peminjaman p;p.id=nextPinjam();p.idBuku=idb;p.idAnggota=ida;p.tanggalPinjam=hariIni();p.tanggalKembali="-";daftarPinjam.push_back(p);--b->stok;simpanData();cout<<"Peminjaman berhasil pada "<<p.tanggalPinjam<<". Lama pinjam 7 hari.\n";}
void kembalikanBuku(){bool ada=false;cout<<"PINJAMAN AKTIF\n";for(auto&p:daftarPinjam)if(!p.dikembalikan){auto*b=buku(p.idBuku);auto*a=anggota(p.idAnggota);cout<<"ID "<<p.id<<" | "<<(b?b->judul:"-")<<" | "<<(a?a->nama:"-")<<" | "<<p.tanggalPinjam<<'\n';ada=true;}if(!ada){cout<<"Tidak ada pinjaman aktif.\n";return;}int id=angkaP("ID peminjaman: ");Peminjaman*p=nullptr;for(auto&x:daftarPinjam)if(x.id==id&&!x.dikembalikan){p=&x;break;}if(!p){cout<<"Peminjaman tidak ditemukan.\n";return;}string t=teksP("Tanggal kembali DD-MM-YYYY (Enter untuk hari ini): ");if(t.empty())t=hariIni();long long hari=selisih(p->tanggalPinjam,t);if(hari<0){cout<<"Tanggal tidak valid atau lebih awal dari tanggal pinjam.\n";return;}long long telat=max(0LL,hari-7);p->dikembalikan=true;p->tanggalKembali=t;if(auto*b=buku(p->idBuku))++b->stok;simpanData();cout<<"Buku berhasil dikembalikan. Terlambat: "<<telat<<" hari. Denda: Rp"<<telat*1000<<'\n';}
void riwayatPinjam(){if(daftarPinjam.empty()){cout<<"Belum ada riwayat peminjaman.\n";return;}for(auto&p:daftarPinjam){auto*b=buku(p.idBuku);auto*a=anggota(p.idAnggota);cout<<"ID "<<p.id<<" | Buku: "<<(b?b->judul:"-")<<" | Anggota: "<<(a?a->nama:"-")<<" | Pinjam: "<<p.tanggalPinjam<<" | Kembali: "<<(p.dikembalikan?p.tanggalKembali:"Belum kembali")<<'\n';}}
