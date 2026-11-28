//
//  main.cpp
//  exam
//
//  Created by Phát Lê on 28/11/26.
//  Qui uoc dat ten theo camel style
//

#include <iostream>
#include <string>
#include<iomanip>

using namespace std;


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
    int ngayKham; // yyyyMMdd;
    double tienKham;
    double tienThuoc;
    
};



// danh sach lien ket don

template <class T> struct Node {
    T data;
    Node* next = nullptr;
};

template <class T> struct List {
    Node<T>* head = nullptr;
    Node<T>* tail = nullptr;
};

// ====CAC THAO TAC TRONG DSLK======//

// khoi tao danh sach rong
template <class T> void init(List<T>& list){
    list.head = nullptr;
    list.tail = nullptr;
}

// tao nut voi thanh phan du lieu x
template <class T> Node<T>* getNode(T x){
    Node<T>* p = new (nothrow) Node<T>;
    if(p == nullptr){
        cout << "Khong du bo nho";
        exit(1);
    }
        
    p-> data = x;
    p-> next = nullptr;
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

template <class T> void clearList(List<T>& list){
    Node<T>* p;
    while(list.head != nullptr){
        p = list.head;
        list.head = list.head -> next;
        delete p;
    }
    list.tail = nullptr;
}


typedef Node<BenhNhan> NodeBN;
typedef Node<PhieuKham> NodePK;
typedef List<BenhNhan> ListBN;
typedef List<PhieuKham> ListPK;


int main(int argc, const char * argv[]) {
  
    std::cout << "Hello, World!\n";
    return EXIT_SUCCESS;
}

