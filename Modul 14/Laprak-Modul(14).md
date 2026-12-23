 # <h1 align="center">Laporan Praktikum Modul 14 - GRAPH</h1>
<p align="center">Ghaly Firasah Pasha - 109082500147</p>

## Dasar Teori

### A. Pengertian dan Jenis-Jenis Graph<br/>
*Graph* merupakan struktur data non-linear yang tersusun dari himpunan tidak kosong simpul (*node* atau *vertex*) dan garis penghubung (*edge*) yang menyatakan keterhubungan antar simpul [1]. Berdasarkan arah pada sisi penghubungnya, *graph* dibedakan menjadi *graph* berarah (*directed graph*) dan *graph* tidak berarah (*undirected graph*) [2]. Pada *graph* berarah, setiap *edge* memiliki arah tertentu sehingga keterhubungan dari *node* A ke *node* B belum tentu berlaku sebaliknya dari B ke A. Sebaliknya, pada *graph* tidak berarah, *edge* tidak memiliki arah sehingga hubungan antara dua *node* yang terhubung bersifat dua arah atau bertetangga secara timbal balik [5].

### B. Representasi Graph dan Topological Sort<br/>
Secara umum, keterhubungan antar *node* dalam *graph* (*adjacency*) dapat direpresentasikan menggunakan matriks ketetanggaan (*adjacency matrix*) berupa *array* dua dimensi maupun *Multi Linked List* [1]. Penggunaan *Multi Linked List* memanfaatkan *list* induk untuk menyimpan informasi setiap *node* serta *list* anak untuk menyimpan *edge* yang menunjuk ke alamat *node* tujuan, sehingga pengelolaan data bersifat dinamis [2][5]. Selain itu, pada *graph* berarah yang memiliki keterurutan parsial (*partial order*) seperti hubungan prasyarat (*prerequisite*), dapat diterapkan *Topological Sort* untuk menyusun seluruh elemen ke dalam satu urutan linear (*total order*) dengan mendahulukan *node* yang tidak memiliki *predecessor* [1][5].

### C. Metode Penelusuran Graph (BFS dan DFS)<br/>
Penelusuran (*traversal*) pada *graph* bertujuan mengunjungi seluruh *node* yang terhubung menggunakan dua metode utama, yaitu *Breadth First Search* (BFS) dan *Depth First Search* (DFS) [4]. Algoritma BFS bekerja secara melebar dengan memanfaatkan struktur data *queue* (FIFO), dimulai dari *node* awal lalu mengunjungi seluruh tetangga pada level yang sama dari kiri ke kanan sebelum berpindah ke level berikutnya [4]. Sebaliknya, algoritma DFS bekerja secara mendalam dengan memanfaatkan struktur data *stack* (LIFO) atau rekursi, yaitu menelusuri satu jalur cabang hingga simpul terdalam sebelum melakukan *backtracking* ke simpul sebelumnya yang masih memiliki tetangga belum dikunjungi [3][4].

## Guided 

### 1. Graph

```C++
//header
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infotype;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode 
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode next;
};

struct ElmEdge 
{
    adrNode Node;
    adrEdge next;
};

struct Graph 
{
    adrNode first;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode node1, adrNode node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
//body
#include "graph.h"
#include <iostream>
#include <queue> //library queue untuk BFS
#include <stack> //library stack untuk DFS

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

// prosedur untuk menghubungkan dua Node (Undirected Graph)
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

// prosedur untuk memutuskan hubungan dua node
void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus di awal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus di tengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

// Traversal Depth First Search / DFS (Menggunakan Stack)
void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
//main
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```
Program ini mengimplementasikan struktur data Undirected Graph menggunakan representasi adjacency list berbasis Multi Linked List pada file graph.h, graph.cpp, dan main.cpp, di mana setiap simpul (ElmNode) menyimpan daftar sisi (ElmEdge) yang saling terhubung dua arah melalui prosedur ConnectNode. Selain operasi penambahan simpul (InsertNode), pencarian (FindNode), pemutusan sisi (DisconnectNode), dan penghapusan simpul beserta seluruh sisi masuk maupun keluarnya (DeleteNode), program ini menyediakan penelusuran Breadth First Search (PrintBFS) menggunakan queue serta Depth First Search (PrintDFS) menggunakan stack dengan bantuan ResetVisited. Pada main.cpp, program membangun graf berisi simpul A hingga F, menampilkan struktur adjacency list dan hasil traversal BFS serta DFS dari simpul A, kemudian menghapus simpul E dan menampilkan kembali perubahan struktur graf beserta hasil penelusuran terbarunya.

## Unguided 

### 1. Buatlah ADT Graph tidak berarah pada file graph.h, implementasi ADT Graph pada file graph.cpp, dan cobalah hasil implementasi ADT pada file main.cpp sesuai ilustrasi graph.

```C++
//header
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

#endif

//body
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return NULL;
}

static void AddEdgeLast(adrNode from, adrNode to) {
    adrEdge E = new ElmEdge;
    E->Node = to;
    E->Next = NULL;

    if (from->firstEdge == NULL) {
        from->firstEdge = E;
    } else {
        adrEdge Q = from->firstEdge;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != NULL && N2 != NULL) {
        AddEdgeLast(N1, N2);
        AddEdgeLast(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << "Node " << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            cout << E->Node->info;
            if (E->Next != NULL) {
                cout << " - ";
            }
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

//main
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, G_node);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    cout << "=== INFO GRAPH (ADJACENCY LIST) ===" << endl;
    PrintInfoGraph(G);

    return 0;
}

```
### Output Unguided 1 :

##### Output 
![Screenshot Output Unguided 1](https://github.com/Pshaa19/109082500147_Ghaly-Firasah-Pasha-/blob/main/Modul%2014/output/Output%20Unguided%201.png)

Program ini mengimplementasikan ADT Undirected Graph menggunakan representasi Multi Linked List pada file graph.h, graph.cpp, dan main.cpp dengan tipe data infoGraph bertipe char serta struktur ElmNode, ElmEdge, dan Graph. Prosedur CreateGraph menginisialisasi graf kosong, InsertNode menambahkan simpul baru ke akhir daftar simpul, ConnectNode menghubungkan dua simpul secara dua arah (undirected) dengan menyisipkan edge di kedua sisi, dan PrintInfoGraph mencetak seluruh simpul beserta daftar tetangganya. Pada main.cpp, program membentuk delapan simpul (A sampai H) beserta seluruh sisi penghubungnya sesuai Gambar 14-14 dan menampilkannya dalam bentuk adjacency list. 

### 2. Buatlah prosedur untuk menampilkan hasil penelusuran DFS (PrintDFS(Graph G, adrNode N)).

```C++
//header
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintDFS(Graph G, adrNode N);

#endif

//body
#include "graph.h"

void CreateGraph(Graph &G) {
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return NULL;
}

static void AddEdgeLast(adrNode from, adrNode to) {
    adrEdge E = new ElmEdge;
    E->Node = to;
    E->Next = NULL;

    if (from->firstEdge == NULL) {
        from->firstEdge = E;
    } else {
        adrEdge Q = from->firstEdge;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != NULL && N2 != NULL) {
        AddEdgeLast(N1, N2);
        AddEdgeLast(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << "Node " << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            cout << E->Node->info;
            if (E->Next != NULL) {
                cout << " - ";
            }
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

static void DFSRecursive(adrNode N) {
    if (N == NULL || N->visited == 1) {
        return;
    }
    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != NULL) {
        if (E->Node->visited == 0) {
            DFSRecursive(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    ResetVisited(G);
    cout << "DFS : ";
    DFSRecursive(N);
    cout << endl;
}

//main
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, G_node);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    cout << "=== INFO GRAPH ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== PENELUSURAN DFS ===" << endl;
    PrintDFS(G, A);

    return 0;
}

```
### Output Unguided 2 :

##### Output 
![Screenshot Output Unguided 2](https://github.com/Pshaa19/109082500147_Ghaly-Firasah-Pasha-/blob/main/Modul%2014/output/Output%20Unguided%202.png)

Program ini memperluas ADT Undirected Graph sebelumnya dengan menambahkan prosedur PrintDFS(Graph G, adrNode N) beserta fungsi bantu ResetVisited dan DFSRecursive untuk menelusuri graf secara mendalam (Depth First Search). Sebelum penelusuran dimulai, seluruh status visited simpul direset menjadi 0, kemudian rekursi menandai setiap simpul yang dikunjungi, mencetak nilainya, dan menelusuri simpul tetangga yang belum dikunjungi hingga ujung cabang sebelum kembali (backtracking). Pengujian pada graf Gambar 14-14 mulai dari simpul A menghasilkan urutan penelusuran DFS A B D H E F C G yang sesuai dengan ilustrasi pada modul.

### 3. Buatlah prosedur untuk menampilkan hasil penelusuran BFS (PrintBFS(Graph G, adrNode N)).

```C++
//header
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif

//body
#include "graph.h"
#include <queue>

void CreateGraph(Graph &G) {
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return NULL;
}

static void AddEdgeLast(adrNode from, adrNode to) {
    adrEdge E = new ElmEdge;
    E->Node = to;
    E->Next = NULL;

    if (from->firstEdge == NULL) {
        from->firstEdge = E;
    } else {
        adrEdge Q = from->firstEdge;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != NULL && N2 != NULL) {
        AddEdgeLast(N1, N2);
        AddEdgeLast(N2, N1);
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << "Node " << P->info << " : ";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            cout << E->Node->info;
            if (E->Next != NULL) {
                cout << " - ";
            }
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

static void DFSRecursive(adrNode N) {
    if (N == NULL || N->visited == 1) {
        return;
    }
    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != NULL) {
        if (E->Node->visited == 0) {
            DFSRecursive(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    ResetVisited(G);
    cout << "DFS : ";
    DFSRecursive(N);
    cout << endl;
}

void PrintBFS(Graph G, adrNode N) {
    ResetVisited(G);
    if (N == NULL) {
        return;
    }

    queue<adrNode> Q;
    N->visited = 1;
    Q.push(N);

    cout << "BFS : ";
    while (!Q.empty()) {
        adrNode curr = Q.front();
        Q.pop();
        cout << curr->info << " ";

        adrEdge E = curr->firstEdge;
        while (E != NULL) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
            E = E->Next;
        }
    }
    cout << endl;
}

//main
#include "graph.h"

int main() {
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode G_node = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, G_node);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(G_node, H);

    cout << "=== INFO GRAPH ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== PENELUSURAN BFS ===" << endl;
    PrintBFS(G, A);

    return 0;
}

```
### Output Unguided 3 :

##### Output 
![Screenshot Output Unguided 3](https://github.com/Pshaa19/109082500147_Ghaly-Firasah-Pasha-/blob/main/Modul%2014/output/Output%20Unguided%203.png)

Program ini menambahkan prosedur PrintBFS(Graph G, adrNode N) pada ADT Undirected Graph untuk melakukan penelusuran secara melebar (Breadth First Search) dengan memanfaatkan struktur data queue. Setelah mereset seluruh status visited menjadi 0, simpul awal ditandai sudah dikunjungi dan dimasukkan ke dalam antrean, lalu setiap simpul yang dikeluarkan dari depan antrean akan mencetak nilainya dan memasukkan seluruh tetangga yang belum dikunjungi ke belakang antrean. Pengujian pada graf Gambar 14-14 mulai dari simpul A mengunjungi seluruh simpul secara bertahap per tingkat kedalaman sehingga menghasilkan urutan penelusuran BFS A B C D E F G H.

## Kesimpulan
Berdasarkan praktikum Modul 14, struktur data *Graph* mampu merepresentasikan keterhubungan antar objek secara fleksibel melalui himpunan simpul (*vertex*) dan sisi (*edge*), baik pada *graph* berarah maupun tidak berarah. Implementasi *graph* menggunakan representasi *Multi Linked List* (*adjacency list*) berbasis pointer dalam bahasa C++ mempermudah pengelolaan simpul dan sisi secara dinamis, mulai dari penambahan simpul (`InsertNode`), penghubungan sisi (`ConnectNode`), hingga penghapusan simpul beserta seluruh sisi yang terhubung. Penerapan metode penelusuran *Depth First Search* (`PrintDFS`) dengan pendekatan rekursif/*stack* dan *Breadth First Search* (`PrintBFS`) menggunakan *queue* menunjukkan perbedaan pola kunjungan simpul secara mendalam maupun melebar per level dengan bantuan penanda `visited`. Dengan demikian, pemahaman konsep dan implementasi ADT *Graph* beserta algoritma penelusurannya memberikan dasar penting untuk menyelesaikan berbagai permasalahan pemodelan jaringan dan pencarian jalur secara efisien.

## Referensi
[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSITAS ISLAM NEGERI SUMATERA UTARA MEDAN. Diakses pada 10 Maret 2024 melalui http://repository.uinsu.ac.id/9717/2/Diktat%20Struktur%20Data.pdf
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4
<br>[3] Setialana, Pradana., & Ardiansyah, Muhammad Nurwidya. (2021). "Traversal Struktur Data Bipartite Graph dalam Graph Database menggunakan Depth-First Search". *Elinvo (Electronics, Informatics, and Vocational Education)*, 5(2), 141-148. Diakses melalui https://doi.org/10.21831/elinvo.v5i2.28326
<br>[4] Prasetyo, Topan Bagus., Sintiari, Ni Luh Dewi., & Telaumbanua, Kristian. (2026). "Analisis Komparatif Pola Traversal BFS dan DFS pada Graf Jaringan Jalan Nyata untuk Sistem Distribusi Kurir". *Jurnal Sifo Mikroskil (JSM)*, 27(1), 127-146. Diakses melalui https://ejurnal.mikroskil.ac.id/index.php/jsm/article/view/1941/pdf
<br>[5] Musridho, R. (2024). "Diktat Struktur Data". Bangkinang: Universitas Pahlawan Tuanku Tambusai. Diakses melalui https://repository.universitaspahlawan.ac.id/1887/1/%282024%29%20Musridho%20-%20Diktat%20Struktur%20Data.pdf
