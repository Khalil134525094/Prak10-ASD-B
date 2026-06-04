//Contoh : B-Tree Sisip
#include<iostream>
using namespace std;

//Membuat Node
class AriaBTreeNode {
    int *AriaKunci, AriaT, AriaN;
    bool AriaLeaf;
    AriaBTreeNode **AriaC;

public:
    AriaBTreeNode(int AriaTT, bool AriaLeaf1);
    void AriaSisipTdkPenuh(int AriaK);
    void AriaSplitAnak(int AriaI, AriaBTreeNode *AriaY);
    void AriaTraverse();
    AriaBTreeNode *AriaSearch(int AriaK);
    friend class AriaBTree;
};

//BTree
class AriaBTree {
    int AriaT;
    AriaBTreeNode *AriaRoot;

public:
    AriaBTree(int AriaTT)
    { AriaRoot = NULL; AriaT = AriaTT; }
    void AriaTraverse()
    { if (AriaRoot != NULL) AriaRoot->AriaTraverse(); }

    AriaBTreeNode* AriaSearch(int AriaK)
    { return (AriaRoot == NULL)? NULL : AriaRoot->AriaSearch(AriaK); }
    void AriaSisip(int AriaK);
};

//Konstruktor untuk kelas AriaBTreeNode
AriaBTreeNode::AriaBTreeNode(int AriaT1, bool AriaLeaf1) {
    AriaT = AriaT1;
    AriaLeaf = AriaLeaf1;
    AriaKunci = new int[2*AriaT-1];
    AriaC = new AriaBTreeNode *[2*AriaT];
    AriaN = 0;
}

//Fungsi untuk melintasi semua node dalam subpohon
void AriaBTreeNode::AriaTraverse() {
    int AriaI;
    for (AriaI = 0; AriaI < AriaN; AriaI++) {
        if (AriaLeaf == false)
            AriaC[AriaI]->AriaTraverse();
        cout << " " << AriaKunci[AriaI];
    }
    if (AriaLeaf == false)
        AriaC[AriaI]->AriaTraverse();
}

//Fungsi untuk mencari kunci pada subpohon
AriaBTreeNode *AriaBTreeNode::AriaSearch(int AriaK) {
    int AriaI = 0;
    while (AriaI < AriaN && AriaK > AriaKunci[AriaI])
        AriaI++;
    if (AriaKunci[AriaI] == AriaK)
        return this;
    if (AriaLeaf == true)
        return NULL;
    return AriaC[AriaI]->AriaSearch(AriaK);
}

// Fungsi menyisipkan kunci baru di B-Tree
void AriaBTree::AriaSisip(int AriaK) {
    if (AriaRoot == NULL) {
        AriaRoot = new AriaBTreeNode(AriaT, true);
        AriaRoot->AriaKunci[0] = AriaK;
        AriaRoot->AriaN = 1;
    }
    else {
        if (AriaRoot->AriaN == 2*AriaT-1) {
            AriaBTreeNode *AriaS = new AriaBTreeNode(AriaT, false);
            AriaS->AriaC[0] = AriaRoot;
            AriaS->AriaSplitAnak(0, AriaRoot);
            int AriaI = 0;
            if (AriaS->AriaKunci[0] < AriaK)
                AriaI++;
            AriaS->AriaC[AriaI]->AriaSisipTdkPenuh(AriaK);
            AriaRoot = AriaS;
        }
        else
            AriaRoot->AriaSisipTdkPenuh(AriaK);
    }
}

//Fungsi sisip tidak penuh
void AriaBTreeNode::AriaSisipTdkPenuh(int AriaK) {
    int AriaI = AriaN-1;
    if (AriaLeaf == true) {
        while (AriaI >= 0 && AriaKunci[AriaI] > AriaK) {
            AriaKunci[AriaI+1] = AriaKunci[AriaI];
            AriaI--;
        }
        AriaKunci[AriaI+1] = AriaK;
        AriaN = AriaN+1;
    }
    else {
        while (AriaI >= 0 && AriaKunci[AriaI] > AriaK)
            AriaI--;
        if (AriaC[AriaI+1]->AriaN == 2*AriaT-1) {
            AriaSplitAnak(AriaI+1, AriaC[AriaI+1]);
            if (AriaKunci[AriaI+1] < AriaK)
                AriaI++;
        }
        AriaC[AriaI+1]->AriaSisipTdkPenuh(AriaK);
    }
}

//Fungsi Split Anak
void AriaBTreeNode::AriaSplitAnak(int AriaI, AriaBTreeNode *AriaY) {
    AriaBTreeNode *AriaZ = new AriaBTreeNode(AriaY->AriaT, AriaY->AriaLeaf);
    AriaZ->AriaN = AriaT - 1;
    for (int AriaJ = 0; AriaJ < AriaT-1; AriaJ++)
        AriaZ->AriaKunci[AriaJ] = AriaY->AriaKunci[AriaJ+AriaT];
    if (AriaY->AriaLeaf == false) {
        for (int AriaJ = 0; AriaJ < AriaT; AriaJ++)
            AriaZ->AriaC[AriaJ] = AriaY->AriaC[AriaJ+AriaT];
    }
    AriaY->AriaN = AriaT - 1;
    for (int AriaJ = AriaN; AriaJ >= AriaI+1; AriaJ--)
        AriaC[AriaJ+1] = AriaC[AriaJ];
    AriaC[AriaI+1] = AriaZ;
    for (int AriaJ = AriaN-1; AriaJ >= AriaI; AriaJ--)
        AriaKunci[AriaJ+1] = AriaKunci[AriaJ];
    AriaKunci[AriaI] = AriaY->AriaKunci[AriaT-1];
    AriaN = AriaN + 1;
}

//Main Program
int main() {
    AriaBTree AriaT(3);
    AriaT.AriaSisip(10);
    AriaT.AriaSisip(20);
    AriaT.AriaSisip(5);
    AriaT.AriaSisip(6);
    AriaT.AriaSisip(12);
    AriaT.AriaSisip(30);
    AriaT.AriaSisip(7);
    AriaT.AriaSisip(17);
    AriaT.AriaSisip(3);
    AriaT.AriaSisip(1);
    AriaT.AriaSisip(8);
    AriaT.AriaSisip(2);

    cout << "Pohon dengan menggunakan B-TREE" << endl;
    cout << "* ---------------  n = 5  ------------------- *" << endl;
    cout << endl;
    AriaT.AriaTraverse();
    cout << endl;

    int AriaK = 7;
    (AriaT.AriaSearch(AriaK) != NULL)?
        cout << "Kunci yang dicari " << AriaK << " = " << " Ditemukan" :
        cout << "Kunci yang dicari " << AriaK << " = " << " Tidak Ditemukan";
    cout << endl;

    AriaK = 31;
    (AriaT.AriaSearch(AriaK) != NULL)?
        cout << "Kunci yang dicari " << AriaK << " = " << " Ditemukan" :
        cout << "Kunci yang dicari " << AriaK << " = " << " Tidak Ditemukan";
    return 0;
}