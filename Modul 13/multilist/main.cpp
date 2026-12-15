#include "multilist.h"

int main() {
    listinduk L;
    CreateList(L);

    cout << "=== INSERT INDUK ===" << endl;
    address P1 = alokasi(10);
    address P2 = alokasi(30);
    address P3 = alokasi(20);
    address P4 = alokasi(40);

    insertFirst(L, P1);
    insertLast(L, P2);
    insertAfter(L, P3, P1);
    insertLast(L, P4);
    printInfo(L);
    cout << "Jumlah Induk: " << nbList(L) << endl << endl;

    cout << "=== INSERT ANAK ===" << endl;
    address induk10 = findElm(L, 10);
    if (induk10 != Nil) {
        address_anak A1 = alokasiAnak(101);
        address_anak A2 = alokasiAnak(103);
        address_anak A3 = alokasiAnak(102);
        insertFirstAnak(induk10->lanak, A1);
        insertLastAnak(induk10->lanak, A2);
        insertAfterAnak(induk10->lanak, A3, A1);
    }

    address induk20 = findElm(L, 20);
    if (induk20 != Nil) {
        insertLastAnak(induk20->lanak, alokasiAnak(201));
        insertLastAnak(induk20->lanak, alokasiAnak(202));
    }

    address induk30 = findElm(L, 30);
    if (induk30 != Nil) {
        insertFirstAnak(induk30->lanak, alokasiAnak(301));
    }

    printInfo(L);
    cout << "Jumlah Anak Induk 10: " << nbListAnak(induk10->lanak) << endl << endl;

    cout << "=== CEK PENCARIAN ===" << endl;
    cout << "fFindElm(P3): " << (fFindElm(L, P3) ? "Ditemukan" : "Tidak ditemukan") << endl;
    address beforeP3 = findBefore(L, P3);
    if (beforeP3 != Nil) {
        cout << "Elemen sebelum Induk 20: " << beforeP3->info << endl;
    }
    address_anak anak102 = findElm(induk10->lanak, 102);
    cout << "fFindElmanak(102): " << (fFindElmanak(induk10->lanak, anak102) ? "Ditemukan" : "Tidak ditemukan") << endl;
    address_anak before102 = findBeforeAnak(induk10->lanak, 102, anak102);
    if (before102 != Nil) {
        cout << "Elemen sebelum Anak 102: " << before102->info << endl;
    }
    cout << endl;

    cout << "=== DELETE ANAK ===" << endl;
    delPAnak(induk10->lanak, 102);
    address_anak hapusAnak;
    delFirstAnak(induk20->lanak, hapusAnak);
    if (hapusAnak != Nil) {
        dealokasiAnak(hapusAnak);
    }
    printInfo(L);
    cout << endl;

    cout << "=== DELETE INDUK (delP 20 & delLast) ===" << endl;
    delP(L, 20);
    address hapusInduk;
    delLast(L, hapusInduk);
    if (hapusInduk != Nil) {
        dealokasi(hapusInduk);
    }
    printInfo(L);
    cout << "Jumlah Induk sekarang: " << nbList(L) << endl << endl;

    cout << "=== DELETE ALL ===" << endl;
    delAll(L);
    printInfo(L);

    return 0;
}
