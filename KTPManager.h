// KTPManager.h - NEW FILE
#ifndef KTP_MANAGER_H
#define KTP_MANAGER_H

#include "KTP.h"
#include "CircularLinkedList.h"
#include "Stack.h"
#include "Queue.h"
#include "BinarySearchTree.h"
#include "PengelolaFile.h"
#include <iostream>
using namespace std;

// ============================================================================
// KTP MANAGER - Kelola semua data KTP dengan struktur data lengkap
// ============================================================================
// - CircularLinkedList: Daftar semua KTP yang terdaftar
// - BST: Index untuk pencarian cepat berdasarkan NIK
// - Queue: Antrian verifikasi KTP baru
// - Stack: History perubahan data KTP (audit trail)
// ============================================================================

class KTPManager {
private:
    CircularLinkedList<KTP*> daftarKTP;           // Semua KTP terdaftar
    BinarySearchTree<KTP*, string> indexNIK;      // Index by NIK untuk O(log n) search
    Queue<KTP*> antrianVerifikasi;                // KTP yang menunggu verifikasi
    Stack<string> historyPerubahan;               // Audit trail perubahan
    string namaFileKTP;
    
    // Helper: Rebuild BST index
    void rebuildIndex() {
        indexNIK.clear();
        daftarKTP.iterasi([&](KTP* ktp) {
            indexNIK.insert(ktp, ktp->nik);
        });
    }
    
    // Helper: Log perubahan ke stack
    void logPerubahan(const string& aksi, const string& nik) {
        string log = "[" + aksi + "] NIK: " + nik;
        historyPerubahan.push(log);
    }

public:
    // Constructor
    KTPManager(const string& namaFile = "ktp_data.txt") 
        : namaFileKTP(namaFile) {
        PengelolaFile::buatFileJikaBelumAda(namaFileKTP);
    }
    
    // Destructor
    ~KTPManager() {
        daftarKTP.iterasi([](KTP* ktp) {
            delete ktp;
        });
    }
    
    // Load data KTP dari file
    bool muatDataKTP() {
        string baris[1000];
        int jumlah = PengelolaFile::bacaSemuaBaris(namaFileKTP, baris, 1000);
        
        for (int i = 0; i < jumlah; i++) {
            KTP* ktp = new KTP(KTP::fromFileFormat(baris[i]));
            daftarKTP.tambah(ktp);
        }
        
        rebuildIndex();
        return true;
    }
    
    // Simpan semua KTP ke file
    bool simpanDataKTP() {
        string baris[1000];
        int jumlah = 0;
        
        daftarKTP.iterasi([&](KTP* ktp) {
            if (jumlah < 1000) {
                baris[jumlah++] = ktp->toFileFormat();
            }
        });
        
        return PengelolaFile::tulisSemuaBaris(namaFileKTP, baris, jumlah);
    }
    
    // Tambah KTP baru (langsung verified)
    bool tambahKTP(KTP* ktp) {
        if (!ktp->validasiNIK()) {
            cout << "[ERROR] NIK tidak valid! Harus 16 digit angka." << endl;
            delete ktp;
            return false;
        }
        
        // Cek duplikasi
        if (cariKTPByNIK(ktp->nik) != nullptr) {
            cout << "[ERROR] NIK " << ktp->nik << " sudah terdaftar!" << endl;
            delete ktp;
            return false;
        }
        
        daftarKTP.tambah(ktp);
        indexNIK.insert(ktp, ktp->nik);
        simpanDataKTP();
        
        logPerubahan("TAMBAH", ktp->nik);
        
        cout << "[SUKSES] KTP " << ktp->nama << " berhasil ditambahkan!" << endl;
        return true;
    }
    
    // Tambah ke antrian verifikasi (untuk registrasi online)
    bool tambahKeAntrianVerifikasi(KTP* ktp) {
        if (!ktp->validasiNIK()) {
            cout << "[ERROR] NIK tidak valid!" << endl;
            delete ktp;
            return false;
        }
        
        antrianVerifikasi.enqueue(ktp);
        cout << "[INFO] KTP " << ktp->nama << " masuk antrian verifikasi." << endl;
        cout << "Posisi antrian: " << antrianVerifikasi.ukuran() << endl;
        return true;
    }
    
    // Proses verifikasi dari antrian
    bool prosesVerifikasi() {
        KTP* ktp;
        if (!antrianVerifikasi.dequeue(ktp)) {
            cout << "[INFO] Antrian verifikasi kosong." << endl;
            return false;
        }
        
        cout << "\n=== VERIFIKASI KTP ===" << endl;
        ktp->tampil();
        cout << "\nVerifikasi KTP ini? (y/n): ";
        string jawab;
        getline(cin, jawab);
        
        if (jawab == "y" || jawab == "Y") {
            return tambahKTP(ktp);
        } else {
            cout << "[INFO] Verifikasi ditolak." << endl;
            delete ktp;
            return false;
        }
    }
    
    // Cari KTP by NIK (menggunakan BST - O(log n))
    KTP* cariKTPByNIK(const string& nik) {
        KTP** found = indexNIK.search(nik);
        return (found != nullptr) ? *found : nullptr;
    }
    
    // Update data KTP
    bool updateKTP(const string& nik, const KTP& ktpBaru) {
        KTP* ktp = cariKTPByNIK(nik);
        if (ktp == nullptr) {
            cout << "[ERROR] KTP dengan NIK " << nik << " tidak ditemukan!" << endl;
            return false;
        }
        
        // Backup untuk history
        string backup = ktp->toFileFormat();
        
        // Update data (kecuali NIK)
        ktp->nama = ktpBaru.nama;
        ktp->alamat = ktpBaru.alamat;
        ktp->tempatLahir = ktpBaru.tempatLahir;
        ktp->tanggalLahir = ktpBaru.tanggalLahir;
        ktp->jenisKelamin = ktpBaru.jenisKelamin;
        ktp->golDarah = ktpBaru.golDarah;
        ktp->rt = ktpBaru.rt;
        ktp->rw = ktpBaru.rw;
        ktp->kelurahan = ktpBaru.kelurahan;
        ktp->kecamatan = ktpBaru.kecamatan;
        
        simpanDataKTP();
        logPerubahan("UPDATE", nik);
        
        cout << "[SUKSES] Data KTP berhasil diupdate!" << endl;
        return true;
    }
    
    // Hapus KTP
    bool hapusKTP(const string& nik) {
        KTP* ktp = cariKTPByNIK(nik);
        if (ktp == nullptr) {
            cout << "[ERROR] KTP dengan NIK " << nik << " tidak ditemukan!" << endl;
            return false;
        }
        
        bool berhasil = daftarKTP.hapus([&](KTP* k) {
            return k->nik == nik;
        });
        
        if (berhasil) {
            indexNIK.hapus(nik);
            simpanDataKTP();
            logPerubahan("HAPUS", nik);
            
            delete ktp;
            cout << "[SUKSES] KTP berhasil dihapus!" << endl;
            return true;
        }
        
        return false;
    }
    
    // Tampilkan semua KTP
    void tampilkanSemuaKTP() const {
        if (daftarKTP.kosong()) {
            cout << "[INFO] Belum ada KTP terdaftar." << endl;
            return;
        }
        
        cout << "\n+------------------------------------------------------------+" << endl;
        cout << "¦          DAFTAR SEMUA KTP TERDAFTAR                        ¦" << endl;
        cout << "+------------------------------------------------------------+" << endl;
        
        int nomor = 1;
        daftarKTP.iterasi([&](KTP* ktp) {
            cout << "\n[" << nomor++ << "] NIK: " << ktp->nik << endl;
            cout << "Nama    : " << ktp->nama << endl;
            cout << "TTL     : " << ktp->tempatLahir << ", " << ktp->tanggalLahir.toString() << endl;
            cout << "Alamat  : " << ktp->alamat << ", RT/RW " << ktp->rt << "/" << ktp->rw << endl;
            cout << "        : " << ktp->kelurahan << ", " << ktp->kecamatan << endl;
            cout << "-----------------------------------------------------------" << endl;
        });
    }
    
    // Tampilkan antrian verifikasi
    void tampilkanAntrianVerifikasi() const {
        if (antrianVerifikasi.kosong()) {
            cout << "[INFO] Tidak ada KTP dalam antrian verifikasi." << endl;
            return;
        }
        
        cout << "\n+------------------------------------------------------------+" << endl;
        cout << "¦          ANTRIAN VERIFIKASI KTP                            ¦" << endl;
        cout << "+------------------------------------------------------------+" << endl;
        cout << "Jumlah antrian: " << antrianVerifikasi.ukuran() << endl;
        
        antrianVerifikasi.iterasi([](KTP* ktp) {
            cout << "\n- NIK: " << ktp->nik << " | Nama: " << ktp->nama << endl;
        });
    }
    
    // Tampilkan history perubahan (Stack)
    void tampilkanHistory() const {
        if (historyPerubahan.kosong()) {
            cout << "[INFO] Belum ada history perubahan." << endl;
            return;
        }
        
        cout << "\n+------------------------------------------------------------+" << endl;
        cout << "¦          HISTORY PERUBAHAN DATA KTP                        ¦" << endl;
        cout << "+------------------------------------------------------------+" << endl;
        
        historyPerubahan.tampilkan();
    }
    
    // Get daftar KTP (untuk integrasi dengan sistem lain)
    CircularLinkedList<KTP*>& getDaftarKTP() {
        return daftarKTP;
    }
    
    // Get jumlah KTP terdaftar
    int getJumlahKTP() const {
        return daftarKTP.ukuran();
    }
};

#endif
