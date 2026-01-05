#ifndef KTP_H
#define KTP_H

#include <iostream>
#include <string>
#include "PengelolaFile.h"
using namespace std;

struct Date {
    int hari;
    int bulan;
    int tahun;
    
    // Constructor
    Date() : hari(1), bulan(1), tahun(2000) {}
    Date(int h, int b, int t) : hari(h), bulan(b), tahun(t) {}
    
    // Format ke string DD/MM/YYYY
    string toString() const {
        return PengelolaFile::formatTanggal(hari, bulan, tahun);
    }
    
    // Parse dari string
    static Date fromString(const string& str) {
        int h, b, t;
        if (PengelolaFile::parseTanggal(str, h, b, t)) {
            return Date(h, b, t);
        }
        return Date();
    }
};

class KTP {
public:
    string nik;
    string nama;
    string alamat;
    Date tanggalLahir;
    string tempatLahir;
    bool jenisKelamin; // 1 = Laki-laki, 0 = Perempuan
    char golDarah;
    int agama; // kode integer
    bool statusPerkawinan;
    bool kewarganegaraan; // 1=WNI
    string rt, rw, kelurahan, kecamatan;
    Date berlakuHingga;

    // Constructor default
    KTP() : jenisKelamin(true), golDarah('O'), agama(1), 
            statusPerkawinan(false), kewarganegaraan(true) {
        berlakuHingga = Date(1, 1, 2050);
    }

    // Constructor lengkap
    KTP(string n, string nm, string al, Date tgl)
        : nik(n), nama(nm), alamat(al), tanggalLahir(tgl),
          jenisKelamin(true), golDarah('O'), agama(1),
          statusPerkawinan(false), kewarganegaraan(true) {
        berlakuHingga = Date(1, 1, 2050);
    }

    // Validasi NIK (harus 16 digit)
    bool validasiNIK() const {
        if (nik.length() != 16) return false;
        for (char c : nik) {
            if (!isdigit(c)) return false;
        }
        return true;
    }

    // Tampilkan info KTP
    void tampil() const {
        cout << "NIK           : " << nik << endl;
        cout << "Nama          : " << nama << endl;
        cout << "Tempat Lahir  : " << tempatLahir << endl;
        cout << "Tanggal Lahir : " << tanggalLahir.toString() << endl;
        cout << "Alamat        : " << alamat << endl;
        cout << "RT/RW         : " << rt << "/" << rw << endl;
        cout << "Kel/Kec       : " << kelurahan << " / " << kecamatan << endl;
        cout << "Jenis Kelamin : " << (jenisKelamin ? "Laki-laki" : "Perempuan") << endl;
        cout << "Gol. Darah    : " << golDarah << endl;
        cout << "Agama (kode)  : " << agama << endl;
        cout << "Status Kawin  : " << (statusPerkawinan ? "Menikah" : "Belum") << endl;
        cout << "Kewarganegaraan: " << (kewarganegaraan ? "WNI" : "WNA") << endl;
        cout << "Berlaku Hingga: " << berlakuHingga.toString() << endl;
    }

    // Konversi ke format file (untuk save ke TXT)
    // Format: NIK|NAMA|ALAMAT|TGL_LAHIR|TEMPAT_LAHIR|JK|GOL_DARAH|AGAMA|KAWIN|WARGA|RT|RW|KEL|KEC|BERLAKU
    string toFileFormat() const {
        string fields[15];
        fields[0] = nik;
        fields[1] = nama;
        fields[2] = alamat;
        fields[3] = tanggalLahir.toString();
        fields[4] = tempatLahir;
        fields[5] = (jenisKelamin ? "1" : "0");
        fields[6] = string(1, golDarah);
        fields[7] = to_string(agama);
        fields[8] = (statusPerkawinan ? "1" : "0");
        fields[9] = (kewarganegaraan ? "1" : "0");
        fields[10] = rt;
        fields[11] = rw;
        fields[12] = kelurahan;
        fields[13] = kecamatan;
        fields[14] = berlakuHingga.toString();
        
        return PengelolaFile::gabungField(fields, 15);
    }

    // Parse dari format file
    static KTP fromFileFormat(const string& line) {
        KTP ktp;
        string fields[20];
        int count;
        PengelolaFile::split(line, '|', fields, count);
        
        if (count >= 15) {
            ktp.nik = fields[0];
            ktp.nama = fields[1];
            ktp.alamat = fields[2];
            ktp.tanggalLahir = Date::fromString(fields[3]);
            ktp.tempatLahir = fields[4];
            ktp.jenisKelamin = (fields[5] == "1");
            ktp.golDarah = fields[6].empty() ? 'O' : fields[6][0];
            ktp.agama = stoi(fields[7]);
            ktp.statusPerkawinan = (fields[8] == "1");
            ktp.kewarganegaraan = (fields[9] == "1");
            ktp.rt = fields[10];
            ktp.rw = fields[11];
            ktp.kelurahan = fields[12];
            ktp.kecamatan = fields[13];
            ktp.berlakuHingga = Date::fromString(fields[14]);
        }
        
        return ktp;
    }

    // Operator untuk comparison (untuk BST)
    bool operator<(const KTP& other) const {
        return nik < other.nik;
    }
    
    bool operator>(const KTP& other) const {
        return nik > other.nik;
    }
    
    bool operator==(const KTP& other) const {
        return nik == other.nik;
    }
};

#endif
