#include "DataBerobat.h"
#include <iostream>
using namespace std;

/*  CREATE LIST  */
void createListDokter(ListDokter& LD) { LD.head = LD.tail = nullptr; }
void createListPasien(ListPasien& LP) { LP.tail = nullptr; }

/*  CREATE NODE  */
Dokter* newDokter(const string& id, const string& nama, const string& spesialis, int tarif) {
    Dokter* d = new Dokter{ id, nama, spesialis, tarif, nullptr, nullptr, nullptr };
    return d;
}
Pasien* newPasien(const string& id, const string& nama, double umur, const string& keluhan) {
    Pasien* p = new Pasien{ id, nama, umur, keluhan, nullptr };
    return p;
}
Relasi* newRelasi(Pasien* p) {
    Relasi* r = new Relasi{ p, nullptr };
    return r;
}

/*  INSERT DOKTER (DLL)  */
void insertDokterFirst(ListDokter& LD, Dokter* d) {
    d->prev = nullptr;
    d->next = LD.head;
    if (LD.head) LD.head->prev = d;
    else LD.tail = d;
    LD.head = d;
}
void insertDokterLast(ListDokter& LD, Dokter* d) {
    d->next = nullptr;
    d->prev = LD.tail;
    if (LD.tail) LD.tail->next = d;
    else LD.head = d;
    LD.tail = d;
}

/*  INSERT PASIEN (Circular SLL)  */
void insertPasienFirst(ListPasien& LP, Pasien* p) {
    if (!LP.tail) {
        LP.tail = p;
        p->next = p;
    } else {
        p->next = LP.tail->next; // head
        LP.tail->next = p;       // new head
    }
}
void insertPasienLast(ListPasien& LP, Pasien* p) {
    if (!LP.tail) {
        LP.tail = p;
        p->next = p;
    } else {
        p->next = LP.tail->next; // head
        LP.tail->next = p;
        LP.tail = p;
    }
}

/*  DELETE FIRST/LAST DOKTER  */
static void deleteAllRelasiDokter(Dokter* d) {
    Relasi* r = d->firstRel;
    while (r) {
        Relasi* nx = r->next;
        delete r;
        r = nx;
    }
    d->firstRel = nullptr;
}

bool deleteDokterFirst(ListDokter& LD) {
    if (!LD.head) return false;
    Dokter* del = LD.head;
    LD.head = del->next;
    if (LD.head) LD.head->prev = nullptr;
    else LD.tail = nullptr;
    deleteAllRelasiDokter(del);
    delete del;
    return true;
}
bool deleteDokterLast(ListDokter& LD) {
    if (!LD.tail) return false;
    Dokter* del = LD.tail;
    LD.tail = del->prev;
    if (LD.tail) LD.tail->next = nullptr;
    else LD.head = nullptr;
    deleteAllRelasiDokter(del);
    delete del;
    return true;
}

/*  DELETE FIRST/LAST PASIEN  */
bool deletePasienFirst(ListPasien& LP) {
    if (!LP.tail) return false;
    Pasien* head = LP.tail->next;
    if (head == LP.tail) { // 1 node
        delete head;
        LP.tail = nullptr;
        return true;
    }
    LP.tail->next = head->next;
    delete head;
    return true;
}
bool deletePasienLast(ListPasien& LP) {
    if (!LP.tail) return false;
    Pasien* tail = LP.tail;
    if (tail->next == tail) { // 1 node
        delete tail;
        LP.tail = nullptr;
        return true;
    }
    // cari node sebelum tail
    Pasien* prev = tail->next; // head
    while (prev->next != tail) prev = prev->next;
    prev->next = tail->next;   // sambungkan ke head
    LP.tail = prev;
    delete tail;
    return true;
}

/*  SEARCH PARENT  */
Dokter* findDokter(ListDokter LD, const string& id) {
    Dokter* cur = LD.head;
    while (cur) {
        if (cur->id == id) return cur;
        cur = cur->next;
    }
    return nullptr;
}
Pasien* findPasien(ListPasien LP, const string& id) {
    if (!LP.tail) return nullptr;
    Pasien* cur = LP.tail->next; // head
    do {
        if (cur->id == id) return cur;
        cur = cur->next;
    } while (cur != LP.tail->next);
    return nullptr;
}

/*  CHILD HELPERS  */
Relasi* findRelasiOnDokter(Dokter* d, Pasien* p) {
    if (!d || !p) return nullptr;
    Relasi* r = d->firstRel;
    while (r) {
        if (r->p == p) return r;
        r = r->next;
    }
    return nullptr;
}

int countPasienOnDokter(Dokter* d) {
    int cnt = 0;
    for (Relasi* r = d ? d->firstRel : nullptr; r; r = r->next) cnt++;
    return cnt;
}

int countDokterForPasien(ListDokter LD, Pasien* p) {
    int cnt = 0;
    for (Dokter* d = LD.head; d; d = d->next) {
        if (findRelasiOnDokter(d, p)) cnt++;
    }
    return cnt;
}

/*  RELASI OPS  */
bool addRelasi(ListDokter LD, Dokter* d, Pasien* p) {
    if (!d || !p) return false;
    if (findRelasiOnDokter(d, p)) return false;             // duplikat
    if (countDokterForPasien(LD, p) >= 5) return false;     // max 5 dokter/pasien

    Relasi* r = newRelasi(p);
    r->next = d->firstRel;
    d->firstRel = r;
    return true;
}

bool deleteRelasi(Dokter* d, Pasien* p) {
    if (!d || !p) return false;
    Relasi* prev = nullptr;
    Relasi* cur = d->firstRel;
    while (cur) {
        if (cur->p == p) {
            if (!prev) d->firstRel = cur->next;
            else prev->next = cur->next;
            delete cur;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

/*  DELETE BY ID  */
bool deleteDokterById(ListDokter& LD, const string& id) {
    Dokter* cur = LD.head;
    while (cur && cur->id != id) cur = cur->next;
    if (!cur) return false;

    // unlink DLL
    if (cur->prev) cur->prev->next = cur->next;
    else LD.head = cur->next;

    if (cur->next) cur->next->prev = cur->prev;
    else LD.tail = cur->prev;

    deleteAllRelasiDokter(cur);
    delete cur;
    return true;
}

bool deletePasienById(ListDokter& LD, ListPasien& LP, const string& id) {
    Pasien* target = findPasien(LP, id);
    if (!target) return false;

    // 1) hapus semua relasi yang menunjuk ke pasien ini (scan semua dokter)
    for (Dokter* d = LD.head; d; d = d->next) {
        while (deleteRelasi(d, target)) { /* hapus semua kemunculan (harusnya 1) */ }
    }

    // 2) hapus dari circular list pasien
    // kasus 1 node
    if (LP.tail && LP.tail->next == LP.tail && LP.tail == target) {
        delete target;
        LP.tail = nullptr;
        return true;
    }

    // cari prev dari target
    Pasien* prev = LP.tail ? LP.tail->next : nullptr; // head
    if (!prev) return false;

    while (prev->next != target && prev->next != LP.tail->next) prev = prev->next;
    if (prev->next != target) return false; // tidak ketemu (harusnya tidak terjadi)

    prev->next = target->next;

    // jika target adalah tail, geser tail ke prev
    if (LP.tail == target) LP.tail = prev;

    // jika target adalah head, otomatis sudah terganti via tail->next (karena circular)
    delete target;
    return true;
}

/*  SHOW  */
void showAllDokter(ListDokter LD) {
    cout << "\n=== LIST DOKTER ===\n";
    if (!LD.head) { cout << "(kosong)\n"; return; }
    for (Dokter* d = LD.head; d; d = d->next) {
        cout << "[" << d->id << "] " << d->nama
             << " | " << d->spesialis
             << " | tarif=" << d->tarif
             << " | pasien=" << countPasienOnDokter(d) << "\n";
    }
}

void showAllPasien(ListPasien LP) {
    cout << "\n=== LIST PASIEN ===\n";
    if (!LP.tail) { cout << "(kosong)\n"; return; }
    Pasien* cur = LP.tail->next; // head
    do {
        cout << "[" << cur->id << "] " << cur->nama
             << " | umur=" << cur->umur
             << " | keluhan=" << cur->keluhan << "\n";
        cur = cur->next;
    } while (cur != LP.tail->next);
}

void showPasienByDokter(Dokter* d) {
    cout << "\n=== PASIEN oleh DOKTER ===\n";
    if (!d) { cout << "Dokter tidak valid.\n"; return; }
    cout << "Dokter: [" << d->id << "] " << d->nama << " (" << d->spesialis << ")\n";
    if (!d->firstRel) { cout << "(tidak ada pasien)\n"; return; }

    for (Relasi* r = d->firstRel; r; r = r->next) {
        cout << "  - [" << r->p->id << "] " << r->p->nama
             << " | umur=" << r->p->umur
             << " | keluhan=" << r->p->keluhan << "\n";
    }
}

void showDokterByPasien(ListDokter LD, Pasien* p) {
    cout << "\n=== DOKTER oleh PASIEN ===\n";
    if (!p) { cout << "Pasien tidak valid.\n"; return; }
    cout << "Pasien: [" << p->id << "] " << p->nama << "\n";

    bool ada = false;
    for (Dokter* d = LD.head; d; d = d->next) {
        if (findRelasiOnDokter(d, p)) {
            ada = true;
            cout << "  - [" << d->id << "] " << d->nama
                 << " (" << d->spesialis << "), tarif=" << d->tarif << "\n";
        }
    }
    if (!ada) cout << "(belum ada dokter)\n";
}

void showAllPasienBesertaDokter(ListDokter LD, ListPasien LP) {
    cout << "\n=== SEMUA PASIEN + DOKTERNYA ===\n";
    if (!LP.tail) { cout << "(pasien kosong)\n"; return; }

    Pasien* cur = LP.tail->next; // head
    do {
        cout << "\nPasien: [" << cur->id << "] " << cur->nama
             << " | umur=" << cur->umur
             << " | keluhan=" << cur->keluhan << "\n";

        cout << "Dokter: \n";
        bool ada = false;
        for (Dokter* d = LD.head; d; d = d->next) {
            if (findRelasiOnDokter(d, cur)) {
                ada = true;
                cout << "  - [" << d->id << "] " << d->nama
                     << " (" << d->spesialis << "), tarif=" << d->tarif << "\n";
            }
        }
        if (!ada) cout << "  (tidak ada)\n";

        cur = cur->next;
    } while (cur != LP.tail->next);
}

void showDokterTidakSibukDanPalingSibuk(ListDokter LD) {
    cout << "\n=== DOKTER TIDAK SIBUK & PALING SIBUK ===\n";
    if (!LD.head) { cout << "(dokter kosong)\n"; return; }

    int maxCnt = -1;
    for (Dokter* d = LD.head; d; d = d->next) {
        int c = countPasienOnDokter(d);
        if (c > maxCnt) maxCnt = c;
    }

    cout << "Tidak sibuk (0 pasien):\n";
    bool ada0 = false;
    for (Dokter* d = LD.head; d; d = d->next) {
        if (countPasienOnDokter(d) == 0) {
            ada0 = true;
            cout << "  - [" << d->id << "] " << d->nama << " (" << d->spesialis << ")\n";
        }
    }
    if (!ada0) cout << "  (tidak ada)\n";

    cout << "\nPaling sibuk (pasien = " << maxCnt << "):\n";
    for (Dokter* d = LD.head; d; d = d->next) {
        if (countPasienOnDokter(d) == maxCnt) {
            cout << "  - [" << d->id << "] " << d->nama << " (" << d->spesialis << ")\n";
        }
    }
}
