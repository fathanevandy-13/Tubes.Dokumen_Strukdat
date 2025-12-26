#ifndef DOKUMEN_H
#define DOKUMEN_H

#include <iostream>
using namespace std;

// Struct Data

struct Dokumen {
    int id;
    string judul;
    string penulis;
};

struct Kategori {
    int id;
    string nama;
};

struct Relasi {
    Dokumen *doc;
    Kategori *kat;
};

//    STRUCT NODE

struct elmDokumen {
    Dokumen info;
    elmDokumen *next;
};

struct elmKategori {
    Kategori info;
    elmKategori *next;
};

struct elmRelasi {
    Relasi info;
    elmRelasi *next;
};

//    STRUCT LIST
  
struct ListDokumen { elmDokumen *first; };
struct ListKategori { elmKategori *first; };
struct ListRelasi  { elmRelasi *first; };

//    PROTOTYPE FUNCTION
 
void createList(ListDokumen &L);
void createList(ListKategori &L);
void createList(ListRelasi &L);

void insertDokumen(ListDokumen &L, Dokumen D);
void insertKategori(ListKategori &L, Kategori K);

elmDokumen* findDokumen(ListDokumen L, int id);
elmKategori* findKategori(ListKategori L, int id);

void connect(ListRelasi &L, elmDokumen *D, elmKategori *K);

void deleteRelasiByDokumen(ListRelasi &L, int idDok);
void deleteRelasiByKategori(ListRelasi &L, int idKat);

void deleteDokumen(ListDokumen &LD, ListRelasi &LR, int id);
void deleteKategori(ListKategori &LK, ListRelasi &LR, int id);

void showAll(ListDokumen LD, ListRelasi LR);
void showDokumenByKategori(ListRelasi LR, int idKat);
void showKategoriByDokumen(ListRelasi LR, int idDok);

int countKategori(ListRelasi LR, int idDok);
void showMostLeast(ListDokumen LD, ListRelasi LR);

#endif