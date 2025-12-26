#include "dokumen.h"

int main() {
    ListDokumen LD;
    ListKategori LK;
    ListRelasi LR;

    createList(LD);
    createList(LK);
    createList(LR);

    int menu;
    do {
        cout << "\n===== MENU DATA DOKUMEN =====\n";
        cout << "1. Tambah Dokumen\n";
        cout << "2. Tambah Kategori\n";
        cout << "3. Hubungkan Dokumen-Kategori\n";
        cout << "4. Hapus Dokumen\n";
        cout << "5. Hapus Kategori\n";
        cout << "6. Tampilkan Semua Data\n";
        cout << "7. Dokumen berdasarkan Kategori\n";
        cout << "8. Kategori dari Dokumen\n";
        cout << "9. Dokumen kategori terbanyak & tersedikit\n";
        cout << "0. Keluar\nPilih: ";
        cin >> menu;

        if (menu == 1) {
            Dokumen D;
            cout << "ID: "; cin >> D.id;
            cin.ignore();
            cout << "Judul: "; getline(cin, D.judul);
            cout << "Penulis: "; getline(cin, D.penulis);
            insertDokumen(LD, D);
        }
        else if (menu == 2) {
            Kategori K;
            cout << "ID: "; cin >> K.id;
            cin.ignore();
            cout << "Nama: "; getline(cin, K.nama);
            insertKategori(LK, K);
        }
        else if (menu == 3) {
            int d, k;
            cout << "ID Dokumen: "; cin >> d;
            cout << "ID Kategori: "; cin >> k;
            elmDokumen *D = findDokumen(LD, d);
            elmKategori *K = findKategori(LK, k);
            if (D && K) connect(LR, D, K);
        }
        else if (menu == 4) {
            int id;
            cout << "ID Dokumen: "; cin >> id;
            deleteDokumen(LD, LR, id);
        }
        else if (menu == 5) {
            int id;
            cout << "ID Kategori: "; cin >> id;
            deleteKategori(LK, LR, id);
        }
        else if (menu == 6) showAll(LD, LR);
        else if (menu == 7) {
            int id;
            cout << "ID Kategori: "; cin >> id;
            showDokumenByKategori(LR, id);
        }
        else if (menu == 8) {
            int id;
            cout << "ID Dokumen: "; cin >> id;
            showKategoriByDokumen(LR, id);
        }
        else if (menu == 9) showMostLeast(LD, LR);

    } while (menu != 0);

    return 0;
}