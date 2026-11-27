#include "databerobat.h"

int main() {
    listDokter LD;
    listPasien LP;
    string keluhan;

    createListDokter(LD);
    createListPasien(LP);

    infotypeD D1 = new dokter;
    infotypeD D2 = new dokter;
    infotypeD D3 = new dokter;
    infotypeD D4 = new dokter;
    infotypeD D5 = new dokter;
    infotypeD D6 = new dokter;

    infotypeP P1 = new pasien;
    infotypeP P2 = new pasien;

    D1->id = "D01";
    D1->nama = "Budi Heriawan";
    D1->jk = "Pria";
    D1->spesialis = "Mata";

    D2->id = "D02";
    D2->nama = "Kristina Bella";
    D2->jk = "Wanita";
    D2->spesialis = "Jantung";

    D3->id = "D03";
    D3->nama = "Michelle Wang";
    D3->jk = "Wanita";
    D3->spesialis = "Kulit";

    D4->id = "D04";
    D4->nama = "Chiko Tenxi";
    D4->jk = "Pria";
    D4->spesialis = "Bedah Plastik";

    D5->id = "D05";
    D5->nama = "Scott Mccal";
    D5->jk = "Pria";
    D5->spesialis = "THT";

    D6->id = "D06";
    D6->nama = "Ita Citata";
    D6->jk = "Wanita";
    D6->spesialis = "Jiwa";

    insertLastDokter(LD, createElemenDokter(D1));
    insertLastDokter(LD, createElemenDokter(D2));
    insertLastDokter(LD, createElemenDokter(D3));
    insertLastDokter(LD, createElemenDokter(D4));
    insertLastDokter(LD, createElemenDokter(D5));
    insertLastDokter(LD, createElemenDokter(D6));

    P1->id = "P01";
    P1->nama = "Cellin";
    P1->jk = "Wanita";
    P1->tgl_lahir = "Washington, 28-02-2000";
    P1->usia = 25;

    P2->id = "P02";
    P2->nama = "Malia";
    P2->jk = "Wanita";
    P2->tgl_lahir = "California, 28-02-2004";
    P2->usia = 21;

    insertLastPasien(LP, createElemenPasien(P1));
    insertLastPasien(LP, createElemenPasien(P2));

    adrPasien p1 = searchP(LP, "P01");
    adrPasien p2 = searchP(LP, "P02");

    relation(LD, LP, p1, "Jiwa");
    relation(LD, LP, p1, "Jantung");
    relation(LD, LP, p2, "Bedah Plastik");

    bool exit = false;
    while (exit == false) {
        int i;
        cout << "Menu: \n"
             << "1. Tambah Dokter\n"
             << "2. Tambah Pasien\n"
             << "3. Tampilkan Semua Dokter\n"
             << "4. Tampilkan Semua Pasien\n"
             << "5. Tampilkan Semua Data Berobat\n"
             << "6. Hapus Dokter\n"
             << "7. Hapus Pasien\n"
             << "8. Cari Dokter\n"
             << "9. Cari Pasien\n"
             << "10. Tambah Dokter Pada Pasien\n"
             << "11. Hapus Dokter Pada Pasien\n"
             << "12. Keluar" << endl;
        cout << "Silahkan pilih menu: ";
        cin >> i;

        switch (i) {
            case 1: {
                infotypeD D = new dokter;

                cout << "\n";
                cin.ignore();
                cout << "Masukkan Data Dokter:" << endl;

                bool start = false;

                while (!start) {
                    bool IDSsama = false;

                    cout << "ID: ";
                    getline(cin, D->id);

                    adrDokter temp = LD.firstD;
                    while (temp != NULL) {
                        if (temp->info->id == D->id) {
                            IDSsama = true;
                            break;
                        }
                        temp = temp->next;
                    }

                    if (IDSsama == true) {
                        cout << "ID yang anda masukkan tidak valid\n";
                    } else {
                        start = true;
                    }
                }

                cout << "Nama: ";
                getline(cin, D->nama);
                cout << "Jenis Kelamin (Pria/Wanita): ";
                getline(cin, D->jk);
                cout << "Spesialis: ";
                getline(cin, D->spesialis);
                insertLastDokter(LD, createElemenDokter(D));
                cout << "\n";
                break;
            }
            case 2: {
                infotypeP P = new pasien;

                cout << "\n";
                cin.ignore();
                cout << "Masukkan Data Pasien:" << endl;

                bool start = false;

                while (!start) {
                    bool IDSsama = false;

                    cout << "ID: ";
                    getline(cin, P->id);

                    adrPasien temp = LP.firstP;
                    while (temp != NULL) {
                        if (temp->info->id == P->id) {
                            IDSsama = true;
                            break;
                        }
                        temp = temp->next;
                    }

                    if (IDSsama == true) {
                        cout << "ID yang anda masukkan tidak valid\n";
                    } else {
                        start = true;
                    }
                }

                cout << "Nama: ";
                getline(cin, P->nama);
                cout << "Jenis Kelamin (Pria/Wanita): ";
                getline(cin, P->jk);
                cout << "Tempat, tanggal lahir: ";
                getline(cin, P->tgl_lahir);
                cout << "Usia: ";
                cin >> P->usia;
                cin.ignore();

                adrPasien adrP = createElemenPasien(P);
                insertLastPasien(LP, adrP);

                while (true) {
                    cout << "\nMasukkan keluhan (ketik 'Selesai' untuk mengakhiri): ";
                    getline(cin, keluhan);

                    if (keluhan == "Selesai") {
                        break;
                    } else {
                        relation(LD, LP, adrP, keluhan);
                    }
                }
                cout << "\n";
                break;
            }
            case 3:
                showAllDokter(LD);
                break;
            case 4:
                showAllPasien(LP);
                break;
            case 5:
                printAll(LP);
                break;
            case 6: {
                cin.ignore();
                string iddokterdelete;
                cout << "\nMasukkan ID dokter: ";
                getline(cin, iddokterdelete);

                deleteDokter(LP, LD, iddokterdelete);
                cout << "\n";
                break;
            }
            case 7: {
                cin.ignore();
                string idpasiendelete;
                cout << "\nMasukkan ID pasien: ";
                getline(cin, idpasiendelete);

                deletePasien(LD, LP, idpasiendelete);
                cout << "\n";
                break;
            }
            case 8: {
                cin.ignore();
                string idDokter;
                cout << "\nMasukkan ID dokter: ";
                getline(cin, idDokter);

                adrDokter hasil1;
                hasil1 = searchD(LD, idDokter);
                if (hasil1 == NULL) {
                    cout << "Dokter tidak ditemukan\n";
                } else {
                    cout << "\nNama: " << hasil1->info->nama << "\n";
                    cout << "id: " << hasil1->info->id << "\n";
                    cout << "Jenis Kelamin: " << hasil1->info->jk << "\n";
                    cout << "Spesialis: " << hasil1->info->spesialis << "\n";
                }
                cout << "\n";
                break;
            }
            case 9: {
                cin.ignore();
                string idPasien;
                cout << "\nMasukkan ID pasien: ";
                getline(cin, idPasien);

                adrPasien hasil;
                hasil = searchP(LP, idPasien);
                if (hasil == NULL) {
                    cout << "Pasien tidak ditemukan\n";
                } else {
                    cout << "\nID Pasien: " << hasil->info->id << "\n";
                    cout << "Nama: " << hasil->info->nama << "\n";
                    cout << "Jenis Kelamin: " << hasil->info->jk << "\n";
                    cout << "Tempat, Tanggal lahir: " << hasil->info->tgl_lahir << "\n";
                    cout << "Usia: " << hasil->info->usia << "\n";
                }
                cout << "\n";
                break;
            }
            case 10: {
                cin.ignore();
                string idtujuan;
                string keluhan;
                cout << "\nMasukkan id pasien: ";
                getline(cin, idtujuan);

                adrPasien hasilPasien = searchP(LP, idtujuan);
                if (hasilPasien != NULL) {
                    cout << "Masukkan keluhan: ";
                    getline(cin, keluhan);
                    relation(LD, LP, hasilPasien, keluhan);

                } else {
                    cout << "Pasien tidak ditemukan\n";
                }
                cout << "\n";
                break;
            }
            case 11: {
                cin.ignore();
                string idpasien;
                string iddokter;

                cout << "\nMasukkan id pasien: ";
                getline(cin, idpasien);

                adrPasien hasilPasien = searchP(LP, idpasien);

                if (hasilPasien != NULL) {
                    cout << "\nMasukkan id dokter: ";
                    getline(cin, iddokter);

                    adrDokter hasilDokter = searchD(LD, iddokter);

                    if (hasilDokter != NULL) {
                        hapusDokterPadaPasien(LD, LP, idpasien, iddokter);
                        cout << "\n";
                    } else {
                        cout << "\nDokter tidak ditemukan\n";
                        cout << "\n";
                    }
                } else {
                    cout << "Pasien tidak ditemukan\n";
                    cout << "\n";
                }
                break;
            }
            case 12: {
                cout << "\nProgram Selesai. Terima kasih!" << endl;
                cout << "\n";
                exit = true;
                break;
            }
            default:
                cout << "Input tidak sesuai. Coba lagi!" << endl;
        }
    }
    return 0;
}