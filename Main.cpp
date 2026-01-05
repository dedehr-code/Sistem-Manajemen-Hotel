#include <iostream>
#include <string>
using namespace std;

// Fase 1 - Struktur Data & Entitas
#include "CircularLinkedList.h"
#include "Stack.h"
#include "Queue.h"
#include "BinarySearchTree.h"
#include "ktp.h"
#include "PengelolaFile.h"
#include "Pengguna.h"
#include "Kamar.h"
#include "Layanan.h"
#include "Transaksi.h"

// Fase 2 - Core Systems
#include "Autentikasi.h"
#include "KeranjangBelanja.h"
#include "ManajemenKamar.h"
#include "ManajemenLayanan.h"
#include "SistemPembayaran.h"
#include "DataManager.h"

// Fase 3 - Advanced Features
#include "LaporanKeuangan.h"
#include "EditProfil.h"

// Fase 2-3 - UI Menus
#include "MenuPelanggan.h"
#include "MenuPegawai.h"
#include "MenuPemilik.h"

void tampilkanHeaderUtama() {
    cout << "\n";
    cout << "============================================================\n";
    cout << "|                                                            |\n";
    cout << "|            SISTEM MANAJEMEN HOTEL PARADISE                 |\n";
    cout << "|                    Hotel Bintang 5                         |\n";
    cout << "|                                                            |\n";
    cout << "============================================================\n";
}

int main() {
    SistemAutentikasi autentikasi;
    ManajemenKamar manajemenKamar;
    ManajemenLayanan manajemenLayanan;
    SistemPembayaran sistemPembayaran;
    DataManager dataManager(&autentikasi, &manajemenKamar, &manajemenLayanan, &sistemPembayaran);

    tampilkanHeaderUtama();
    dataManager.muatSemuaData();

    int pilihanUtama;

    do {
        cout << "\n+------------------------------------------------------------+\n";
        cout << "|                         MENU UTAMA                         |\n";
        cout << "|------------------------------------------------------------|\n";
        cout << "|  1. Login                                                  |\n";
        cout << "|  2. Registrasi (Customer)                                  |\n";
        cout << "|  3. Info Hotel                                             |\n";
        cout << "|  0. Keluar                                                 |\n";
        cout << "+------------------------------------------------------------+\n";
        cout << "Pilihan: "; cin >> pilihanUtama; cin.ignore();

        if (pilihanUtama == 1) {
            cout << "\n+------------------------------------------------------------+\n";
            cout << "|          LOGIN                                             |\n";
            cout << "+------------------------------------------------------------+\n";
            cout << "Email/ID/NIK (16 digit untuk Customer): "; 
            string email; getline(cin, email);
            cout << "Password: "; string pass; getline(cin, pass);

            if (autentikasi.login(email, pass)) {
                Pengguna* user = autentikasi.getPenggunaAktif();
                RolePengguna role = user->getRole();

                if (role == RolePengguna::PELANGGAN) {
                    Pelanggan* pelanggan = dynamic_cast<Pelanggan*>(user);
                    MenuPelanggan menu(pelanggan, &manajemenKamar, &manajemenLayanan, &sistemPembayaran, &autentikasi);
                    menu.tampilkanMenu();
                } else if (role == RolePengguna::PEGAWAI) {
                    Pegawai* pegawai = dynamic_cast<Pegawai*>(user);
                    MenuPegawai menu(pegawai, &manajemenKamar, &sistemPembayaran, &autentikasi);
                    menu.tampilkanMenu();
                } else if (role == RolePengguna::PEMILIK) {
                    Pemilik* pemilik = dynamic_cast<Pemilik*>(user);
                    MenuPemilik menu(pemilik, &autentikasi, &manajemenKamar, &manajemenLayanan, &sistemPembayaran, &dataManager);
                    menu.tampilkanMenu();
                }
                autentikasi.logout();
            }
        } else if (pilihanUtama == 2) {
            cout << "\n+============================================================+\n";
            cout << "|          REGISTRASI CUSTOMER BARU - DATA KTP               |\n";
            cout << "+============================================================+\n";
            cout << "|  Silakan isi data KTP Anda dengan lengkap dan benar       |\n";
            cout << "+------------------------------------------------------------+\n";

            KTP dataKtp;
            string email, telp, pass;
            int inputInt;
            char inputChar;

            cout << "NIK (16 digit angka): "; 
            getline(cin, dataKtp.nik);

            cout << "Nama Lengkap (sesuai KTP): "; 
            getline(cin, dataKtp.nama);

            cout << "Tempat Lahir: "; 
            getline(cin, dataKtp.tempatLahir);

            cout << "Tanggal Lahir\n";
            cout << "    Hari: "; cin >> dataKtp.tanggalLahir.hari;
            cout << "    Bulan: "; cin >> dataKtp.tanggalLahir.bulan;
            cout << "    Tahun: "; cin >> dataKtp.tanggalLahir.tahun;
            cin.ignore();

            cout << "Jenis Kelamin\n	1 = Laki-laki\n    0 = Perempuan\n    Pilihan: "; 
            cin >> inputInt;
            dataKtp.jenisKelamin = (inputInt == 1);
            cin.ignore();

            cout << "Alamat Lengkap: "; 
            getline(cin, dataKtp.alamat);

            cout << "RT: "; 
            getline(cin, dataKtp.rt);

            cout << "RW: "; 
            getline(cin, dataKtp.rw);

            cout << "Kelurahan: "; 
            getline(cin, dataKtp.kelurahan);

            cout << "Kecamatan: "; 
            getline(cin, dataKtp.kecamatan);

            cout << "Golongan Darah (A, B, AB, O): "; 
            cin >> inputChar;
            dataKtp.golDarah = toupper(inputChar);
            cin.ignore();

            cout << "Agama:\n     1 = Islam\n     2 = Kristen\n     3 = Katolik\n     4 = Hindu\n     5 = Buddha\n     6 = Konghucu\n     Pilihan: "; 
            cin >> dataKtp.agama;
            cin.ignore();

            cout << "Status Perkawinan\n     1 = Menikah\n     0 = Belum Menikah\n     Pilihan: "; 
            cin >> inputInt;
            dataKtp.statusPerkawinan = (inputInt == 1);
            cin.ignore();

            dataKtp.kewarganegaraan = true;
            dataKtp.berlakuHingga = Date(1, 1, 2099);

            cout << "\n+------------------------------------------------------------+\n";
            cout << "|          DATA AKUN LOGIN                                   |\n";
            cout << "+------------------------------------------------------------+\n";

            cout << "Email (untuk login dan notifikasi): "; 
            getline(cin, email);

            cout << "Nomor Telepon: "; 
            getline(cin, telp);

            cout << "Password (minimal 6 karakter): "; 
            getline(cin, pass);

            cout << "\n+------------------------------------------------------------+\n";
            cout << "|          KONFIRMASI DATA REGISTRASI                        |\n";
            cout << "+------------------------------------------------------------+\n";
            cout << "NIK            : " << dataKtp.nik << endl;
            cout << "Nama           : " << dataKtp.nama << endl;
            cout << "Tempat Lahir   : " << dataKtp.tempatLahir << endl;
            cout << "Tanggal Lahir  : " << dataKtp.tanggalLahir.toString() << endl;
            cout << "Jenis Kelamin  : " << (dataKtp.jenisKelamin ? "Laki-laki" : "Perempuan") << endl;
            cout << "Alamat         : " << dataKtp.alamat << endl;
            cout << "RT/RW          : " << dataKtp.rt << "/" << dataKtp.rw << endl;
            cout << "Kel/Kec        : " << dataKtp.kelurahan << "/" << dataKtp.kecamatan << endl;
            cout << "Golongan Darah : " << dataKtp.golDarah << endl;
            cout << "Email          : " << email << endl;
            cout << "Telepon        : " << telp << endl;
            cout << "+------------------------------------------------------------+\n";

            cout << "\nApakah data sudah benar? (y/n): ";
            char konfirmasi;
            cin >> konfirmasi;
            cin.ignore();

            if (konfirmasi == 'y' || konfirmasi == 'Y') {
                autentikasi.registerPelanggan(dataKtp, email, telp, pass);
            } else {
                cout << "\n[INFO] Registrasi dibatalkan.\n";
            }
        } else if (pilihanUtama == 3) {
            cout << "\n+------------------------------------------------------------+\n";
            cout << "|          HOTEL PARADISE - Info                             |\n";
            cout << "|------------------------------------------------------------|\n";
            cout << "|  Hotel Bintang 5 dengan fasilitas lengkap                 |\n";
            cout << "|                                                            |\n";
            dataManager.tampilkanSummaryData();
            cout << "\n|  Alamat: Jl. Paradise No. 1, Jakarta                      |\n";
            cout << "|  Telepon: +62 21 1234 5678                                 |\n";
            cout << "|  Email: info@hotelparadise.com                             |\n";
            cout << "+------------------------------------------------------------+\n";
        } else if (pilihanUtama == 0) {
            cout << "\n[SISTEM] Menyimpan data...\n";
            dataManager.simpanSemuaData();
            cout << "\n+------------------------------------------------------------+\n";
            cout << "|          Terima kasih telah menggunakan sistem kami!      |\n";
            cout << "|          Hotel Paradise - RDF Development | @2026      |\n";
            cout << "+------------------------------------------------------------+\n";
        } else {
            cout << "[ERROR] Pilihan tidak valid!\n";
        }
    } while (pilihanUtama != 0);

    return 0;
}
