#include "perpustakaan.h"
#include <iostream>
using namespace std;
void laporan(){int stok=0,aktif=0,selesai=0;for(auto&b:daftarBuku)stok+=b.stok;for(auto&p:daftarPinjam)(p.dikembalikan?selesai:aktif)++;cout<<"\n========== LAPORAN PERPUSTAKAAN ==========\n";cout<<"Jumlah judul buku       : "<<daftarBuku.size()<<'\n';cout<<"Total stok tersedia     : "<<stok<<'\n';cout<<"Jumlah anggota          : "<<daftarAnggota.size()<<'\n';cout<<"Peminjaman masih aktif  : "<<aktif<<'\n';cout<<"Peminjaman selesai      : "<<selesai<<'\n';cout<<"==========================================\n";}
