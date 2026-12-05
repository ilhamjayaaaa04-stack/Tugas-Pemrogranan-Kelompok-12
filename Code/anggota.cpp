#include "perpustakaan.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <sstream>
using namespace std;
static string teksA(const string&p){cout<<p;string s;getline(cin,s);return s;}
static int angkaA(const string&p){while(true){cout<<p;string s;getline(cin,s);stringstream ss(s);int n;char c;if(ss>>n&&!(ss>>c)&&n>0)return n;cout<<"Masukkan angka yang benar.\n";}}
static int nextIdA(){int m=0;for(auto&a:daftarAnggota)m=max(m,a.id);return m+1;}
static Anggota*cariA(int id){for(auto&a:daftarAnggota)if(a.id==id)return &a;return nullptr;}
void tambahAnggota(){Anggota a;a.id=nextIdA();a.nama=teksA("Nama anggota  : ");a.alamat=teksA("Alamat        : ");a.telepon=teksA("Nomor telepon : ");if(a.nama.empty()){cout<<"Nama tidak boleh kosong.\n";return;}daftarAnggota.push_back(a);simpanData();cout<<"Anggota berhasil ditambahkan. ID: "<<a.id<<'\n';}
void tampilAnggota(){cout<<left<<setw(6)<<"ID"<<setw(25)<<"NAMA"<<setw(35)<<"ALAMAT"<<"TELEPON\n";cout<<string(80,'-')<<'\n';if(daftarAnggota.empty())cout<<"Belum ada anggota.\n";for(auto&a:daftarAnggota)cout<<left<<setw(6)<<a.id<<setw(25)<<a.nama.substr(0,23)<<setw(35)<<a.alamat.substr(0,33)<<a.telepon<<'\n';}
void ubahAnggota(){tampilAnggota();int id=angkaA("ID anggota yang diubah: ");auto*a=cariA(id);if(!a){cout<<"Anggota tidak ditemukan.\n";return;}string s=teksA("Nama baru (Enter tetap): ");if(!s.empty())a->nama=s;s=teksA("Alamat baru (Enter tetap): ");if(!s.empty())a->alamat=s;s=teksA("Telepon baru (Enter tetap): ");if(!s.empty())a->telepon=s;simpanData();cout<<"Data anggota diperbarui.\n";}
void hapusAnggota(){tampilAnggota();int id=angkaA("ID anggota yang dihapus: ");for(auto&p:daftarPinjam)if(p.idAnggota==id&&!p.dikembalikan){cout<<"Anggota masih memiliki pinjaman aktif.\n";return;}auto it=remove_if(daftarAnggota.begin(),daftarAnggota.end(),[&](auto&a){return a.id==id;});if(it==daftarAnggota.end())cout<<"Anggota tidak ditemukan.\n";else{daftarAnggota.erase(it,daftarAnggota.end());simpanData();cout<<"Anggota berhasil dihapus.\n";}}
