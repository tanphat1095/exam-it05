//
//  main.cpp
//  exam
//
//  Created by Phát Lê on 28/11/26.
//  Qui uoc dat ten theo camelStyle
//

#include <iostream>
#include <string>
#include <iomanip>
#include <new>
#include <cstdlib>
#include <cmath>
#include <cstdio>
#include <sstream>

using namespace std;


// khai bao cac bien hang hay dung
const char BREAK_LINE = '\n';

// doi tuong

struct BenhNhan {
    string maBN;
    string hoTen;
    string gioiTinh;
    string sdt;
    string diaChi;
    int namSinh;
    bool bhyt;
};

struct PhieuKham {
    string maPK;
    string maBN;
    string bacSi;
    string khoa;
    string chanDoan;
    int ngayKham; // yyyyMMdd; // theo dinh dang nay nham muc dich sap xep.
    double tienKham;
    double tienThuoc;
    
};



// danh sach lien ket don

template <class T> struct Node {
    T data;
    Node* next = nullptr; // con tro tro toi next node.
};

template <class T> struct List {
    Node<T>* head = nullptr; // con tro tro toi head node
    Node<T>* tail = nullptr; // con tro tro toi tail node.
};

// ====CAC THAO TAC TRONG DSLK======//

// khoi tao danh sach rong
// cac param co & co nghia la truyen vao tham chieu cua bien
// List<T>& list chinh la truyen vao ban goc cua list
// Neu khong co & thi list chi la ban copy.
template <class T> void init(List<T>& list){
    list.head = nullptr;
    list.tail = nullptr;
}

// tao nut voi thanh phan du lieu x
// Cac param co * thi do la pointer cua bien do.
template <class T> Node<T>* getNode(T x){
    Node<T>* p = new (nothrow) Node<T>;
    if(p == nullptr){
        cout << "Khong du bo nho";
        exit(1);
    }
        
    p -> data = x;
    p -> next = nullptr;
    return p;
}
// duyet danh sach voi ham xu ly duoc truyen vao
template <class T, class F> void duyet(List<T>& list, F action){
    Node<T>* p = list.head;
    while( p != nullptr){
        action(p-> data);
        p = p-> next;
    }
}

// them vao dau danh sach
template <class T> void insertFirst(List<T>& list, Node<T>* p){
    if(list.head == nullptr){
        list.head = list.tail = p;
    } else {
        p -> next = list.head;
        list.head = p;
    }
}

// them vao cuoi danh sach
template <class T> void insertLast(List<T>& list, Node<T>* p){
    if(list.head == nullptr){
        list.head = p;
        list.tail = list.head;
    } else {
        list.tail-> next = p;
        list.tail = p;
    }
}

// them vao sau nut q
template <class T> void insertAfter(List<T>& list, Node<T>*q, Node<T>*p){
    if(q == nullptr) return;
    p-> next = q -> next;
    q-> next = p;
    if(q == list.tail)
        list.tail = p;
}

// xoa phan tu dau
template <class T> void removeHead(List<T>& list){
    if(list.head == nullptr) return;
    Node<T>* p = list.head;
    list.head = list.head -> next;
    delete p;
    if(list.head == nullptr) list.tail = nullptr;
}

// xoa phan tu sau q
template <class T> void removeAfter(List<T>& list, Node<T>* q){
    if(q == nullptr) {
        removeHead(list);
        return;
    }
    Node<T>* p = q-> next;
    if(p == nullptr) return;
    q-> next = p -> next;
    if(p == list.tail) list.tail = q;
    delete p;
}

// xoa phan tu dau tien thoa man dieu kien
template <class T, class P> bool removeNode(List<T>& list, P check){
    Node<T>* q = nullptr;
    Node<T>* p = list.head;
    while(p != nullptr && !check(p-> data)){
        q = p;
        p = p -> next;
    }
    if(p == nullptr) return false;
    removeAfter(list, q);
    return true;
}
// tim kiem phan tu voi dieu kien la 1 ham nhan vao 1 Node.
template <class T, class C> Node<T>* search(List<T>& list, C condition){
    Node<T>*p = list.head;
    while(p!= nullptr && !condition(p->data)){
        p = p -> next;
    }
    return p;
}

template <class T> void clearList(List<T>& list){
    Node<T>* p;
    while(list.head != nullptr){
        removeHead(list);
    }
}

template <class T> int size(List<T>& list){
    int count = 0;
    duyet(list, [&]( T& ){ count ++;});
    return count;
}

template <class T> void swapItem(T& a, T& b){
    T tmp = a;
    a = b;
    b = tmp;
}

// implement thuat toan sap xep.
template <class T, class Cmp> void sortList(List<T>& list, Cmp compare){
    // interchange sort
    Node<T>* p = list.head;
    while(p != nullptr){
        Node<T>* q = p -> next;
        while(q != nullptr){
            if(compare(q-> data, p-> data))
                swapItem(p-> data, q-> data);
            q = q->next;
        }
        p = p -> next;
    }
}


string inputString(const string& message){
    string s;
    while(true){
        cout << message;
        if(!getline(cin, s)) exit(0);
        if(!s.empty()) return s;
        cout << "Khong duoc de trong" << BREAK_LINE;
    }
}

int inputInt(const string& message){
    cout << message;
    int value;
    cin >> value;
    return value;
}

bool inputBool(const string& message){
    while(true){
        string s = inputString(message + "(y/N): ");
        if(s == "y" || s == "Y") return true;
        else return false;
    }
}

int parseDateToInt(string& dateString){
    int d, m, y = 0;
    char slash1, slash2;
    stringstream ss(dateString);
    if(ss >> d >> slash1 >> m >> slash2 >> y)
        return y * 10000 + m * 100 + d;
    return 0;// sai dinh dang.
}

int inputDate(const string& message){
    while(true){
        string s = inputString(message + "(dd/MM/yyyy): ");
        int dateInt = parseDateToInt(s);
        if(dateInt != 0)
            return dateInt;
        cout << "Ngay khong hop le" << BREAK_LINE;
        
    }
}

string parseDateIntToString(int dateInt){
    int y = dateInt / 10000;
    int m = (dateInt / 100) % 100;
    int d = dateInt % 100;
    stringstream ss;
    ss << setw(2) << setfill('0') << d << "/"
        << setw(2) << setfill('0') << m << "/"
    << setw(4) << setfill('0') << y;
    return ss.str();
 }

typedef Node<BenhNhan>  NodeBN;
typedef Node<PhieuKham> NodePK;
typedef List<BenhNhan>  ListBN;
typedef List<PhieuKham> ListPK;


int main(int argc, const char * argv[]) {
  
    string strValue = inputString("Nhap vao 1 chuoi: ");
    int intVal = inputInt("Truyen vao gia tri Int: ");
    bool boolVal = inputBool("Nhap vao gia tri bool");
    int date = inputDate("Nhap vao gia tri ngay");
    cout << BREAK_LINE << strValue << " " << intVal  << " " << (boolVal ? "y" : "n") << " " << parseDateIntToString(date);
    return EXIT_SUCCESS;
}

