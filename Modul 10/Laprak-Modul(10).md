# <h1 align="center">Laporan Praktikum Modul 10 - TREE (Bagian Pertama)</h1>
<p align="center">Ghaly Firasah Pasha - 109082500147</p>

## Dasar Teori

Struktur data *tree* (pohon) merupakan struktur data non-linier (*non-linear data structure*) yang merepresentasikan hubungan hierarkis antar-elemen, berbeda dengan struktur data linier seperti *array*, *linked list*, *stack*, maupun *queue* [1], [5]. Dalam implementasinya menggunakan bahasa C++, pengelolaan struktur data *tree* sangat erat kaitannya dengan konsep sub program rekursif, yaitu fungsi atau prosedur yang memanggil dirinya sendiri untuk menyelesaikan submasalah yang lebih kecil secara terstruktur [2], [3]. Salah satu pengembangan paling penting dari struktur ini adalah *Binary Search Tree* (BST), yang mengatur penempatan data berdasarkan perbandingan nilai sehingga proses pencarian, penyisipan, dan pengurutan data dapat berlangsung lebih efisien [4], [5].

### A. Konsep Rekursif dan Dasar Struktur Data Tree<br/>

Pemahaman mengenai fungsi rekursif menjadi fondasi utama sebelum membangun dan menelusuri struktur data *tree*, mengingat sifat cabang pohon yang berulang secara hierarkis [2], [3].

#### 1. Pengertian, Kriteria, dan Kekurangan Fungsi Rekursif
Sub program rekursif adalah fungsi atau prosedur yang memanggil dirinya sendiri selama kondisi pemanggilan masih terpenuhi, dan secara matematis berkaitan erat dengan konsep induksi matematika [2], [3]. Penggunaan sub program secara umum memberikan tiga manfaat utama, yaitu *readability* (mudah dibaca), *modularity* (terpecah menjadi modul-modul kecil), dan *reusability* (dapat digunakan kembali) [2]. Agar sebuah fungsi rekursif berjalan dengan benar dan tidak mengalami perulangan tanpa henti, harus dipenuhi dua kriteria wajib: adanya kondisi berhenti (*base case* atau *special condition*) serta adanya pemanggilan diri sendiri menuju kondisi berhenti tersebut, seperti pada perhitungan pangkat `pangkat(x, y)` dan faktorial `faktorial(a)` [2], [3]. Meskipun penulisan kode rekursif cenderung lebih ringkas untuk struktur data bercabang, pendekatan ini memiliki kekurangan berupa kebutuhan memori yang lebih besar untuk menyimpan *activation record* dan variabel lokal pada *system stack*, serta waktu eksekusi tambahan untuk mengelola setiap *activation record* tersebut [3].

#### 2. Pengertian, Karakteristik, dan Terminologi Tree
Secara formal, *tree* digambarkan sebagai graf tak berarah yang terhubung dan tidak mengandung sirkuit [1], [5]. Sebuah *tree* memiliki karakteristik khusus, yaitu dapat berupa pohon kosong (*empty tree*), memiliki tepat satu simpul tanpa pendahulu yang disebut akar (*root*), dan setiap simpul lainnya memiliki tepat satu pendahulu (*parent*) [1], [5]. Beberapa terminologi penting yang digunakan pada *tree* meliputi *parent* (induk) dan *child* (anak), *path* (lintasan yang menghubungkan simpul), *sibling* (simpul bersaudara yang memiliki *parent* yang sama), *degree* (derajat simpul berupa jumlah anak yang dimiliki, sedangkan derajat pohon adalah derajat maksimum dari seluruh simpul), *leaf* (daun, yaitu simpul berderajat 0 atau tanpa anak), *internal nodes* (simpul dalam yang memiliki anak), serta *height* atau *depth* (tinggi atau kedalaman pohon yang menunjukkan jumlah maksimum simpul pada suatu cabang) [1], [5].

#### 3. Jenis-Jenis Tree (Ordered Tree, Binary Tree, BST, AVL, dan Heap)
Berdasarkan aturan urutan dan jumlah anaknya, *tree* terbagi menjadi beberapa jenis utama, di antaranya *Ordered Tree* (pohon terurut di mana urutan anak dari kiri ke kanan diperhatikan) dan *Binary Tree* (pohon biner di mana setiap simpul maksimal memiliki dua anak, yaitu *left child* dan *right child*, dengan jumlah simpul maksimum pada level $r$ sebanyak $2^r$) [1], [5]. *Binary Tree* memiliki beberapa variasi khusus, antara lain *Complete Binary Tree* (dengan relasi indeks *left child* $2K$, *right child* $2(K+1)$, dan *parent* $\lfloor K/2 \rfloor$), *Extended Binary Tree* atau *2-tree* (setiap simpul memiliki tepat 0 atau 2 anak), *Binary Search Tree* (BST) yang mensyaratkan semua *left child* bernilai lebih kecil daripada *parent* dan semua *right child* bernilai lebih besar daripada *parent* maupun *left child*-nya, *AVL Tree* (BST seimbang dengan selisih tinggi subpohon kiri dan kanan maksimal 1), serta *Heap Tree* yang terbagi menjadi *Minimum Heap* dan *Maximum Heap* [1], [4], [5].

### B. Operasi dan Penelusuran (Traversal) pada Binary Search Tree (BST)<br/>

Pengelolaan data pada *Binary Search Tree* dilakukan melalui *Abstract Data Type* (ADT) berbasis pointer dinamis yang mendukung operasi manipulasi data sekaligus metode penelusuran simpul secara sistematis [2], [4], [5].

#### 1. Representasi ADT Binary Tree dan Operasi Insert, Update, serta Search
Dalam bahasa C++, representasi ADT *Binary Tree* umumnya didefinisikan menggunakan `struct Node` yang menyimpan data (`infotype info`) serta dua pointer penunjuk anak, yaitu `address left` dan `address right`, dengan tipe pohon `typedef address BinTree` [2], [5]. Operasi dasar yang dijalankan pada BST mencakup *Insert*, yakni menyisipkan data baru ke subpohon kiri (*left subtree*) jika nilainya lebih kecil dari simpul saat ini atau ke subpohon kanan (*right subtree*) jika lebih besar; *Update*, yang memperbarui nilai simpul dan melakukan regenerasi posisi apabila perubahan nilai melanggar aturan urutan BST; serta *Search*, yang melakukan pencarian biner secara rekursif mulai dari *root*—bergerak ke kiri jika nilai yang dicari lebih kecil, ke kanan jika lebih besar, dan berhenti saat data ditemukan atau pointer mencapai `NULL` dengan kompleksitas waktu rata-rata $O(\log n)$ [4], [5].

#### 2. Operasi Delete serta Pencarian Node Most-Left dan Most-Right
Penghapusan simpul (*Delete*) pada *Binary Search Tree* harus tetap menjaga sifat keterurutan pohon sehingga dibagi menjadi tiga kasus penanganan: menghapus simpul daun (*leaf*) secara langsung, menghapus simpul dengan satu anak dengan menghubungkan *parent* langsung ke anak tunggal tersebut, serta menghapus simpul dengan dua anak dengan menggantikan nilainya menggunakan nilai pengganti yang sesuai dari subpohonnya [4], [5]. Untuk mendukung pencarian nilai ekstrem maupun proses penggantian simpul saat penghapusan, digunakan operasi *Most-Left* guna menelusuri cabang kiri terdalam untuk memperoleh nilai terkecil, dan *Most-Right* guna menelusuri cabang kanan terdalam untuk memperoleh nilai terbesar pada suatu pohon atau subpohon [4], [5].

#### 3. Metode Penelusuran (Traversal): Pre-order, In-order, dan Post-order
Penelusuran (*traversal*) adalah proses mengunjungi seluruh simpul pada *Binary Tree* secara sistematis menggunakan algoritma rekursif [1], [3]. Terdapat tiga metode *traversal* utama berdasarkan urutan kunjungan terhadap akar ($R$), subpohon kiri ($T_1$), dan subpohon kanan ($T_2$):
1. **Pre-order ($R, T_1, T_2$)**: mengunjungi *root* terlebih dahulu, dilanjutkan menelusuri seluruh subpohon kiri, lalu subpohon kanan [1], [3].
2. **In-order ($T_1, R, T_2$)**: menelusuri seluruh subpohon kiri terlebih dahulu, kemudian mengunjungi *root*, dan terakhir menelusuri subpohon kanan; khusus pada BST, metode *In-order* menghasilkan keluaran data yang terurut dari nilai terkecil hingga terbesar (*ascending*) [3], [4].
3. **Post-order ($T_1, T_2, R$)**: menelusuri seluruh subpohon kiri, dilanjutkan subpohon kanan, dan terakhir mengunjungi *root* [1], [3].

## Guided 

### 1. Rekursif

```C++
//header
#ifndef REKRUSIF_H
#define REKRUSIF_H

int pangkat_2(int x);

#endif
//body
#include "rekrusif.h"

int pangkat_2(int x) {
    if (x == 0) {
        return 1;
    } 
    
    else {
        return 2 * pangkat_2(x - 1); 
    }
}
//main
#include <iostream>
#include "rekrusif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }

    return 0;
}
```
Program di atas mendemonstrasikan penerapan fungsi rekursif dalam bahasa C++ melalui dua contoh klasik, yaitu perhitungan perpangkatan pada fungsi pangkat(x, y) dan perhitungan faktorial pada fungsi faktorial(a). Masing-masing fungsi memenuhi dua kriteria wajib rekursif, yakni memiliki kondisi berhenti (base case) saat y == 0 atau a <= 1 yang mengembalikan nilai 1, serta melakukan pemanggilan dirinya sendiri dengan nilai parameter yang terus berkurang menuju kondisi berhenti tersebut. Pada fungsi main(), program menguji kedua fungsi dengan menghitung hasil dari 2 pangkat 4 dan 5 faktorial lalu menampilkan hasilnya ke layar.

### 2. Binary Tree

```C++
//header
#ifndef TREE_H
#define TREE_H

#include <iostream>
using namespace std;

#define Nil nullptr

typedef int infotype;

struct Node {
    infotype info;
    Node* left;
    Node* right;
};

typedef Node* address;
typedef address BinTree;

bool EmptyTree(BinTree T);
void CreateTree(BinTree &T);
address alokasi(infotype x);
void Dealokasi(address P);
address findElmBinTree(BinTree T, infotype x);
void InsertBinTree(BinTree &T, infotype x);
void PreOrder(BinTree T);
void InOrder(BinTree T);
void PostOrder(BinTree T);

#endif

//body
#include "tree.h"

bool EmptyTree(BinTree T) {
    return (T == Nil);
}

void CreateTree(BinTree &T) {
    T = Nil;
}

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void Dealokasi(address P) {
    delete P;
}

address findElmBinTree(BinTree T, infotype x) {
    if (T == Nil || T->info == x) {
        return T;
    } else if (x < T->info) {
        return findElmBinTree(T->left, x);
    } else {
        return findElmBinTree(T->right, x);
    }
}

void InsertBinTree(BinTree &T, infotype x) {
    if (T == Nil) {
        T = alokasi(x);
    } else if (x < T->info) {
        InsertBinTree(T->left, x);
    } else if (x > T->info) {
        InsertBinTree(T->right, x);
    }
}

void PreOrder(BinTree T) {
    if (T != Nil) {
        cout << T->info << " ";
        PreOrder(T->left);
        PreOrder(T->right);
    }
}

void InOrder(BinTree T) {
    if (T != Nil) {
        InOrder(T->left);
        cout << T->info << " ";
        InOrder(T->right);
    }
}

void PostOrder(BinTree T) {
    if (T != Nil) {
        PostOrder(T->left);
        PostOrder(T->right);
        cout << T->info << " ";
    }
}

//main
#include <iostream>
#include "tree.h"
using namespace std;

int main() {
    BinTree T;
    CreateTree(T);

    InsertBinTree(T, 5);
    InsertBinTree(T, 3);
    InsertBinTree(T, 7);
    InsertBinTree(T, 2);
    InsertBinTree(T, 4);

    cout << "PreOrder  : "; PreOrder(T); cout << endl;
    cout << "InOrder   : "; InOrder(T); cout << endl;
    cout << "PostOrder : "; PostOrder(T); cout << endl;

    if (findElmBinTree(T, 4) != Nil) {
        cout << "Elemen 4 ditemukan dalam tree." << endl;
    } else {
        cout << "Elemen 4 tidak ditemukan." << endl;
    }

    return 0;
}
```
Program di atas mengimplementasikan Abstract Data Type (ADT) Binary Tree berbasis pointer dinamis yang dipisahkan ke dalam file header (tree.h) untuk deklarasi struktur simpul Node serta prototipe fungsi, dan file body (tree.cpp) untuk realisasi algoritmanya. File implementasi menyediakan operasi pengecekan pohon kosong (EmptyTree), inisialisasi pohon (CreateTree), manajemen memori (alokasi dan Dealokasi), pencarian data secara rekursif (findElmBinTree), penyisipan simpul sesuai aturan Binary Search Tree (InsertBinTree), serta ketiga metode penelusuran utama yaitu PreOrder, InOrder, dan PostOrder. Pada fungsi main(), program menyisipkan sejumlah bilangan bulat ke dalam pohon, menampilkan seluruh isi pohon dengan tiga metode traversal berbeda, lalu menguji pencarian elemen tertentu menggunakan findElmBinTree.

## Unguided 

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list di dalam file “bstree.h”, buatlah implementasinya pada file “bstree.cpp”, dan cobalah hasil implementasi ADT pada file “main.cpp”.

```C++
//header
#ifndef BSTREE1_H
#define BSTREE1_H

#define Nil nullptr

typedef int infotype;

struct Node {
    infotype info;
    Node* left;
    Node* right;
};

typedef Node* address;

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
void InOrder(address root);

#endif

//body
#include <iostream>
#include "bstree1.h"

using namespace std;

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void InOrder(address root) {
    printInorder(root);
}

//main
#include <iostream>
#include "bstree1.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    InOrder(root);
    cout << endl;
    return 0;
}
```
### Output Unguided 1 :

##### Output 
![Screenshot Output Unguided 1](https://github.com/Pshaa19/109082500147_Ghaly-Firasah-Pasha-/blob/main/Modul%2010/output/Output%20Unguided%201.png)

Program di atas mengimplementasikan Abstract Data Type (ADT) Binary Search Tree berbasis linked list yang dipisahkan ke dalam tiga file, yaitu bstree1.h sebagai header, bstree1.cpp sebagai body implementasi, dan main.cpp sebagai program utama. Saat data dimasukkan secara berurutan (1, 2, 6, 4, 5, 3, 6, 7), fungsi insertNode menempatkan nilai lebih kecil ke subpohon kiri, nilai lebih besar ke subpohon kanan, serta mengabaikan nilai duplikat (6 yang kedua) agar setiap simpul di dalam pohon tetap unik. Penelusuran In-order melalui fungsi InOrder kemudian mengunjungi subpohon kiri, root, dan subpohon kanan secara rekursif sehingga menghasilkan keluaran terurut menaik 1 - 2 - 3 - 4 - 5 - 6 - 7 -. 

### 2. Buatlah fungsi untuk menghitung jumlah node dengan fungsi hitungJumlahNode(root), hitungTotalInfo(root, start), dan hitungKedalaman(root, start).

```C++
//header
#ifndef BSTREE2_H
#define BSTREE2_H

#define Nil nullptr

typedef int infotype;

struct Node {
    infotype info;
    Node* left;
    Node* right;
};

typedef Node* address;

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
void InOrder(address root);

int hitungJumlahNode(address root);
int hitungNode(address root);
int hitungTotalInfo(address root, int start);
int hitungTotal(address root);
int hitungKedalaman(address root, int start);

#endif

//body
#include <iostream>
#include "bstree2.h"

using namespace std;

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void InOrder(address root) {
    printInorder(root);
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungNode(address root) {
    return hitungJumlahNode(root);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int totalKiri = hitungTotalInfo(root->left, 0);
    int totalKanan = hitungTotalInfo(root->right, 0);
    return start + root->info + totalKiri + totalKanan;
}

int hitungTotal(address root) {
    return hitungTotalInfo(root, 0);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return (kiri > kanan) ? kiri : kanan;
}

//main
#include <iostream>
#include "bstree2.h"

using namespace std;

int main() {
    cout << "Hello world!" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    InOrder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungNode(root) << endl;
    cout << "total : " << hitungTotal(root) << endl;
    return 0;
}
```
### Output Unguided 2 :

##### Output 
![Screenshot Output Unguided 2](https://github.com/Pshaa19/109082500147_Ghaly-Firasah-Pasha-/blob/main/Modul%2010/output/Output%20Unguided%202.png)

Program di atas memperluas ADT Binary Search Tree dari Soal 1 dengan menambahkan tiga fungsi rekursif di dalam file bstree2.h dan bstree2.cpp, yaitu hitungJumlahNode (hitungNode), hitungTotalInfo (hitungTotal), dan hitungKedalaman. Fungsi hitungJumlahNode menghitung seluruh simpul aktif yang terbentuk di dalam pohon, hitungTotalInfo menjumlahkan seluruh nilai info pada setiap simpul, sedangkan hitungKedalaman membandingkan kedalaman subpohon kiri dan kanan untuk menemukan lintasan terpanjang dari root hingga daun. Pada fungsi main(), rangkaian data yang sama diuji sehingga menampilkan hasil penelusuran In-order diikuti kedalaman sebesar 5, jumlah node sebanyak 7, dan total nilai info sebesar 28.

### 3. Print tree secara pre-order dan post-order.

```C++
//header
#ifndef BSTREE3_H
#define BSTREE3_H

#define Nil nullptr

typedef int infotype;

struct Node {
    infotype info;
    Node* left;
    Node* right;
};

typedef Node* address;

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printPreorder(address root);
void PreOrder(address root);
void printInorder(address root);
void InOrder(address root);
void printPostorder(address root);
void PostOrder(address root);

#endif

//body
#include <iostream>
#include "bstree3.h"

using namespace std;

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void PreOrder(address root) {
    printPreorder(root);
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void InOrder(address root) {
    printInorder(root);
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}

void PostOrder(address root) {
    printPostorder(root);
}

//main
#include <iostream>
#include "bstree3.h"

using namespace std;

int main() {
    address root = Nil;
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Pre-order  : ";
    PreOrder(root);
    cout << endl;

    cout << "Post-order : ";
    PostOrder(root);
    cout << endl;

    return 0;
}
```
### Output Unguided 3 :

##### Output 
![Screenshot Output Unguided 3](https://github.com/Pshaa19/109082500147_Ghaly-Firasah-Pasha-/blob/main/Modul%2010/output/Output%20Unguided%203.png)

Program di atas membangun struktur Binary Search Tree sesuai ilustrasi Gambar 10-18 melalui file bstree3.h, bstree3.cpp, dan main.cpp dengan menyisipkan data secara berurutan (6, 4, 7, 2, 5, 1, 3) sehingga 6 berperan sebagai root, 4 dan 7 sebagai anak dari 6, serta 2, 5, 1, dan 3 menempati subpohon kiri sesuai aturan BST. Fungsi PreOrder menelusuri pohon dengan urutan root, subpohon kiri, lalu subpohon kanan sehingga menghasilkan keluaran 6 - 4 - 2 - 1 - 3 - 5 - 7 -. Sementara itu, fungsi PostOrder menelusuri subpohon kiri terlebih dahulu, dilanjutkan subpohon kanan, dan berakhir pada root sehingga menghasilkan keluaran 1 - 3 - 2 - 5 - 4 - 7 - 6 -.

## Kesimpulan
Berdasarkan praktikum Modul 10 mengenai Tree (Bagian Pertama), dapat disimpulkan bahwa tree merupakan struktur data non-linier yang merepresentasikan hubungan hierarkis antar-simpul dengan satu simpul akar (root) dan cabang-cabang anak (child), di mana pengelolaannya sangat bergantung pada konsep fungsi rekursif yang memiliki kondisi berhenti (base case) dan pemanggilan diri sendiri. Pada implementasi Binary Search Tree (BST) menggunakan linked list berbasis pointer dinamis, setiap simpul baru disisipkan ke subpohon kiri apabila nilainya lebih kecil dari induknya dan ke subpohon kanan apabila nilainya lebih besar, sehingga struktur data tetap terurut secara alami tanpa duplikasi nilai. Melalui pendekatan rekursif, operasi analisis pohon seperti perhitungan jumlah node, total nilai info, dan kedalaman maksimum pohon, serta tiga metode penelusuran utama (Pre-order, In-order, dan Post-order) dapat diimplementasikan secara ringkas dan sistematis, dengan penelusuran In-order menghasilkan urutan data menaik. Secara keseluruhan, pemisahan implementasi ADT Binary Search Tree ke dalam file header (*.h), file body (*.cpp), dan file program utama (main.cpp) mempermudah pengelolaan, pengujian, serta pengembangan operasi pohon biner secara modular.

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSITAS ISLAM NEGERI SUMATERA UTARA MEDAN. Diakses melalui http://repository.uinsu.ac.id/9717/2/Diktat%20Struktur%20Data.pdf
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4
<br>[3] Febriansyah, Muhamad Faqih., Gunawan., Rhamadani, Muhammad., & Sutabri, Tata. (2025). "Perbandingan Pemanfaatan Algoritma Rekursif dan Iteratif dalam Penyelesaian Struktur Data Pohon". MIFORTEKH (Jurnal Manajemen Informatika & Teknologi), 5(1). Diakses melalui https://journal.stiestekom.ac.id/index.php/mifortekh/article/view/742
<br>[4] Badriya, Siti. (2026). "Optimasi Pencarian Data Santri Menggunakan Algoritma Binary Search Tree di PPM Al-Islam". Digital Nexus Systematic Journal, 2(1), 32-38. Diakses melalui https://jurnal.unimugo.ac.id/index.php/DNS/id/article/view/11
<br>[5] Musridho, R. (2024). "Diktat Struktur Data". Bangkinang: Universitas Pahlawan Tuanku Tambusai. Diakses melalui https://repository.universitaspahlawan.ac.id/1887/1/%282024%29%20Musridho%20-%20Diktat%20Struktur%20Data.pdf