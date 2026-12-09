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
