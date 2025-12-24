#include <iostream>
#include <limits>
#include "DataBerobat.h"
using namespace std;

static void clearIn() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static void menu() {
    cout << "\n===== DATA BEROBAT =====\n"
         << "1.  Tambah Dokter (Insert First)\n"
         << "2.  Tambah Dokter (Insert Last)\n"
         << "3.  Tambah Pasien (Insert First)\n"
         << "4.  Tambah Pasien (Insert Last)\n"
         << "5.  Buat Relasi Dokter-Pasien\n"
         << "6.  Hapus Dokter (by ID)\n"
         << "7.  Hapus Pasien (by ID)\n"
         << "8.  Hapus Relasi Dokter-Pasien\n"
         << "9.  Show Semua Dokter\n"
         << "10. Show Semua Pasien\n"
         << "11. Show Semua Pasien beserta Dokternya\n"
         << "12. Show Pasien oleh Dokter tertentu\n"
         << "13. Show Dokter oleh Pasien tertentu\n"
         << "14. Dokter tidak sibuk & paling sibuk\n"
         << "15. Hitung jumlah pasien dari dokter tertentu\n"
         << "16. Cari data child (Pasien) by ID\n"
         << "17. Cari child pada parent tertentu (cek relasi Dokter-Pasien)\n"
         << "18. DeleteLast Dokter (demo delete last)\n"
         << "19. DeleteFirst Pasien (demo delete first)\n"
         << "0.  Keluar\n"
         << "Pilih: ";
}

static void printPasienDetail(Pasien* p) {
    if (!p) { cout << "Pasien tidak ditemukan.\n"; return; }
    cout << "Pasien ditemukan:\n";
    cout << "  ID      : " << p->id << "\n";
    cout << "  Nama    : " << p->nama << "\n";
    cout << "  Umur    : " << p->umur << "\n";
    cout << "  Keluhan : " << p->keluhan << "\n";
}

int main() {
    ListDokter LD;
    ListPasien LP;
    createListDokter(LD);
    createListPasien(LP);

    int pilih;
    do {
        menu();
        if (!(cin >> pilih)) { clearIn(); continue; }
        clearIn();

        if (pilih == 1 || pilih == 2) {
            string id, nama, spes;
            int tarif;

            cout << "ID Dokter: "; getline(cin, id);
            if (findDokter(LD, id)) { cout << "Gagal: ID dokter sudah ada.\n"; continue; }

            cout << "Nama: "; getline(cin, nama);
            cout << "Spesialis: "; getline(cin, spes);
            cout << "Tarif (int): "; cin >> tarif; clearIn();

            Dokter* d = newDokter(id, nama, spes, tarif);
            (pilih == 1) ? insertDokterFirst(LD, d) : insertDokterLast(LD, d);
            cout << "Dokter ditambahkan.\n";
        }
        else if (pilih == 3 || pilih == 4) {
            string id, nama, keluhan;
            double umur;

            cout << "ID Pasien: "; getline(cin, id);
            if (findPasien(LP, id)) { cout << "Gagal: ID pasien sudah ada.\n"; continue; }

            cout << "Nama: "; getline(cin, nama);
            cout << "Umur (double): "; cin >> umur; clearIn();
            cout << "Keluhan: "; getline(cin, keluhan);

            Pasien* p = newPasien(id, nama, umur, keluhan);
            (pilih == 3) ? insertPasienFirst(LP, p) : insertPasienLast(LP, p);
            cout << "Pasien ditambahkan.\n";
        }
        else if (pilih == 5) {
            string idD, idP;
            cout << "ID Dokter: "; getline(cin, idD);
            cout << "ID Pasien: "; getline(cin, idP);

            Dokter* d = findDokter(LD, idD);
            Pasien* p = findPasien(LP, idP);

            if (!d || !p) {
                cout << "Gagal: Dokter/pasien tidak ditemukan.\n";
                continue;
            }

            if (addRelasi(LD, d, p)) cout << "Relasi berhasil dibuat.\n";
            else cout << "Gagal: relasi duplikat / pasien sudah punya 5 dokter.\n";
        }
        else if (pilih == 6) {
            string id;
            cout << "ID Dokter yang dihapus: "; getline(cin, id);
            cout << (deleteDokterById(LD, id) ? "Dokter dihapus (beserta relasinya).\n"
                                             : "Dokter tidak ditemukan.\n");
        }
        else if (pilih == 7) {
            string id;
            cout << "ID Pasien yang dihapus: "; getline(cin, id);
            cout << (deletePasienById(LD, LP, id) ? "Pasien dihapus (relasi di semua dokter ikut dibersihkan).\n"
                                                 : "Pasien tidak ditemukan.\n");
        }
        else if (pilih == 8) {
            string idD, idP;
            cout << "ID Dokter: "; getline(cin, idD);
            cout << "ID Pasien: "; getline(cin, idP);

            Dokter* d = findDokter(LD, idD);
            Pasien* p = findPasien(LP, idP);

            if (!d || !p) { cout << "Dokter/pasien tidak ditemukan.\n"; continue; }
            cout << (deleteRelasi(d, p) ? "Relasi dihapus.\n" : "Relasi tidak ada.\n");
        }
        else if (pilih == 9) showAllDokter(LD);
        else if (pilih == 10) showAllPasien(LP);
        else if (pilih == 11) showAllPasienBesertaDokter(LD, LP);
        else if (pilih == 12) {
            string idD;
            cout << "ID Dokter: "; getline(cin, idD);
            showPasienByDokter(findDokter(LD, idD));
        }
        else if (pilih == 13) {
            string idP;
            cout << "ID Pasien: "; getline(cin, idP);
            showDokterByPasien(LD, findPasien(LP, idP));
        }
        else if (pilih == 14) showDokterTidakSibukDanPalingSibuk(LD);
        else if (pilih == 15) {
            string idD;
            cout << "ID Dokter: "; getline(cin, idD);
            Dokter* d = findDokter(LD, idD);
            if (!d) cout << "Dokter tidak ditemukan.\n";
            else cout << "Jumlah pasien dokter tsb: " << countPasienOnDokter(d) << "\n";
        }

        // (iii.5) Mencari data child (di desain ini: child = PASIEN)
        else if (pilih == 16) {
            string idP;
            cout << "ID Pasien yang dicari: "; getline(cin, idP);
            Pasien* p = findPasien(LP, idP);
            printPasienDetail(p);
            if (p) {
                // bonus info: berapa dokter yang menangani pasien ini (scan LD)
                cout << "  Ditangani oleh " << countDokterForPasien(LD, p) << " dokter.\n";
            }
        }

        // (iii.9) Mencari child pada parent tertentu: cek apakah dokter menangani pasien
        else if (pilih == 17) {
            string idD, idP;
            cout << "ID Dokter: "; getline(cin, idD);
            cout << "ID Pasien: "; getline(cin, idP);

            Dokter* d = findDokter(LD, idD);
            Pasien* p = findPasien(LP, idP);

            if (!d || !p) {
                cout << "Dokter/pasien tidak ditemukan.\n";
                continue;
            }

            Relasi* r = findRelasiOnDokter(d, p);
            if (r) cout << "Hasil: YA, dokter tersebut menangani pasien itu.\n";
            else   cout << "Hasil: TIDAK, relasi tidak ada.\n";
        }

        // Demo delete last dokter (untuk memenuhi i.2: operasi delete "utama" beda antar list)
        else if (pilih == 18) {
            if (deleteDokterLast(LD)) cout << "DeleteLast Dokter berhasil.\n";
            else cout << "Gagal: list dokter kosong.\n";
        }

        // Demo delete first pasien (untuk memenuhi i.2: operasi delete "utama" beda antar list)
        else if (pilih == 19) {
            if (deletePasienFirst(LP)) cout << "DeleteFirst Pasien berhasil.\n";
            else cout << "Gagal: list pasien kosong.\n";
        }

    } while (pilih != 0);

    cout << "Selesai.\n";
    return 0;
}
