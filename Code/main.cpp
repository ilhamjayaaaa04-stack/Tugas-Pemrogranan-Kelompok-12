#include "perpustakaan.h"
#include <iostream>
#include <limits>
#include <cstdlib>
using namespace std;
static void bersihkanLayar(){
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
static void menu(){
    cout << "\033[1;36m";
    cout << "====================================================\n";
    cout << "              SISTEM INFORMASI PERPUSTAKAAN         \n";
    cout << "                         SiPus                      \n";
    cout << "====================================================\n";
    cout << "\033[0m";
    cout << "                    MENU UTAMA                      \n";
    cout << "----------------------------------------------------\n";
    cout << "  [01] Tambah Buku              [07] Tambah Anggota\n";
    cout << "  [02] Tampilkan Semua Buku     [08] Tampilkan Anggota\n";
    cout << "  [03] Ubah Data Buku           [09] Ubah Data Anggota\n";
    cout << "  [04] Hapus Buku               [10] Hapus Anggota\n";
    cout << "  [05] Cari Buku                [11] Peminjaman Buku\n";
    cout << "  [06] Urutkan Buku             [12] Pengembalian Buku\n";
    cout << "                               [13] Riwayat Peminjaman\n";
    cout << "                               [14] Laporan Perpustakaan\n";
    cout << "----------------------------------------------------\n";
    cout << "  [00] Keluar\n";
    cout << "====================================================\n";
    cout << "Pilih menu: ";
}
int main(){
    muatData();
    int pilihan=-1;
    do{
        bersihkanLayar();
        menu();
        if(!(cin>>pilihan)){
            cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n');
            cout<<"Input harus berupa angka.\nTekan Enter untuk lanjut.";cin.get();continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        bersihkanLayar();
        switch(pilihan){
            case 1: tambahBuku(); break;
            case 2: tampilBuku(); break;
            case 3: ubahBuku(); break;
            case 4: hapusBuku(); break;
            case 5: cariBukuJudul(); break;
            case 6: urutkanBuku(); break;
            case 7: tambahAnggota(); break;
            case 8: tampilAnggota(); break;
            case 9: ubahAnggota(); break;
            case 10: hapusAnggota(); break;
            case 11: pinjamBuku(); break;
            case 12: kembalikanBuku(); break;
            case 13: riwayatPinjam(); break;
            case 14: laporan(); break;
            case 0: simpanData(); cout<<"Terima kasih telah menggunakan SiPus.\n"; break;
            default: cout<<"Pilihan menu tidak tersedia.\n";
        }
        if(pilihan!=0){cout<<"\nTekan Enter untuk kembali ke menu...";cin.get();}
    }while(pilihan!=0);
    return 0;
}
