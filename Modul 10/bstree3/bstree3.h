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
