#ifndef DATABEROBAT_H
#define DATABEROBAT_H

#include <string>
using namespace std;

struct Pasien;
struct Dokter;
struct Relasi;

/* CHILD (RELASI) 
   pointer: Pasien* p
   Relasi disimpan di sisi Dokter 
*/
struct Relasi {
    Pasien* p;
    Relasi* next;
};

//  PARENT: PASIEN (Circular Singly, TANPA relasi)
struct Pasien {
    string id;
    string nama;
    double umur;     // real
    string keluhan;
    Pasien* next;
};

struct ListPasien {
    Pasien* tail;    
};

//  PARENT: DOKTER doubl linked list
struct Dokter {
    string id;
    string nama;
    string spesialis;
    int tarif;        
    Relasi* firstRel; // list relasi (pasien yang ditangani)
    Dokter* prev;
    Dokter* next;
};

struct ListDokter {
    Dokter* head;
    Dokter* tail;
};

//  CREATE LIST  
void createListDokter(ListDokter& LD);
void createListPasien(ListPasien& LP);

//  CREATE NODE  
Dokter* newDokter(const string& id, const string& nama, const string& spesialis, int tarif);
Pasien* newPasien(const string& id, const string& nama, double umur, const string& keluhan);
Relasi* newRelasi(Pasien* p);

//  INSERT (PARENT)  
void insertDokterFirst(ListDokter& LD, Dokter* d);
void insertDokterLast(ListDokter& LD, Dokter* d);
void insertPasienFirst(ListPasien& LP, Pasien* p);
void insertPasienLast(ListPasien& LP, Pasien* p);

//  DELETE FIRST/LAST (PARENT)  
bool deleteDokterFirst(ListDokter& LD);
bool deleteDokterLast(ListDokter& LD);
bool deletePasienFirst(ListPasien& LP);
bool deletePasienLast(ListPasien& LP);

//  cari (PARENT & CHILD) 
Dokter* findDokter(ListDokter LD, const string& id);
Pasien* findPasien(ListPasien LP, const string& id);

// cari child (pasien) 
Relasi* findRelasiOnDokter(Dokter* d, Pasien* p);


// tambah relasi dokter->pasien 
bool addRelasi(ListDokter LD, Dokter* d, Pasien* p);

// hapus relasi dokter->pasien
bool deleteRelasi(Dokter* d, Pasien* p);

// hitung jumlah pasien (child) pada dokter
int countPasienOnDokter(Dokter* d);

// hitung jumlah dokter yang menangani pasien
int countDokterForPasien(ListDokter LD, Pasien* p);

// DELETE BY ID (PARENT + RELASINYA)  
bool deleteDokterById(ListDokter& LD, const string& id);
bool deletePasienById(ListDokter& LD, ListPasien& LP, const string& id); // perlu LD untuk bersihkan relasi

// menampilkan
void showAllDokter(ListDokter LD);
void showAllPasien(ListPasien LP);

// semua pasien dan dokter-dokternya 
void showAllPasienBesertaDokter(ListDokter LD, ListPasien LP);

// pasien yang ditangani dokter tertentu
void showPasienByDokter(Dokter* d);

// dokter yang menangani pasien tertentu 
void showDokterByPasien(ListDokter LD, Pasien* p);

// dokter tidak sibuk & paling sibuk
void showDokterTidakSibukDanPalingSibuk(ListDokter LD);

#endif
