#include "databerobat.h"

void createListDokter(listDokter& D) {  // membuat list dokter
    D.firstD = NULL;
}
adrDokter createElemenDokter(infotypeD D) {  // membuat data dokter baru
    adrDokter v = new ElemenDokter;
    v->info = new dokter;

    v->info->id = D->id;
    v->info->jk = D->jk;
    v->info->nama = D->nama;
    v->info->spesialis = D->spesialis;
    v->pasienku = NULL;
    v->next = NULL;
    return v;
}

void insertLastDokter(listDokter& LD, adrDokter D) {  // memasukkan data dokter ke list
    if (LD.firstD != NULL) {
        adrDokter temp = LD.firstD;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = D;
    } else {
        LD.firstD = D;
    }
}

adrDokter searchD(listDokter LD, string idPilihan) {  // mencari dokter berdasarkan spesialis
    if (LD.firstD != NULL) {
        adrDokter temp = LD.firstD;
        while (temp != NULL && temp->info->id != idPilihan) {
            temp = temp->next;
        }
        if (temp != NULL) {
            return temp;
        }
    }
    return NULL;
}

void deleteDokter(listPasien& LP, listDokter& LD, string idtujuan) {  // hapus dokter berdasarkan id
    adrDokter hasil = searchD(LD, idtujuan);

    if (hasil == NULL) {
        cout << "Dokter tidak ditemukan\n";
        return;
    }

    if (LD.firstD == NULL) {
        cout << "List dokter masih kosong";
    } else if (hasil == LD.firstD) {
        if (LD.firstD->next != NULL) {
            LD.firstD = hasil->next;
        } else {
            LD.firstD = NULL;
        }
    } else if (hasil != NULL && hasil != LD.firstD) {
        adrDokter temp = LD.firstD;
        while (temp != NULL && temp->next != hasil) {
            temp = temp->next;
        }
        temp->next = hasil->next;
    }

    hapusRelasiDenganDokter(LP, idtujuan);
    delete hasil;
}

void showAllDokter(listDokter LD) {  // menampilkan semua list dokter
    adrDokter temp = LD.firstD;
    cout << "\n ====== DAFTAR DOKTER ======\n"
         << endl;

    while (temp != NULL) {
        cout << "Nama: " << temp->info->nama << "\n";
        cout << "id: " << temp->info->id << "\n";
        cout << "Jenis Kelamin: " << temp->info->jk << "\n";
        cout << "Spesialis: " << temp->info->spesialis << "\n";

        adrPasien p = temp->pasienku;
        while (p != NULL) {
            cout << "ID Pasien: " << p->info->id << "\n";
            p = p->next;
        }

        cout << "============================\n";
        temp = temp->next;
    }
    cout << "\n";
}

void relation(listDokter& LD, listPasien& LP, adrPasien pasienBaru, string kebSpesialis) {  // menghubungkan keluhan pasien dgn spesialis dokter, meminta pasien memilih dokter berdasar iddokter, menghubungkan dokter dgn pasien
    adrDokter temp = LD.firstD;
    int count = 0;
    bool sama = false;

    adrDokter d = pasienBaru->dokterku;
    while (d != NULL) {
        if (d->info->spesialis == kebSpesialis) {
            sama = true;
            break;
        }
        d = d->next;
    }

    if (sama == false) {
        cout << "Dokter yang tersedia: \n";

        while (temp != NULL) {
            if (temp->info->spesialis == kebSpesialis) {
                count++;
                cout << count << ". " << "Nama: " << temp->info->nama << "\n";
                cout << "   id: " << temp->info->id << "\n";
                cout << "   Jenis Kelamin: " << temp->info->jk << "\n";
            }
            temp = temp->next;
        }

        string idPilihan;
        adrDokter hasil;

        if (count != 0) {
            while (true) {
                cout << "Masukkan id dokter pilihan anda: ";
                cin >> idPilihan;
                cin.ignore();
                hasil = searchD(LD, idPilihan);
                if (hasil == NULL) {
                    cout << "Hasil tidak ditemukan, masukkan id yang valid\n";
                } else if (hasil->info->spesialis != kebSpesialis) {
                    cout << "Id yang anda masukkan tidak sesuai \n";
                } else {
                    break;
                }
            }

            int count = 0;

            adrDokter pb = pasienBaru->dokterku;
            while (pb != NULL) {
                count++;
                pb = pb->next;
            }

            if (count >= MAXDOKTER) {
                cout << "Pasien sudah memiliki 5 dokter.\n";
            } else {
                if (pasienBaru->dokterku == NULL) {
                    pasienBaru->dokterku = hasil;
                } else {
                    adrDokter db = pasienBaru->dokterku;
                    while (db->next != NULL) {
                        db = db->next;
                    }
                    db->next = hasil;
                }

                if (hasil->pasienku == NULL) {
                    hasil->pasienku = pasienBaru;
                } else {
                    adrPasien pb = hasil->pasienku;
                    while (pb->next != NULL) {
                        pb = pb->next;
                    }
                    pb->next = pasienBaru;
                }
            }
        } else {
            cout << "   -   \n";
            cout << "Mohon maaf dokter belum tersedia\n";
        }
    } else {
        cout << "Keluhan sudah ada\n";
    }
}

void createListPasien(listPasien& P) {  // membuat list pasien
    P.firstP = nullptr;
}

adrPasien createElemenPasien(infotypeP P) {  // membuat data pasien baru
    adrPasien x = new ElemenPasien;
    x->info = new pasien;

    x->info->id = P->id;
    x->info->nama = P->nama;
    x->info->jk = P->jk;
    x->info->tgl_lahir = P->tgl_lahir;
    x->info->usia = P->usia;
    x->dokterku = NULL;
    x->next = nullptr;
    return x;
}

void insertLastPasien(listPasien& LP, adrPasien P) {  // memasukkan pasien ke list
    if (LP.firstP == nullptr) {
        LP.firstP = P;
    } else {
        adrPasien temp = LP.firstP;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = P;
    }
}

adrPasien searchP(listPasien LP, string idtujuan) {  // mencari pasien berdasarkan id
    adrPasien temp = LP.firstP;
    while (temp != nullptr) {
        if (temp->info->id == idtujuan) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

void deletePasien(listDokter& LD, listPasien& LP, string idpasien) {  // hapus pasien berdasarkan id
    adrPasien hasil = searchP(LP, idpasien);

    if (hasil == NULL) {
        cout << "Pasien tidak ditemukan.\n";
        return;
    }

    if (LP.firstP == NULL) {
        cout << "List pasien masih kosong";
    } else if (hasil != NULL && hasil == LP.firstP) {
        if (LP.firstP->next != NULL) {
            LP.firstP = hasil->next;
        } else {
            LP.firstP = NULL;
        }
    } else if (hasil != NULL && hasil != LP.firstP) {
        adrPasien temp = LP.firstP;
        while (temp != NULL && temp->next != hasil) {
            temp = temp->next;
        }
        temp->next = hasil->next;
    }
    hapusRelasiDenganPasien(LD, idpasien);
    delete hasil;
}

void showAllPasien(listPasien LP) {  // menampilkan semua data pasien
    adrPasien temp = LP.firstP;

    cout << "\n====== DAFTAR PASIEN ======" << endl;
    while (temp != nullptr) {
        cout << "ID Pasien: " << temp->info->id << "\n";
        cout << "Nama: " << temp->info->nama << "\n";
        cout << "Jenis Kelamin: " << temp->info->jk << "\n";
        cout << "Tempat, Tanggal lahir: " << temp->info->tgl_lahir << "\n";
        cout << "Usia: " << temp->info->usia << "\n";

        adrDokter d = temp->dokterku;
        while (d != NULL) {
            cout << "ID Dokter: " << d->info->id << "\n";
            d = d->next;
            ;
        }

        cout << "==================================\n";
        temp = temp->next;
    }
    cout << "\n";
}

void printAll(listPasien LP) {  // menampilkan semua pasien beserta dokternya
    adrPasien temp_p = LP.firstP;
    // adrDokter temp_d = LD.firstD;
    int nomor = 0;
    cout << "=================== DATA BEROBAT ===================\n";
    while (temp_p != nullptr) {
        nomor++;
        cout << "PASIEN " << nomor << "\n";
        cout << "ID Pasien: " << temp_p->info->id << "\n";
        cout << "Nama: " << temp_p->info->nama << "\n";
        cout << "Jenis Kelamin: " << temp_p->info->jk << "\n";
        cout << "Tempat, Tanggal lahir: " << temp_p->info->tgl_lahir << "\n";
        cout << "Usia: " << temp_p->info->usia << "\n";
        cout << "_____________________________\n";

        adrDokter d = temp_p->dokterku;
        while (d != NULL) {
            cout << "Dokter:" << "\n";
            cout << "ID: " << d->info->id << "\n";
            cout << "Nama: " << d->info->nama << "\n";
            cout << "Jenis Kelamin: " << d->info->jk << "\n";
            cout << "Spesialis: " << d->info->spesialis << "\n";
            cout << "_____________________________\n";
            d = d->next;
        }

        cout << "\n";
        temp_p = temp_p->next;
    }
}
void hapusRelasiDenganDokter(listPasien& LP, string id) {  // punya pasien butuh id dokter
    adrPasien temp = LP.firstP;

    while (temp != NULL) {
        adrDokter d = temp->dokterku;
        adrDokter prev = NULL;

        while (d != NULL) {
            if (d->info->id == id) {
                if (prev == NULL) {
                    temp->dokterku = d->next;
                    d = temp->dokterku;
                } else {
                    prev->next = d->next;
                    d = d->next;
                }
            } else {
                prev = d;
                d = d->next;
            }
        }
        temp = temp->next;
    }
}
void hapusRelasiDenganPasien(listDokter& LD, string id) {  // punyadokter bth id pasien
    adrDokter temp = LD.firstD;

    while (temp != NULL) {
        adrPasien p = temp->pasienku;
        adrPasien prev = NULL;

        while (p != NULL) {
            if (p->info->id == id) {
                if (prev == NULL) {
                    temp->pasienku = p->next;
                    p = temp->pasienku;
                } else {
                    prev->next = p->next;
                    p = p->next;
                }
            } else {
                prev = p;
                p = p->next;
            }
        }
        temp = temp->next;
    }
}

void hapusDokterPadaPasien(listDokter& LD, listPasien& LP, string idPasien, string idDokter) {
    adrPasien pasien = searchP(LP, idPasien);
    adrDokter prev = NULL;
    bool hapus = false;

    adrDokter d = pasien->dokterku;
    while (d != NULL) {
        if (d->info->id == idDokter) {
            if (prev == NULL) {
                pasien->dokterku = d->next;
                d = pasien->dokterku;
                hapus = true;
                cout << "Menghapus dokter berhasil!\n";
                break;
            } else {
                prev->next = d->next;
                d = d->next;
            }
        } else {
            prev = d;
            d = d->next;
        }
    }

    if (hapus == false) {
        cout << "Dokter tidak ditemukan pada list dokter pasien\n";
    } else {
        adrDokter temp = LD.firstD;
        adrPasien prev2 = NULL;

        while (temp != NULL && temp->info->id != idDokter) {
            temp = temp->next;
        }

        adrPasien p = temp->pasienku;
        while (p != NULL) {
            if (p->info->id == idPasien) {
                if (prev2 == NULL) {
                    temp->pasienku = p->next;
                    p = temp->pasienku;
                } else {
                    prev2->next = p->next;
                    p = p->next;
                }
            } else {
                prev2 = p;
                p = p->next;
            }
        }
    }
}