#ifndef databerobat_h
#define databerobat_h

#include <iostream>
using namespace std;

struct dokter {
    string id, nama, jk, spesialis;
};
struct pasien {
    string id, nama, jk, tgl_lahir;
    int usia;
};
typedef dokter* infotypeD;
typedef pasien* infotypeP;

struct ElemenDokter;
typedef ElemenDokter* adrDokter;

struct ElemenPasien;
const int MAXDOKTER = 5;
typedef ElemenPasien* adrPasien;

struct ElemenDokter {
    infotypeD info;
    adrPasien pasienku;
    adrDokter next;
};

struct ElemenPasien {
    infotypeP info;
    adrDokter dokterku;
    adrPasien next;
};

struct listDokter {
    adrDokter firstD;
};

struct listPasien {
    adrPasien firstP;
};

void createListDokter(listDokter& D);                                // membuat list dokter
adrDokter createElemenDokter(infotypeD D);                           // membuat data dokter baru
void insertLastDokter(listDokter& LD, adrDokter D);                  // memasukkan data dokter ke list
adrDokter searchD(listDokter LD, string idpilihan);                  // mencari dokter berdasarkan spesialis
void deleteDokter(listPasien& LP, listDokter& LD, string idtujuan);  // hapus dokter berdasarkan id
void showAllDokter(listDokter LD);                                   // menampilkan semua list dokter
void hapusRelasiDenganPasien(listDokter& LD, string id);
void hapusRelasiDenganDokter(listPasien& LP, string id);

// menghubungkan keluhan pasien dgn spesialis dokter, meminta pasien memilih dokter berdasar iddokter, menghubungkan dokter dgn pasien
void relation(listDokter& LD, listPasien& LP, adrPasien pasienBaru, string kebSpesialis);

void createListPasien(listPasien& P);                                // membuat list pasien
adrPasien createElemenPasien(infotypeP P);                           // membuat data pasien baru
void insertLastPasien(listPasien& LP, adrPasien P);                  // memasukkan pasien ke list
adrPasien searchP(listPasien LP, string idtujuan);                   // mencari pasien berdasarkan id
void deletePasien(listDokter& LD, listPasien& LP, string idpasien);  // hapus pasien berdasarkan id
void showAllPasien(listPasien LP);                                   // menampilkan semua data pasien

void printAll(listPasien LP);  // menampilkan semua pasien beserta dokternya
void hapusDokterPadaPasien(listDokter& LD, listPasien& LP, string idPasien, string idDokter);

#endif