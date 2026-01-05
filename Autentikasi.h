#ifndef AUTENTIKASI_H
#define AUTENTIKASI_H

#include <iostream>
#include <string>
#include <algorithm>
#include "CircularLinkedList.h"
#include "PengelolaFile.h"
#include "Pengguna.h"
#include "KTPManager.h"
#include "ktp.h"
using namespace std;

// ============================================================================
// SISTEM AUTENTIKASI - LOGIN & REGISTER
// ============================================================================
// Mengelola: Login, Register, Session management
// ============================================================================

class SistemAutentikasi {
private:
    CircularLinkedList<Pengguna*> daftarPengguna;
    Pengguna* penggunaAktif;
    string namaFilePengguna;
    int counterIdPelanggan;
    int counterIdPegawai;
    
    KTPManager* ktpManager;
    
    // Helper: Cari pengguna by username
    Pengguna* cariPenggunaByUsername(const string& username) {
        Pengguna* hasil = nullptr;
        
        daftarPengguna.iterasi([&](Pengguna* p) {
            if (p->getId() == username || 
                PengelolaFile::toLower(p->getNama()) == PengelolaFile::toLower(username)) {
                hasil = p;
            }
        });
        
        return hasil;
    }
    
    // Helper: Validasi password strength
    bool validasiPasswordStrength(const string& password) {
        if (password.length() < 6) {
            cout << "[ERROR] Password minimal 6 karakter!" << endl;
            return false;
        }
        
        // Password harus ada huruf dan angka
        bool adaHuruf = false;
        bool adaAngka = false;
        
        for (char c : password) {
            if (isalpha(c)) adaHuruf = true;
            if (isdigit(c)) adaAngka = true;
        }
        
        if (!adaHuruf || !adaAngka) {
            cout << "[INFO] Password sebaiknya kombinasi huruf dan angka" << endl;
        }
        
        return true;
    }

public:
    // Get KTPManager untuk menu owner/pegawai
    KTPManager* getKTPManager() {
        return ktpManager;
    }

public:
    SistemAutentikasi(const string& namaFile = "pengguna.txt")
        : penggunaAktif(nullptr), namaFilePengguna(namaFile),
          counterIdPelanggan(1), counterIdPegawai(1) {
        
        PengelolaFile::buatFileJikaBelumAda(namaFilePengguna);
        
        // ? Inisialisasi KTPManager
        ktpManager = new KTPManager("ktp_data.txt");
        ktpManager->muatDataKTP();
    }
    
    // Destructor
    ~SistemAutentikasi() {
	    daftarPengguna.iterasi([](Pengguna* p) { delete p; });
	    
	    // ? Hapus KTPManager
	    delete ktpManager;
	}
    
    // Load data pengguna dari file
    bool muatDataPengguna() {
        string baris[1000];
        int jumlah = PengelolaFile::bacaSemuaBaris(namaFilePengguna, baris, 1000);
        
        if (jumlah == 0) {
            cout << "[INFO] File pengguna kosong. Membuat akun pemilik default..." << endl;
            buatAkunPemilikDefault();
            return true;
        }
        
        int maxIdPelanggan = 0;
        int maxIdPegawai = 0;
        
        for (int i = 0; i < jumlah; i++) {
            string fields[15];
            int fieldCount;
            PengelolaFile::split(baris[i], '|', fields, fieldCount);
            
            if (fieldCount < 7) continue;
            
            string role = fields[0];
            string id = fields[1];
            string nama = fields[2];
            string email = fields[3];
            string telp = fields[4];
            string password = fields[5];
            bool aktif = (fields[6] == "1");
            
            Pengguna* pengguna = nullptr;
            
            if (role == "PELANGGAN" && fieldCount >= 10) {
                string alamat = fields[7];
                int totalTransaksi = (fieldCount > 8) ? stoi(fields[8]) : 0;
                long long totalBelanja = (fieldCount > 9) ? stoll(fields[9]) : 0;
                
                Pelanggan* p = new Pelanggan(id, nama, email, telp, password, alamat);
                p->setAktif(aktif);
                // Set stats (tidak ada setter publik, jadi skip untuk sekarang)
                pengguna = p;
                
                // Track max ID
                if (id[0] == 'P' && id.length() > 1) {
                    int num = stoi(id.substr(1));
                    if (num > maxIdPelanggan) maxIdPelanggan = num;
                }
                
            } else if (role == "PEGAWAI" && fieldCount >= 11) {
                string posisi = fields[7];
                string shift = fields[8];
                long long gaji = (fieldCount > 9) ? stoll(fields[9]) : 5000000;
                
                Pegawai* p = new Pegawai(id, nama, email, telp, password, posisi, shift, gaji);
                p->setAktif(aktif);
                pengguna = p;
                
                // Track max ID
                if (id.substr(0, 2) == "PG" && id.length() > 2) {
                    int num = stoi(id.substr(2));
                    if (num > maxIdPegawai) maxIdPegawai = num;
                }
                
            } else if (role == "PEMILIK") {
                pengguna = new Pemilik(id, nama, email, telp, password);
                pengguna->setAktif(aktif);
            }
            
            if (pengguna != nullptr) {
                daftarPengguna.tambah(pengguna);
            }
        }
        
        // Update counter
        counterIdPelanggan = maxIdPelanggan + 1;
        counterIdPegawai = maxIdPegawai + 1;
        
        cout << "[SUKSES] Berhasil memuat " << daftarPengguna.ukuran() << " pengguna" << endl;
        return true;
    }
    
    // Simpan semua data pengguna ke file
    bool simpanDataPengguna() {
        string baris[1000];
        int jumlah = 0;
        
        daftarPengguna.iterasi([&](Pengguna* p) {
            if (jumlah < 1000) {
                baris[jumlah++] = p->toFileFormat();
            }
        });
        
        return PengelolaFile::tulisSemuaBaris(namaFilePengguna, baris, jumlah);
    }
    
    // Buat akun pemilik default jika belum ada
    void buatAkunPemilikDefault() {
        Pemilik* owner = new Pemilik("OWNER", "Administrator", 
                                     "admin@hotelparadise.com", 
                                     "081234567890", "admin123");
        daftarPengguna.tambah(owner);
        simpanDataPengguna();
        
        cout << "\n+------------------------------------------------------------+" << endl;
        cout << "?          AKUN PEMILIK DEFAULT TELAH DIBUAT                 ?" << endl;
        cout << "?------------------------------------------------------------?" << endl;
        cout << "?  Username : OWNER                                          ?" << endl;
        cout << "?  Password : admin123                                       ?" << endl;
        cout << "?  Role     : Pemilik (Full Access)                          ?" << endl;
        cout << "+------------------------------------------------------------+" << endl;
    }
    
    // Register pelanggan baru dengan KTP lengkap
	bool registerPelanggan(const KTP& dataKtp, const string& email,
	                       const string& telp, const string& password) {
	    
	    // Validasi NIK
	    if (!dataKtp.validasiNIK()) {
	        cout << "[ERROR] NIK tidak valid! Harus 16 digit angka." << endl;
	        return false;
	    }
	    
	    // Validasi email
	    if (!PengelolaFile::validasiEmail(email)) {
	        cout << "[ERROR] Format email tidak valid!" << endl;
	        return false;
	    }
	    
	    // Validasi telepon
	    if (!PengelolaFile::validasiNomorTelepon(telp)) {
	        cout << "[ERROR] Format nomor telepon tidak valid!" << endl;
	        return false;
	    }
	    
	    // Validasi password strength
	    if (!validasiPasswordStrength(password)) {
	        return false;
	    }
	    
	    // ? Cek di KTPManager apakah NIK sudah terdaftar
	    if (ktpManager->cariKTPByNIK(dataKtp.nik) != nullptr) {
	        cout << "[ERROR] NIK " << dataKtp.nik << " sudah terdaftar!" << endl;
	        return false;
	    }
	    
	    // Cek email sudah terdaftar
	    bool emailSudahAda = false;
	    daftarPengguna.iterasi([&](Pengguna* p) {
	        if (p->getEmail() == email) {
	            emailSudahAda = true;
	        }
	    });
	    
	    if (emailSudahAda) {
	        cout << "[ERROR] Email sudah terdaftar!" << endl;
	        return false;
	    }
	    
	    // ? Tambahkan KTP ke KTPManager terlebih dahulu
	    KTP* ktpBaru = new KTP(dataKtp);
	    if (!ktpManager->tambahKTP(ktpBaru)) {
	        return false;
	    }
	    
	    // Buat pelanggan baru (NIK sebagai ID)
	    Pelanggan* pelangganBaru = new Pelanggan(
	        dataKtp.nik,           // Gunakan NIK sebagai ID
	        dataKtp.nama,          // Nama dari KTP
	        email,                 // Email dari parameter
	        telp,                  // Telepon dari parameter
	        password,              // Password dari parameter
	        dataKtp.alamat         // Alamat dari KTP
	    );
	    daftarPengguna.tambah(pelangganBaru);
	    
	    // Simpan ke file
	    simpanDataPengguna();
	    
	    cout << "\n+------------------------------------------------------------+" << endl;
	    cout << "          REGISTRASI BERHASIL!                              " << endl;
	    cout << "------------------------------------------------------------" << endl;
	    cout << "  NIK      : " << dataKtp.nik << endl;
	    cout << "  Nama     : " << dataKtp.nama << endl;
	    cout << "  Email    : " << email << endl;
	    cout << "+------------------------------------------------------------+" << endl;
	    cout << "\n? Data KTP telah tersimpan di sistem!" << endl;
	    cout << "Silakan login dengan NIK dan password Anda!" << endl;
	    
	    return true;
	}
    
    // Login - Support NIK sebagai ID
	bool login(const string& emailOrIdOrNIK, const string& password) {
	    Pengguna* pengguna = nullptr;
	    
	    // ? Prioritaskan pencarian by NIK jika 16 digit
	    if (emailOrIdOrNIK.length() == 16 && 
	        all_of(emailOrIdOrNIK.begin(), emailOrIdOrNIK.end(), ::isdigit)) {
	        
	        // Cek di KTPManager dulu
	        KTP* ktp = ktpManager->cariKTPByNIK(emailOrIdOrNIK);
	        if (ktp == nullptr) {
	            cout << "[ERROR] NIK tidak terdaftar di sistem!" << endl;
	            return false;
	        }
	        
	        // Cari pengguna dengan NIK tersebut
	        daftarPengguna.iterasi([&](Pengguna* p) {
	            if (p->getId() == emailOrIdOrNIK) {
	                pengguna = p;
	            }
	        });
	    } else {
	        // Cari by email atau ID biasa
	        daftarPengguna.iterasi([&](Pengguna* p) {
	            if (p->getEmail() == emailOrIdOrNIK || p->getId() == emailOrIdOrNIK) {
	                pengguna = p;
	            }
	        });
	    }
	    
	    if (pengguna == nullptr) {
	        cout << "[ERROR] Email/ID/NIK tidak ditemukan!" << endl;
	        return false;
	    }
	    
	    // Cek aktif
	    if (!pengguna->isAktif()) {
	        cout << "[ERROR] Akun Anda telah dinonaktifkan!" << endl;
	        return false;
	    }
	    
	    // Verifikasi password
	    if (!pengguna->verifikasiPassword(password)) {
	        cout << "[ERROR] Password salah!" << endl;
	        return false;
	    }
	    
	    // Set sebagai pengguna aktif
	    penggunaAktif = pengguna;
	    
	    cout << "\n+------------------------------------------------------------+" << endl;
	    cout << "          LOGIN BERHASIL!                                   " << endl;
	    cout << "------------------------------------------------------------" << endl;
	    cout << "  Selamat Datang, " << pengguna->getNama() << endl;
	    cout << "  Role: " << pengguna->getRoleString() << endl;
	    cout << "+------------------------------------------------------------+" << endl;
	    
	    return true;
	}
    
    // Logout
    void logout() {
        if (penggunaAktif != nullptr) {
            cout << "\n[INFO] " << penggunaAktif->getNama() << " telah logout." << endl;
            penggunaAktif = nullptr;
        }
    }
    
    // Getter
    Pengguna* getPenggunaAktif() const { return penggunaAktif; }
    
    bool isLogin() const { return penggunaAktif != nullptr; }
    
    RolePengguna getRoleAktif() const {
        if (penggunaAktif != nullptr) {
            return penggunaAktif->getRole();
        }
        return RolePengguna::PELANGGAN; // Default
    }
    
    // Untuk owner: Tambah pegawai
    bool tambahPegawai(const string& nama, const string& email,
                      const string& telp, const string& password,
                      const string& posisi, const string& shift, double gaji) {
        
        // Validasi
        if (!PengelolaFile::validasiEmail(email)) {
            cout << "[ERROR] Format email tidak valid!" << endl;
            return false;
        }
        
        if (!PengelolaFile::validasiNomorTelepon(telp)) {
            cout << "[ERROR] Format nomor telepon tidak valid!" << endl;
            return false;
        }
        
        // Cek email sudah ada
        bool emailAda = false;
        daftarPengguna.iterasi([&](Pengguna* p) {
            if (p->getEmail() == email) emailAda = true;
        });
        
        if (emailAda) {
            cout << "[ERROR] Email sudah terdaftar!" << endl;
            return false;
        }
        
        // Generate ID
        string id = "PG" + PengelolaFile::generateID("", counterIdPegawai++);
        
        Pegawai* pegawaiBaru = new Pegawai(id, nama, email, telp, password,
                                           posisi, shift, gaji);
        daftarPengguna.tambah(pegawaiBaru);
        simpanDataPengguna();
        
        cout << "[SUKSES] Pegawai berhasil ditambahkan dengan ID: " << id << endl;
        return true;
    }
    
    // Lihat semua pengguna (untuk owner)
    void tampilkanSemuaPengguna() {
        if (daftarPengguna.kosong()) {
            cout << "[INFO] Belum ada pengguna terdaftar." << endl;
            return;
        }
        
        cout << "\n+------------------------------------------------------------+" << endl;
        cout << "?          DAFTAR SEMUA PENGGUNA                             ?" << endl;
        cout << "+------------------------------------------------------------+" << endl;
        
        int nomor = 1;
        daftarPengguna.iterasi([&](Pengguna* p) {
            cout << "\n[" << nomor++ << "] " << p->getRoleString() << endl;
            cout << "ID       : " << p->getId() << endl;
            cout << "Nama     : " << p->getNama() << endl;
            cout << "Email    : " << p->getEmail() << endl;
            cout << "Telepon  : " << p->getNomorTelepon() << endl;
            cout << "Status   : " << (p->isAktif() ? "Aktif" : "Non-aktif") << endl;
            cout << "-----------------------------------------------------------" << endl;
        });
    }
    
    // Nonaktifkan pengguna (untuk owner)
    bool nonaktifkanPengguna(const string& id) {
        Pengguna* target = nullptr;
        
        daftarPengguna.iterasi([&](Pengguna* p) {
            if (p->getId() == id) target = p;
        });
        
        if (target == nullptr) {
            cout << "[ERROR] Pengguna dengan ID " << id << " tidak ditemukan!" << endl;
            return false;
        }
        
        target->setAktif(false);
        simpanDataPengguna();
        
        cout << "[SUKSES] Pengguna " << target->getNama() << " telah dinonaktifkan." << endl;
        return true;
    }
    
    // Aktifkan kembali pengguna
    bool aktifkanPengguna(const string& id) {
        Pengguna* target = nullptr;
        
        daftarPengguna.iterasi([&](Pengguna* p) {
            if (p->getId() == id) target = p;
        });
        
        if (target == nullptr) {
            cout << "[ERROR] Pengguna dengan ID " << id << " tidak ditemukan!" << endl;
            return false;
        }
        
        target->setAktif(true);
        simpanDataPengguna();
        
        cout << "[SUKSES] Pengguna " << target->getNama() << " telah diaktifkan kembali." << endl;
        return true;
    }
    
    // Get daftar pengguna (untuk keperluan lain)
    CircularLinkedList<Pengguna*>& getDaftarPengguna() {
        return daftarPengguna;
    }
};

#endif
