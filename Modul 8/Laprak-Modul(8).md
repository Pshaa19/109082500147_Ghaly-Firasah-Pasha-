# <h1 align="center">Laporan Praktikum Modul 8 - QUEUE</h1>
<p align="center">Ghaly Firasah Pasha - 109082500147</p>

## Dasar Teori
Queue atau antrean adalah salah satu bentuk struktur data linier yang menerapkan prinsip operasi First In First Out (FIFO), di mana elemen yang pertama kali masuk ke dalam antrean merupakan elemen pertama yang akan dilayani atau dikeluarkan terlebih dahulu [1]. Berbeda dengan stack yang hanya menggunakan satu ujung akses, struktur data queue memiliki dua ujung akses terpisah, yaitu bagian depan yang disebut Head (front) untuk proses penghapusan atau pengambilan data, dan bagian belakang yang disebut Tail (rear) untuk proses penyisipan atau penambahan data baru [2]. Dalam bahasa pemrograman C++, Abstract Data Type (ADT) Queue dapat diimplementasikan menggunakan dua jenis representasi fisik, yakni representasi dinamis menggunakan pointer (Singly Linked List maupun Doubly Linked List) dan representasi statis menggunakan tabel atau array berindeks [3]. Sebagaimana standar pemrograman modular pada ADT, spesifikasi tipe data serta prototipe fungsi disimpan pada file header (*.h), sedangkan realisasi algoritmanya dituliskan pada file implementasi (*.c atau *.cpp) [2].

### A. Konsep Dasar dan Representasi Struktur Data Queue (Pointer dan Tabel)<br/>
Perbedaan mendasar antara representasi pointer dan representasi tabel pada struktur data queue terletak pada mekanisme manajemen memori serta batasan kapasitas jumlah elemen antreannya [4].

#### 1. Prinsip First In First Out (FIFO) serta Penunjuk Head dan Tail
Prinsip First In First Out (FIFO) menganalogikan mekanisme antrean di dunia nyata, seperti antrean loket tiket, di mana elemen yang masuk lebih awal selalu diproses dan keluar lebih dahulu dibandingkan elemen yang datang belakangan [1]. Untuk menjaga keteraturan antrean tersebut, ADT Queue menggunakan dua komponen penunjuk utama, yaitu Head yang menunjuk posisi elemen terdepan dan Tail yang menunjuk posisi elemen paling belakang [4]. Pada kondisi antrean baru diinisialisasi melalui prosedur CreateQueue(Q), penunjuk Head dan Tail diatur ke kondisi kosong (Nil pada representasi pointer, atau indeks 0 / -1 pada representasi array C++) sehingga fungsi pengecekan isEmpty(Q) mengembalikan nilai benar [5].

#### 2. Representasi Queue Menggunakan Pointer (Linked List)
Pada representasi berbasis pointer, setiap simpul antrean (elmQueue) tersusun atas medan informasi (info) bertipe infotype dan pointer penerus (next) bertipe address, sementara struktur queue menampung pointer head dan tail [3]. Kelebihan utama representasi ini adalah sifat alokasi memorinya yang dinamis menggunakan fungsi alokasi(X) dan dealokasi(P), sehingga kapasitas antrean bersifat tidak terbatas selama memori sistem masih tersedia [4]. Operasi penyisipan (Insert/Enqueue) dilakukan dengan menambahkan simpul baru pada ujung Q.tail dan memajukan penunjuk Q.tail ke simpul tersebut, sedangkan operasi pengambilan (Delete/Dequeue) melepas simpul terdepan yang ditunjuk oleh Q.head lalu menggeser Q.head ke simpul berikutnya [1].

#### 3. Representasi Queue Menggunakan Tabel (Array) dan Tiga Alternatif Mekanisme
Pada representasi tabel, struktur Queue menyimpan elemen di dalam larik statis berkapasitas tetap (misalnya info[5]) dengan indeks head dan tail bertipe integer [5]. Karena kapasitasnya terbatas tanpa manajemen memori dinamis, program wajib memeriksa kondisi penuh melalui fungsi isFullQueue(Q) sebelum menyisipkan data [2]. Dalam pengelolaannya pada array, terdapat tiga alternatif mekanisme queue [4]:
* **Alternatif 1 (Head Diam, Tail Bergerak)**: Posisi Head selalu tetap di indeks awal selama antrean tidak kosong, sehingga setiap kali terjadi penghapusan (dequeue), seluruh elemen di belakang Head harus digeser maju satu langkah dan Tail mundur satu indeks.
* **Alternatif 2 (Head Bergerak, Tail Bergerak)**: Saat penghapusan terjadi, elemen tidak perlu digeser melainkan indeks Head yang bergerak maju; namun jika Tail sudah mencapai batas maksimum indeks padahal masih ada ruang kosong di depan Head (penuh semu), barulah dilakukan pergeseran elemen ke awal tabel.
* **Alternatif 3 (Head dan Tail Berputar / Circular Buffer)**: Indeks Head dan Tail bergerak memutar mengelilingi batas indeks array dari awal sampai akhir lalu kembali ke indeks awal menggunakan operasi modulo, sehingga tidak pernah memerlukan pergeseran elemen sama sekali.

### B. Operasi-Operasi Primitif pada ADT Queue<br/>
Operasi primitif pada ADT Queue berfokus pada pengelolaan antrean secara aman pada posisi Head dan Tail serta penelusuran elemen di dalamnya [2].

#### 1. Operasi Penyisipan Elemen (Enqueue / Insert)
Enqueue merupakan operasi primitif untuk menambahkan elemen baru ke bagian paling belakang antrean (Tail) [1]. Jika antrean berada dalam kondisi kosong (isEmptyQueue(Q)), penyisipan elemen pertama akan mengatur indeks Head dan Tail secara bersamaan ke posisi awal (misalnya indeks 0 pada array C++) [5]. Apabila antrean sudah berisi dan belum penuh (isFullQueue(Q) bernilai false), pada Alternatif 1 dan 2 nilai Tail dinaikkan satu tingkat (Tail = Tail + 1), sedangkan pada Alternatif 3 posisi Tail dihitung secara melingkar menggunakan (Tail + 1) % MaxEl sebelum menempatkan data baru ke Q.info[Q.tail] [3].

#### 2. Operasi Pengambilan Elemen (Dequeue / Delete)
Dequeue merupakan operasi primitif untuk mengambil sekaligus mengeluarkan elemen yang berada di posisi paling depan antrean (Head) [4]. Sebelum pengambilan dilakukan, program harus memastikan antrean tidak kosong; jika antrean hanya memiliki satu elemen (Q.head == Q.tail), setelah nilainya diambil maka antrean dikembalikan ke kondisi kosong (CreateQueue(Q)) [5]. Apabila masih tersisa elemen lain, pada Alternatif 1 seluruh elemen dari indeks Head + 1 hingga Tail digeser ke kiri satu posisi diikuti Tail = Tail - 1, pada Alternatif 2 indeks Head dimajukan (Head = Head + 1), sedangkan pada Alternatif 3 indeks Head dimajukan secara melingkar menggunakan (Head + 1) % MaxEl [1].

#### 3. Operasi Pendukung dan Penelusuran Antrean (isEmpty, isFull, & printInfo)
Selain kedua operasi utama di atas, ADT Queue dilengkapi fungsi isEmptyQueue(Q) untuk mendeteksi antrean kosong (biasanya ditandai dengan Q.head == -1 && Q.tail == -1 pada array indeks 0) serta fungsi isFullQueue(Q) untuk mencegah terjadinya queue overflow saat antrean mencapai kapasitas maksimum [3]. Untuk memantau status antrean setelah setiap operasi enqueue maupun dequeue, prosedur printInfo(Q) menelusuri seluruh elemen aktif dari posisi Head hingga Tail sesuai arah antrean (termasuk pola melingkar pada Alternatif 3) dan menampilkannya ke layar bersama nilai indeks Head dan Tail saat ini [5].

## Guided 

### 1. Queue

```C++
//header
#ifndef QUEUE_H_INCLUDE
#define QUEUE_H_INCLUDE

#include <iostream>
using namespace std;

#define Nil NULL

typedef bool boolean;
typedef int infotype;
typedef struct elmQ *address;

struct elmQ{
   infotype info;
   address next;
};

struct queue {
   address head, tail;
};

boolean isEmpty(queue Q);
void CreateQueue(queue &Q);
address alokasi(infotype X);
void dealokasi(address P);
address findElm(queue Q, infotype X);
boolean fFindElm(queue Q, address P);
void insert(queue &Q, address P);
void deleteQueue(queue &Q, address &P);
void printInfo(queue Q);
int nbList(queue Q);
void delAll(queue &Q);

#endif

//body
#include "queue.h"

boolean isEmpty(queue Q) {
    return (Q.head == Nil);
}

void CreateQueue(queue &Q) {
    Q.head = Nil;
    Q.tail = Nil;
}

address alokasi(infotype X) {
    address P = new (nothrow) elmQ;
    if (P != Nil) {
        P->info = X;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address P) {
    delete P;
}

address findElm(queue Q, infotype X) {
    address P = Q.head;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(queue Q, address P) {
    address R = Q.head;
    while (R != Nil) {
        if (R == P) {
            return true;
        }
        R = R->next;
    }
    return false;
}

void insert(queue &Q, address P) { //enqueue
    if (isEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        (Q.tail)->next = P;
        Q.tail = P;
    }
}

void deleteQueue(queue &Q, address &P) { //dequeue
    P = Q.head;
    if (Q.head == Q.tail) {
        Q.head = Nil;
        Q.tail = Nil;
    } else {
        Q.head = P->next;
    }
    P->next = Nil;
}

void printInfo(queue Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong" << endl;
    } else {
        address P = Q.head;
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }
        cout << endl;
    }
}

int nbList(queue Q) {
    int jumlah = 0;
    address P = Q.head;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(queue &Q) {
    address P;
    while (!isEmpty(Q)) {
        deleteQueue(Q, P);
        dealokasi(P);
    }
}

//main
#include <iostream>
#include "queue.h"
using namespace std;

int main() {
    queue Q;
    address P; 

    CreateQueue(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;
    printInfo(Q);

    insert(Q, alokasi(5));
    insert(Q, alokasi(2));
    insert(Q, alokasi(7));
    cout << "Setelah insert 5, 2, 7" << endl;
    printInfo(Q);
    cout << "nbList  : " << nbList(Q) << endl;

    P = findElm(Q, 2);
    if (P != Nil) {
        cout << "findElm(2) ketemu, info = " << P->info << endl;
        cout << "fFindElm : " << fFindElm(Q, P) << endl;
    }
    if (findElm(Q, 9) == Nil) {
        cout << "findElm(9) tidak ketemu" << endl;
    }

    deleteQueue(Q, P);
    cout << "Setelah delete, elemen yang keluar = " << P->info << endl;
    dealokasi(P);
    printInfo(Q);

    delAll(Q);
    cout << "Setelah delAll" << endl;
    printInfo(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;

    return 0;
}

```
Program di atas mengimplementasikan Abstract Data Type (ADT) Queue dengan representasi fisik linked list (pointer) yang dipisahkan ke dalam file header (queue.h) untuk deklarasi struktur simpul elmQ, struktur queue (head dan tail), serta prototipe fungsi, dan file body untuk realisasi algoritmanya. File implementasi menyediakan operasi pengecekan antrean kosong (isEmpty), inisialisasi antrean (CreateQueue), manajemen memori dinamis (alokasi dan dealokasi), pencarian elemen berdasarkan nilai maupun alamat (findElm dan fFindElm), penambahan elemen di bagian tail (insert), pengeluaran elemen dari bagian head (deleteQueue), serta penelusuran, perhitungan jumlah elemen, dan penghapusan seluruh antrean (printInfo, nbList, dan delAll). Pada fungsi main(), program menguji seluruh operasi tersebut secara berurutan mulai dari menyisipkan elemen 5, 2, dan 7, menghitung jumlah elemen, mencari elemen bernilai 2 dan 9, mengeluarkan elemen terdepan (5) sesuai prinsip FIFO disertai dealokasi memori, hingga mengosongkan seluruh antrean menggunakan prosedur delAll.

### 2. Queue array

```C++
//header
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

struct queue {
    string nama[MAKSIMAL];
    int head;
    int tail;
};

bool isFull(queue Q);
bool isEmpty(queue Q);
void CreateQueue(queue &Q);
void enQueue(queue &Q, string nama);
void deQueue(queue &Q);
void viewQueue(queue Q);

#endif

//body
#include "queue-array.h"
#include <iostream>

using namespace std;

// NOTE : 
// Implementasi 1 = head diam, tail bergerak (Queue Linear Statis, kerana head nya tetap diam)
// Implementasi 2 = head bergerak, tail bergerak (Queue Linear Dinamis, karena head & tail nya sama-sama bergerak)
// Implementasi 3 = head dan tail berputar (Queue Circular, karena jika udh mentok tapi masih ada space, diputar sehingga tail bisa ada didepan head)

bool isEmpty(queue Q){
    if(Q.head == -1 && Q.tail == -1){
        return true;
    } else {
        return false;
    }
}

//isFull implmenetasi 1
bool isFull(queue Q){
    if(Q.tail == MAKSIMAL - 1){
        return true;
    } else {
        return false;
    }
}

// //isFull implementasi 2
// bool isFull(queue Q){
//     if(Q.head == 0 && Q.tail == MAKSIMAL - 1){
//         return true;
//     } else {
//         return false;
//     }
// }

// //isFull implementasi 3
// bool isFull(queue Q){
//     if((Q.tail + 1) % MAKSIMAL == Q.head){
//         return true;
//     } else {
//         return false;
//     }
// }

void CreateQueue(queue &Q){ //terbentuk queue dengan head = -1 dan tail = -1 
    Q.head = -1;
    Q.tail = -1;
}
 

//enqueue implementasi 1
void enQueue(queue &Q, string nama){
    if(isFull(Q) == true){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmpty(Q) == true){
            Q.head = Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.nama[Q.tail] = nama;
        cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
    }
}

// //enQueue implementasi 2
// void enQueue(queue &Q, string nama){
//     if(isFull(Q) == true){
//         cout << "Queue sudah penuh!" << endl;
//     } else {
//         if(isEmpty(Q) == true){
//             Q.head = Q.tail = 0;
//         } else {
//             if(Q.tail == MAKSIMAL - 1){ // penuh semu, geser elemen ke kiri
//                 int selisih = Q.head;
//                 for(int i = Q.head; i <= Q.tail; i++){
//                     Q.nama[i - selisih] = Q.nama[i];
//                 }
//                 Q.tail = Q.tail - selisih;
//                 Q.head = 0;
//             }
//             Q.tail++;
//         }
//         Q.nama[Q.tail] = nama;
//         cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
//     }
// }

// //enQueue implementasi 3
// void enQueue(queue &Q, string nama){
//     if(isFull(Q) == true){
//         cout << "Queue sudah penuh!" << endl;
//     } else {
//         if(isEmpty(Q) == true){
//             Q.head = Q.tail = 0;
//         } else {
//             Q.tail = (Q.tail + 1) % MAKSIMAL; // bergerak melingkar
//         }
//         Q.nama[Q.tail] = nama;
//         cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
//     }
// }

//dequeue implementasi 1
void deQueue(queue &Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
        for(int i = 0; i < Q.tail; i++){
            Q.nama[i] =  Q.nama[i+1];
        }
        Q.tail--;
        if(Q.tail < 0){ //kalo semua isi queue nya udh dikeluarin, set head & tail ke -1
            Q.head = -1;
            Q.tail = -1;
        }
    }
}

// //dequeue implementasi 2
// void deQueue(queue &Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
//         Q.head++;
//         if(Q.head > Q.tail){ //kalo elemennya udh abis (head akan lebih 1 dari tail), maka reset ulang head & tail ke -1
//             Q.head = -1;
//             Q.tail = -1;
//         }
//     }
// }

// //deQueue implementasi 3
// void deQueue(queue &Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
//         if(Q.head == Q.tail){ //kalo elemennya tinggal 1, langsungkan saja head & tail nya reset ke -1
//             Q.head = -1;
//             Q.tail = -1;
//         } else {
//             Q.head = (Q.head + 1) % MAKSIMAL; // bergerak melingkar
//         }
//     }
// }

//viewQueue implementasi 1 & 2
void viewQueue(queue Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        for(int i = Q.head; i <= Q.tail; i++){
            cout << i -  Q.head + 1 << ". " << Q.nama[i] << endl;
        }
    }
    cout << endl;
}

// //viewQueue implementasi 3
// void viewQueue(queue Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         int i = Q.head;
//         int count = 1;
//         while(true){
//             cout << count << ". " << Q.nama[i] << endl;
//             if(i == Q.tail){
//                 break;
//             }
//             i = (i + 1) % MAKSIMAL;
//             count++;
//         }   
//     }
// }

//main
#include "queue-array.h"
#include <iostream>

using namespace std;

int main(){
    queue Q;

    CreateQueue(Q);
    enQueue(Q, "Dimas");
    enQueue(Q, "Arvin");
    enQueue(Q, "Rizal");
    enQueue(Q, "Hafizh");
    enQueue(Q, "Fathur");
    enQueue(Q, "Daffa");
    cout << endl;

    cout << "--- Isi Queue Setelah enQueue ---" << endl;
    viewQueue(Q);
    cout << endl;

    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    // deQueue(Q);
    // deQueue(Q);
    cout << endl;

    cout << "--- Isi Queue Setelah deQueue ---" << endl;
    viewQueue(Q);

    return 0;
}

```
Program di atas mengimplementasikan Abstract Data Type (ADT) Queue menggunakan representasi array statis berkapasitas 5 elemen bertipe string yang dipisahkan ke dalam file header (queue-array.h) untuk deklarasi struktur queue beserta prototipe fungsi, dan file body untuk realisasi algoritmanya. File implementasi tersebut berfokus pada mekanisme Implementasi 1 (head diam, tail bergerak)—lengkap dengan opsi Implementasi 2 (head dan tail bergerak) serta Implementasi 3 (circular) di dalam komentar—di mana operasi enQueue menambahkan nama pada indeks tail, operasi deQueue menggeser seluruh elemen ke kiri setelah elemen terdepan dihapus, dan viewQueue menampilkan daftar isi antrean secara berurutan. Pada fungsi main(), program menguji antrean dengan memasukkan enam nama (sehingga nama keenam "Daffa" ditolak karena antrean sudah penuh), menampilkan isi antrean awal, mengeluarkan empat data terdepan sesuai prinsip FIFO melalui deQueue, lalu menampilkan sisa elemen yang masih berada di dalam antrean.

## Unguided 

### 1. Buatlah ADT Queue menggunakan ARRAY sebagai berikut di dalam file “queue.h”. Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 1 (head diam, tail bergerak).

```C++
//header
#ifndef QUEUE1_H
#define QUEUE1_H

#include <iostream>
using namespace std;

typedef int infotype;

struct Queue {
    infotype info[5];
    int head;
    int tail;
};

void CreateQueue(Queue &Q);
void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif

//body
#include "queue1.h"

void CreateQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

void createQueue(Queue &Q) {
    CreateQueue(Q);
}

bool isEmptyQueue(Queue Q) {
    return (Q.head == -1 && Q.tail == -1);
}

bool isFullQueue(Queue Q) {
    return (Q.tail == 4);
}

void enqueue(Queue &Q, infotype x) {
    if (!isFullQueue(Q)) {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            Q.tail = Q.tail + 1;
        }
        Q.info[Q.tail] = x;
    } else {
        cout << "Queue penuh!" << endl;
    }
}

infotype dequeue(Queue &Q) {
    infotype x = 0;
    if (!isEmptyQueue(Q)) {
        x = Q.info[Q.head];
        if (Q.head == Q.tail) {
            CreateQueue(Q);
        } else {
            for (int i = Q.head; i < Q.tail; i++) {
                Q.info[i] = Q.info[i + 1];
            }
            Q.tail = Q.tail - 1;
        }
    }
    return x;
}

void printInfo(Queue Q) {
    if (isEmptyQueue(Q)) {
        cout << Q.head << " - " << Q.tail << " | empty queue";
    } else {
        cout << Q.head << " - " << Q.tail << "   | ";
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i] << " ";
        }
    }
    cout << endl;
}

//main
#include "queue1.h"

int main() {
    cout << "Hello world!" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << "H - T   | Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);

    return 0;
}

```
### Output Unguided 1 :

##### Output 
![Screenshot Output Unguided 1](https://github.com/Pshaa19/109082500147_Ghaly-Firasah-Pasha-/blob/main/Modul%208/output/Output%20Unguided%201.png)

Program di atas mengimplementasikan Abstract Data Type (ADT) Queue menggunakan representasi array berkapasitas 5 elemen dengan mekanisme Alternatif 1 (head diam, tail bergerak) yang dipisahkan ke dalam tiga file, yaitu queue1.h sebagai header, queue1.cpp sebagai body implementasi, dan main_queue1.cpp sebagai program utama. Pada mekanisme ini, posisi head selalu tetap berada di indeks 0 selama antrean tidak kosong, sehingga setiap kali operasi dequeue dijalankan, seluruh elemen di belakang head akan digeser maju satu posisi ke kiri dan nilai tail dimundurkan satu indeks. Pada fungsi main(), serangkaian operasi enqueue dan dequeue dieksekusi sesuai urutan pengujian sambil mencetak posisi indeks H - T beserta isi antrean pada setiap langkah melalui prosedur printInfo.

### 2. Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 2 (head bergerak, tail bergerak).

```C++
//header
#ifndef QUEUE2_H
#define QUEUE2_H

#include <iostream>
using namespace std;

typedef int infotype;

struct Queue {
    infotype info[5];
    int head;
    int tail;
};

void CreateQueue(Queue &Q);
void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif

//body
#include "queue2.h"

void CreateQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

void createQueue(Queue &Q) {
    CreateQueue(Q);
}

bool isEmptyQueue(Queue Q) {
    return (Q.head == -1 && Q.tail == -1);
}

bool isFullQueue(Queue Q) {
    return (Q.head == 0 && Q.tail == 4);
}

void enqueue(Queue &Q, infotype x) {
    if (!isFullQueue(Q)) {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            if (Q.tail == 4) {
                int j = 0;
                for (int i = Q.head; i <= Q.tail; i++) {
                    Q.info[j] = Q.info[i];
                    j++;
                }
                Q.tail = Q.tail - Q.head;
                Q.head = 0;
            }
            Q.tail = Q.tail + 1;
        }
        Q.info[Q.tail] = x;
    } else {
        cout << "Queue penuh!" << endl;
    }
}

infotype dequeue(Queue &Q) {
    infotype x = 0;
    if (!isEmptyQueue(Q)) {
        x = Q.info[Q.head];
        if (Q.head == Q.tail) {
            CreateQueue(Q);
        } else {
            Q.head = Q.head + 1;
        }
    }
    return x;
}

void printInfo(Queue Q) {
    if (isEmptyQueue(Q)) {
        cout << Q.head << " - " << Q.tail << " | empty queue";
    } else {
        cout << Q.head << " - " << Q.tail << "   | ";
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i] << " ";
        }
    }
    cout << endl;
}

//main
#include "queue2.h"

int main() {
    cout << "Hello world!" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << "H - T   | Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);

    return 0;
}

```
### Output Unguided 2 :

##### Output 
![Screenshot Output Unguided 2](https://github.com/Pshaa19/109082500147_Ghaly-Firasah-Pasha-/blob/main/Modul%208/output/Output%20Unguided%202.png)

Program di atas mengimplementasikan ADT Queue menggunakan representasi array dengan mekanisme Alternatif 2 (head bergerak, tail bergerak) yang dipisahkan ke dalam file queue2.h, queue2.cpp, dan main_queue2.cpp. Berbeda dengan Alternatif 1, operasi dequeue cukup memajukan indeks head satu langkah ke kanan (Q.head = Q.head + 1) tanpa menggeser elemen array, dan pergeseran seluruh elemen ke awal array hanya dilakukan pada fungsi enqueue apabila tail sudah mencapai indeks maksimum (4) dalam kondisi penuh semu (Q.head > 0). Pada fungsi main(), pengujian urutan operasi yang sama memperlihatkan perubahan posisi indeks head yang ikut bergeser maju setiap kali elemen terdepan dikeluarkan dari antrean.

### 3. Buatlah implementasi ADT Queue pada file “queue.cpp” dengan menerapkan mekanisme queue Alternatif 3 (head dan tail berputar).

```C++
//header
#ifndef QUEUE3_H
#define QUEUE3_H

#include <iostream>
using namespace std;

typedef int infotype;

struct Queue {
    infotype info[5];
    int head;
    int tail;
};

void CreateQueue(Queue &Q);
void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif

//body
#include "queue3.h"

void CreateQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

void createQueue(Queue &Q) {
    CreateQueue(Q);
}

bool isEmptyQueue(Queue Q) {
    return (Q.head == -1 && Q.tail == -1);
}

bool isFullQueue(Queue Q) {
    return ((Q.tail + 1) % 5 == Q.head);
}

void enqueue(Queue &Q, infotype x) {
    if (!isFullQueue(Q)) {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            Q.tail = (Q.tail + 1) % 5;
        }
        Q.info[Q.tail] = x;
    } else {
        cout << "Queue penuh!" << endl;
    }
}

infotype dequeue(Queue &Q) {
    infotype x = 0;
    if (!isEmptyQueue(Q)) {
        x = Q.info[Q.head];
        if (Q.head == Q.tail) {
            CreateQueue(Q);
        } else {
            Q.head = (Q.head + 1) % 5;
        }
    }
    return x;
}

void printInfo(Queue Q) {
    if (isEmptyQueue(Q)) {
        cout << Q.head << " - " << Q.tail << " | empty queue";
    } else {
        cout << Q.head << " - " << Q.tail << "   | ";
        int i = Q.head;
        while (true) {
            cout << Q.info[i] << " ";
            if (i == Q.tail) break;
            i = (i + 1) % 5;
        }
    }
    cout << endl;
}

//main
#include "queue3.h"

int main() {
    cout << "Hello world!" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << "H - T   | Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q);    printInfo(Q);
    dequeue(Q);    printInfo(Q);

    return 0;
}

```
### Output Unguided 3 :

##### Output 
![Screenshot Output Unguided 3](https://github.com/Pshaa19/109082500147_Ghaly-Firasah-Pasha-/blob/main/Modul%208/output/Output%20Unguided%203.png)

Program di atas mengimplementasikan ADT Queue menggunakan representasi array dengan mekanisme Alternatif 3 (head dan tail berputar / circular buffer) yang dipisahkan ke dalam file queue3.h, queue3.cpp, dan main_queue3.cpp. Pada mekanisme ini, pergerakan indeks tail saat enqueue maupun indeks head saat dequeue dihitung menggunakan operasi modulo kapasitas array (% 5) sehingga kedua penunjuk dapat berputar kembali ke indeks 0 tanpa pernah memerlukan pergeseran elemen, dengan kondisi penuh terdeteksi saat (Q.tail + 1) % 5 == Q.head. Pada fungsi main(), prosedur printInfo menelusuri antrean secara melingkar dari Q.head hingga Q.tail untuk menampilkan seluruh elemen aktif beserta perubahan posisi H - T secara akurat.

## Kesimpulan
Berdasarkan praktikum Modul 8 mengenai Queue, dapat disimpulkan bahwa queue (antrean) merupakan struktur data linier yang beroperasi dengan prinsip First In First Out (FIFO), di mana penyisipan elemen baru (enqueue) selalu dilakukan di bagian belakang (tail) sedangkan pengambilan elemen (dequeue) selalu dilakukan di bagian depan (head). Implementasi Abstract Data Type (ADT) Queue dapat dilakukan menggunakan dua representasi fisik, yakni representasi pointer (linked list) dengan kapasitas dinamis yang dikelola melalui alokasi dan dealokasi, serta representasi array dengan kapasitas terbatas yang wajib dilengkapi pengecekan kondisi kosong (isEmpty) dan penuh (isFull). Pada representasi array, penerapan tiga alternatif mekanisme menunjukkan perbedaan efisiensi yang jelas, di mana Alternatif 1 (head diam) memerlukan pergeseran elemen di setiap dequeue, Alternatif 2 (head dan tail bergerak) hanya menggeser elemen saat terjadi penuh semu, dan Alternatif 3 (circular buffer) memanfaatkan operasi modulo agar head dan tail bergerak melingkar tanpa perlu pergeseran elemen. Secara keseluruhan, pemisahan kode program ke dalam file header (*.h), file body (*.cpp), dan file program utama (main.cpp) mempermudah pengelolaan, pengujian, serta pemeliharaan berbagai variasi mekanisme antrean secara terstruktur.

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSITAS ISLAM NEGERI SUMATERA UTARA MEDAN.
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>[3] Pratama, A., dkk. (2024). "Penggunaan Struktur Data Stack dalam Pemrograman C++ dengan Pendekatan Array dan Linked List". Jurnal Pendidikan Teknologi Informasi (JUTECH), 5(2), 484–499. Diakses melalui https://jurnal.stkippersada.ac.id/jurnal/index.php/jutech/article/view/4263.
<br>[4] Rosadi, D., dkk. (2020). "Penerapan Stack dan Queue pada Array dan Linked List dalam Java". Jurnal Infokom (Informatika & Komputer), 8(1), 18–24. Diakses melalui https://journal.piksi.ac.id/index.php/INFOKOM/article/view/160.
<br>[5] Musridho, R. (2024). "Diktat Struktur Data". Bangkinang: Universitas Pahlawan Tuanku Tambusai. Diakses melalui https://repository.universitaspahlawan.ac.id/1887/1/%282024%29%20Musridho%20-%20Diktat%20Struktur%20Data.pdf.