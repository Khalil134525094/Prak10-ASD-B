#include<iostream>
using namespace std;
struct AriaCanBTree //Deklarasi simpul
{
    int *AriaD;
    AriaCanBTree **AriaCanAnakPointer;
    bool AriaL;
    int AriaN;
}*AriaR = NULL, *AriaNp = NULL, *AriaX = NULL;
AriaCanBTree* AriaInit()//Membuat Simpul
{
    int AriaI;
    AriaNp = new AriaCanBTree;
    AriaNp->AriaD = new int[6];//menyiapkan hanya 6 data
    AriaNp->AriaCanAnakPointer = new AriaCanBTree *[7];
    AriaNp->AriaL = true;
    AriaNp->AriaN = 0;
    for (AriaI = 0; AriaI < 7; AriaI++) {
        AriaNp->AriaCanAnakPointer[AriaI] = NULL;
    }
    return AriaNp;
}
void AriaPohonB(AriaCanBTree *AriaP)//Proses BTree
{
    cout<<endl;
    int AriaI;
    for (AriaI = 0; AriaI < AriaP->AriaN; AriaI++) {
        if (AriaP->AriaL == false) {
            AriaPohonB(AriaP->AriaCanAnakPointer[AriaI]);
        }
        cout << " " << AriaP->AriaD[AriaI];
    }
    if (AriaP->AriaL == false) {
        AriaPohonB(AriaP->AriaCanAnakPointer[AriaI]);
    }
    //cout<<endl;
}

void AriaUrut(int *AriaP, int AriaN)//Pengurutan dgn tree
{
    int AriaI, AriaJ, AriaT;
    for (AriaI = 0; AriaI < AriaN; AriaI++) {
        for (AriaJ = AriaI; AriaJ <= AriaN; AriaJ++) {
            if (AriaP[AriaI] > AriaP[AriaJ]) {
                AriaT = AriaP[AriaI];
                AriaP[AriaI] = AriaP[AriaJ];
                AriaP[AriaJ] = AriaT;
            }
        }
    }
}

int AriaPecahAnak(AriaCanBTree *AriaX, int AriaI) {
    int AriaJ, AriaMid;
    AriaCanBTree *AriaNp1, *AriaNp3, *AriaY;
    AriaNp3 = AriaInit();//membuat node baru
    AriaNp3->AriaL = true;
    if (AriaI == -1) {
        AriaMid = AriaX->AriaD[2];//mencari titik tengah
        AriaX->AriaD[2] = 0;
        AriaX->AriaN--;
	}
    return AriaMid;
}

void AriaSisip(int AriaA) {
    int AriaI, AriaT;
    AriaX = AriaR;
    if (AriaX == NULL) {
        AriaR = AriaInit();
        AriaX = AriaR;
    } else {
        if (AriaX->AriaL == true && AriaX->AriaN == 6) {
            AriaT = AriaPecahAnak(AriaX, -1);
            AriaX = AriaR;
            for (AriaI = 0; AriaI < (AriaX->AriaN); AriaI++) {
                if ((AriaA > AriaX->AriaD[AriaI]) && (AriaA < AriaX->AriaD[AriaI + 1])) {
                    AriaI++;
                    break;
                } else if (AriaA < AriaX->AriaD[0]) {
                    break;
                } else {
                    continue;
                }
            }
            AriaX = AriaX->AriaCanAnakPointer[AriaI];
        } else {
            while (AriaX->AriaL == false) {
                for (AriaI = 0; AriaI < (AriaX->AriaN); AriaI++) {
                    if ((AriaA > AriaX->AriaD[AriaI]) && (AriaA < AriaX->AriaD[AriaI + 1])) {
                        AriaI++;
                        break;
                    } else if (AriaA < AriaX->AriaD[0]) {
                        break;
                    } else {
                        continue;
                    }
                }
                if ((AriaX->AriaCanAnakPointer[AriaI])->AriaN == 6) {
                    AriaT = AriaPecahAnak(AriaX, AriaI);
                    AriaX->AriaD[AriaX->AriaN] = AriaT;
                    AriaX->AriaN++;
                    continue;
                } else {
                    AriaX = AriaX->AriaCanAnakPointer[AriaI];
                }
            }
        }
    }
    AriaX->AriaD[AriaX->AriaN] = AriaA;
    AriaUrut(AriaX->AriaD, AriaX->AriaN);
    AriaX->AriaN++;
}

int main() {
    int AriaI, AriaN, AriaT;
    cout<<"Masukkan Jumlah Elemen Yang Akan Diinput = ";
    cin>>AriaN;
    cout<<endl;
    for(AriaI = 0; AriaI < AriaN; AriaI++) {
        cout<<"Masukkan Isi Elemen = ";
        cin>>AriaT;
        AriaSisip(AriaT);
    }
    cout<<endl;
    cout<<endl;
    cout<<"HASIL PENGURUTAN MENGGUNAKAN BTREE"<<endl;
    cout<<"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;
    AriaPohonB(AriaR);
}