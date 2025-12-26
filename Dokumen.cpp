#include "dokumen.h"

//    CREATE LIST
   
void createList(ListDokumen &L) { L.first = NULL; }
void createList(ListKategori &L) { L.first = NULL; }
void createList(ListRelasi &L) { L.first = NULL; }

//    INSERT
  
void insertDokumen(ListDokumen &L, Dokumen D) {
    elmDokumen *P = new elmDokumen{D, NULL};
    if (L.first == NULL) L.first = P;
    else {
        elmDokumen *Q = L.first;
        while (Q->next) Q = Q->next;
        Q->next = P;
    }
}

void insertKategori(ListKategori &L, Kategori K) {
    elmKategori *P = new elmKategori{K, L.first};
    L.first = P;
}

//    FIND
  
elmDokumen* findDokumen(ListDokumen L, int id) {
    elmDokumen *P = L.first;
    while (P && P->info.id != id) P = P->next;
    return P;
}

elmKategori* findKategori(ListKategori L, int id) {
    elmKategori *P = L.first;
    while (P && P->info.id != id) P = P->next;
    return P;
}

//    RELASI
  
void connect(ListRelasi &L, elmDokumen *D, elmKategori *K) {
    elmRelasi *R = new elmRelasi;
    R->info.doc = &D->info;
    R->info.kat = &K->info;
    R->next = L.first;
    L.first = R;
}

//    DELETE
  
void deleteRelasiByDokumen(ListRelasi &L, int idDok) {
    elmRelasi *P = L.first, *Q = NULL;
    while (P) {
        if (P->info.doc->id == idDok) {
            if (Q == NULL) L.first = P->next;
            else Q->next = P->next;
            delete P;
            P = (Q == NULL) ? L.first : Q->next;
        } else {
            Q = P;
            P = P->next;
        }
    }
}

void deleteRelasiByKategori(ListRelasi &L, int idKat) {
    elmRelasi *P = L.first, *Q = NULL;
    while (P) {
        if (P->info.kat->id == idKat) {
            if (Q == NULL) L.first = P->next;
            else Q->next = P->next;
            delete P;
            P = (Q == NULL) ? L.first : Q->next;
        } else {
            Q = P;
            P = P->next;
        }
    }
}

void deleteDokumen(ListDokumen &LD, ListRelasi &LR, int id) {
    deleteRelasiByDokumen(LR, id);
    elmDokumen *P = LD.first, *Q = NULL;
    while (P && P->info.id != id) {
        Q = P; P = P->next;
    }
    if (P) {
        if (Q == NULL) LD.first = P->next;
        else Q->next = P->next;
        delete P;
    }
}

void deleteKategori(ListKategori &LK, ListRelasi &LR, int id) {
    deleteRelasiByKategori(LR, id);
    elmKategori *P = LK.first, *Q = NULL;
    while (P && P->info.id != id) {
        Q = P; P = P->next;
    }
    if (P) {
        if (Q == NULL) LK.first = P->next;
        else Q->next = P->next;
        delete P;
    }
}

//    DISPLAY
   
void showAll(ListDokumen LD, ListRelasi LR) {
    elmDokumen *D = LD.first;
    while (D) {
        cout << "Dokumen: " << D->info.judul << endl;
        elmRelasi *R = LR.first;
        while (R) {
            if (R->info.doc->id == D->info.id)
                cout << "  - " << R->info.kat->nama << endl;
            R = R->next;
        }
        cout << endl;
        D = D->next;
    }
}

void showDokumenByKategori(ListRelasi LR, int idKat) {
    elmRelasi *R = LR.first;
    while (R) {
        if (R->info.kat->id == idKat)
            cout << R->info.doc->judul << endl;
        R = R->next;
    }
}

void showKategoriByDokumen(ListRelasi LR, int idDok) {
    elmRelasi *R = LR.first;
    while (R) {
        if (R->info.doc->id == idDok)
            cout << R->info.kat->nama << endl;
        R = R->next;
    }
}

//    MOST & LEAST
   
int countKategori(ListRelasi LR, int idDok) {
    int c = 0;
    elmRelasi *R = LR.first;
    while (R) {
        if (R->info.doc->id == idDok) c++;
        R = R->next;
    }
    return c;
}

void showMostLeast(ListDokumen LD, ListRelasi LR) {
    elmDokumen *P = LD.first;
    int maxC = -1, minC = 999;
    string maxD, minD;

    while (P) {
        int c = countKategori(LR, P->info.id);
        if (c > maxC) { maxC = c; maxD = P->info.judul; }
        if (c < minC) { minC = c; minD = P->info.judul; }
        P = P->next;
    }

    cout << "Kategori terbanyak : " << maxD << endl;
    cout << "Kategori tersedikit: " << minD << endl;
}