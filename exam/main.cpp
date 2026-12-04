//
//  main.cpp
//  exam
//
//  Created by Phát Lê on 28/11/26.
//  Qui uoc dat ten theo camelStyle
//

// tat canh bao C4996 (localtime unsafe) cua Visual Studio, neu khong se bao loi khi bat SDL checks
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <string>
#include <iomanip>
#include <new>
#include <cstdlib>
#include <cmath>
#include <cstdio>
#include <sstream>
#include <ctime>
#include <cctype>
#include <fstream>

using namespace std;

// khai bao cac bien hang hay dung
const char BREAK_LINE = '\n';
const int MIN_YEAR = 1900;
const int MAX_YEAR = 2100;
const int TM_YEAR_BASE = 1900;
const string WHITESPACE_CHAR = " \t\r";
const char SLASH = '/';
const char ZERO = '0';
const string GIOI_TINH[] = {"Nam", "Nu"};
const string KHOA[] = {"Noi", "Ngoai", "Nhi", "San", "Mat", "TMH", "RHM", "Da lieu"};
const int MAX_ITEM_PER_TRAN = 100; // so item toi da co the them voi moi transaction.

// do dai toi da (so ky tu) khi nhap, dung luon lam do rong cot khi in bang
const int MAX_HO_TEN = 22;
const int MAX_SDT = 11;
const int MAX_DIA_CHI = 20;
const int MAX_BAC_SI = 18;
const int MAX_CHAN_DOAN = 18;

// danh cho viec sinh ma
const string PREFIX_BN = "BN";
const string PREFIX_PK = "PK";
const int CODE_DIGITS = 4;

// output file
const string FILE_BENHNHAN = "benhnhan.txt";
const string FILE_PHIEUKHAM = "phieukham.txt";
const char SEPARATOR = '|';


int codeNumber(const string& code, const string& prefix){
    if(code.size() <= prefix.size() || code.compare(0, prefix.size(), prefix) != 0) return 0;
    string digits = code.substr(prefix.size());
    if(digits.size() > 9) return 0;                      // qua dai, tranh tran so
    for(char c : digits) if(c < '0' || c > '9') return 0;
    return stoi(digits);
}

string makeCode(const string& prefix, int number){
    stringstream ss;
    ss << prefix << setw(CODE_DIGITS) << setfill(ZERO) << number;
    return ss.str();
}

int getCurrentYear() {
    time_t now = time(nullptr);
    tm* ltm = localtime(&now);
    return TM_YEAR_BASE + ltm->tm_year;
}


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
template <class T> Node<T>* getNode(const T& x){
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
template <class T, class F> void duyet(const List<T>& list, F action){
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
template <class T, class C> Node<T>* search(const List<T>& list, C condition){
    Node<T>*p = list.head;
    while(p!= nullptr && !condition(p->data)){
        p = p -> next;
    }
    return p;
}

template <class T> void clearList(List<T>& list){
    while(list.head != nullptr){
        removeHead(list);
    }
}

template <class T> int size(const List<T>& list){
    int count = 0;
    duyet(list, [&](const T& ){ count ++;});
    return count;
}

template <class T> void swapItem(T& a, T& b){
    T tmp = a;
    a = b;
    b = tmp;
}

template <class T, class G> double sumOf(const List<T>& list, G getValue){
    double sum = 0;
    duyet(list, [&](const T& x){ sum += getValue(x); });
    return sum;
}

// dem so phan tu thoa dieu kien
template <class T, class C> int countIf(const List<T>& list, C condition){
    int count = 0;
    duyet(list, [&](const T& x){ if(condition(x)) count++; });
    return count;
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

template <class T> void copyList(const List<T>& src, List<T>& dst){
    init(dst);
    duyet(src, [&](const T& x){ insertLast(dst, getNode(x)); });
}
    
// ====XU LY CHUOI UTF-8======//
// chu co dau (UTF-8) chiem 2-3 byte/ky tu, nen s.size() la so byte chu khong phai so ky tu

// so byte cua ky tu UTF-8 bat dau tai vi tri i, dua vao byte dau tien
size_t utf8CharBytes(const string& s, size_t i){
    unsigned char c = (unsigned char)s[i];
    size_t len = c < 0x80 ? 1 : c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : c >= 0xC0 ? 2 : 1;
    if(i + len > s.size()) len = s.size() - i;
    return len;
}

// dau thanh dang to hop (U+0300..U+036F) dinh vao chu truoc, khong chiem cot
bool isCombiningMark(const string& s, size_t i){
    unsigned char c = (unsigned char)s[i];
    return c == 0xCC || (c == 0xCD && i + 1 < s.size() && (unsigned char)s[i + 1] <= 0xAF);
}

// so ky tu hien thi tren man hinh
int displayLength(const string& s){
    int count = 0;
    for(size_t i = 0; i < s.size(); i += utf8CharBytes(s, i))
        if(!isCombiningMark(s, i)) count++;
    return count;
}

// cat chuoi con toi da maxLength KY TU (khong cat giua 1 chu co dau)
string truncateText(const string& s, int maxLength){
    int count = 0;
    size_t i = 0;
    while(i < s.size()){
        if(!isCombiningMark(s, i)){          // dau thanh to hop di theo chu truoc, khong tinh
            if(count == maxLength) break;
            count++;
        }
        i += utf8CharBytes(s, i);
    }
    if(i == s.size()) return s;              // khong bi cat
    size_t last = s.find_last_not_of(WHITESPACE_CHAR, i - 1);
    return last == string::npos ? "" : s.substr(0, last + 1); // bo khoang trang thua o cuoi sau khi cat
}

// maxLength = 0 nghia la khong gioi han do dai
string inputString(const string& message, int maxLength = 0){
    string s;
    while(true){
        cout << message;
        if(!getline(cin, s)) exit(0);
        size_t first = s.find_first_not_of(WHITESPACE_CHAR);
        if(first == string::npos){
            cout << "Khong duoc de trong" << BREAK_LINE;
            continue;
        }
        size_t last = s.find_last_not_of(WHITESPACE_CHAR);
        string result = s.substr(first, last - first + 1);
        if(result.find(SEPARATOR) != string::npos){
            cout << "Khong duoc chua ky tu '" << SEPARATOR << "'" << BREAK_LINE;
            continue;
        }
        if(maxLength > 0 && displayLength(result) > maxLength){
            cout << "Toi da " << maxLength << " ky tu (dang nhap " << displayLength(result) << ")" << BREAK_LINE;
            continue;
        }
        return result;
    }
}

bool equalsIgnoreCase(const string& a, const string& b){
    if(a.size() != b.size()) return false;
    for(size_t i = 0; i < a.size(); i++)
        if(tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return false;
    return true;
}

template <size_t N> string inputString(const string& message, const string (&acceptedValues)[N]){
    string hint = " (";
    for(size_t i = 0; i < N; i++){
        if(i > 0) hint += SLASH;
        hint += acceptedValues[i];
    }
    hint += "): ";
    while(true){
        string s = inputString(message + hint);
        for(size_t i = 0; i < N; i++)
            if(equalsIgnoreCase(s, acceptedValues[i])) return acceptedValues[i];
        cout << "Gia tri khong hop le" << BREAK_LINE;
    }
}

int inputInt(const string& message){
    while(true){
        string s = inputString(message);
        try{
            size_t pos;
            int value = stoi(s, &pos);
            if(pos == s.size()) return value;
        }catch(...){}
        cout << "Phai nhap so nguyen " << BREAK_LINE;
    }
}

bool inputBool(const string& message){
    while(true){
        string s = inputString(message + " (y/n): ");
        if(s == "y" || s == "Y") return true;
        if(s == "n" || s == "N") return false;
        cout << "Chi nhap y hoac n" << BREAK_LINE;
    }
}

// input int co gioi han min/max
int inputInt(const string& message, int minValue, int maxValue){
    while(true){
        int value = inputInt(message);
        if(value >= minValue && value <= maxValue) return value;
        cout << "Phai tu " << minValue << " den " << maxValue << BREAK_LINE;
    }
}

double inputDouble(const string& message){
    while(true){
        string s = inputString(message);
        try{
            size_t pos;
            double value = stod(s, &pos);
            if(pos == s.size() && value >= 0) return value;
        }catch(...){}
        cout << "Phai nhap so >= 0" << BREAK_LINE;
    }
}

// kiem tra co phai nam nhuan hay khong.
bool isLeapYear(int y){
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}
// so ngay cua tung thang trong nam
int daysInMonth(int m, int y){
    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if(m == 2 && isLeapYear(y)) return 29;
    return days[m - 1];
}
// trong pham vi MIN_YEAR -> MAX_YEAR
// 12 thang
// so ngay tuong ung moi thang.
bool isValidDate(int d, int m, int y){
    if(y < MIN_YEAR || y > MAX_YEAR) return false;
    if(m < 1 || m > 12) return false;
    if(d < 1 || d > daysInMonth(m, y)) return false;
    return true;
}


int parseDateToInt(const string& dateString){
    int d, m, y;
    char slash1, slash2;
    string rest;
    stringstream ss(dateString);
    if(!(ss >> d >> slash1 >> m >> slash2 >> y)) return 0;
    if(slash1 != SLASH || slash2 != SLASH) return 0;
    if(ss >> rest) return 0;
    if(!isValidDate(d, m, y)) return 0;
    return y * 10000 + m * 100 + d;
}

int inputDate(const string& message){
    while(true){
        string s = inputString(message + " (dd/MM/yyyy): ");
        int dateInt = parseDateToInt(s);
        if(dateInt != 0)
            return dateInt;
        cout << "Ngay khong hop le" << BREAK_LINE;
        
    }
}

string formatDate(int dateInt){
    int y = dateInt / 10000;
    int m = (dateInt / 100) % 100;
    int d = dateInt % 100;
    stringstream ss;
    ss  << setw(2) << setfill(ZERO) << d << SLASH
        << setw(2) << setfill(ZERO) << m << SLASH
        << setw(4) << setfill(ZERO) << y;
    return ss.str();
 }

string formatMoney(double x){
    string s = to_string((long long)llround(x));
    for(int i = (int)s.size() - 3; i > 0; i -= 3)
        s.insert(i, ",");
    return s;
}

double tongTien(const PhieuKham& k){
    return k.tienKham + k.tienThuoc;
}


// quet lai toan bo danh sach de lay max code hien tai sau do + 1
// con 1 cach khac la dung bien toan cuc nhung dong thoi phai ghi bien do ra file.
template <class T, class G> string nextCode(const List<T>& list, const string& prefix, G getCode){
    int maxNumber = 0;
    Node<T>* p = list.head;
    while(p != nullptr){
        int n = codeNumber(getCode(p->data), prefix);
        if(n > maxNumber) maxNumber = n;
        p = p->next;
    }
    return makeCode(prefix, maxNumber + 1);
}

typedef Node<BenhNhan>  NodeBN;
typedef Node<PhieuKham> NodePK;
typedef List<BenhNhan>  ListBN;
typedef List<PhieuKham> ListPK;


//====PRINT TABLE=====//

const int COL_COUNT_BN = 7;
const string HEADER_BN[COL_COUNT_BN] = {"Ma BN", "Ho ten", "GT", "Nam sinh", "SDT", "Dia chi", "BHYT"};
const int COL_WIDTH_BN[COL_COUNT_BN]    = { 6, MAX_HO_TEN, 4, 8, MAX_SDT, MAX_DIA_CHI, 5};

const int COL_COUNT_PK = 9;
const string HEADER_PK[COL_COUNT_PK] = {"Ma PK", "Ma BN", "Bac si", "Khoa", "Chan doan", "Ngay kham", "Tien kham", "Tien thuoc", "Tong"};
const int COL_WIDTH_PK[COL_COUNT_PK]    = { 6, 6, MAX_BAC_SI, 12, MAX_CHAN_DOAN, 10, 10, 10, 10};

// in BenhNhan
void toCells(const BenhNhan& b, string (&cells)[COL_COUNT_BN]){
    cells[0] = b.maBN;
    cells[1] = b.hoTen;
    cells[2] = b.gioiTinh;
    cells[3] = to_string(b.namSinh);
    cells[4] = b.sdt;
    cells[5] = b.diaChi;
    cells[6] = b.bhyt ? "Co" : "Khong";
}

// in phieu kham
void toCells(const PhieuKham& k, string (&cells)[COL_COUNT_PK]){
    cells[0] = k.maPK;
    cells[1] = k.maBN;
    cells[2] = k.bacSi;
    cells[3] = k.khoa;
    cells[4] = k.chanDoan;
    cells[5] = formatDate(k.ngayKham);
    cells[6] = formatMoney(k.tienKham);
    cells[7] = formatMoney(k.tienThuoc);
    cells[8] = formatMoney(k.tienKham + k.tienThuoc);
}


template <size_t N> void printDivider(const int (&widths)[N]){
    cout << "+";
    for(size_t i = 0; i < N; i++) cout << string(widths[i] + 2, '-') << "+";
    cout << BREAK_LINE;
}

// cat/chen khoang trang de chuoi vua dung width KY TU (khong phai width byte)
// setw va substr dem theo byte nen chu co dau (UTF-8, 2-3 byte/ky tu) lam vo bang
string fitCell(const string& s, int width){
    string result = truncateText(s, width);
    for(char& c : result) if(c == '\t') c = ' '; // tab hien thi rong toi 8 cot, doi thanh khoang trang
    result.append(width - displayLength(result), ' ');
    return result;
}

template <size_t N> void printRow(const string (&cells)[N], const int (&widths)[N]){
    cout << "|";
    for(size_t i = 0; i < N; i++)
        cout << " " << fitCell(cells[i], widths[i]) << " |";
    cout << BREAK_LINE;
}

// in cac phan tu thoa dieu kien thanh bang, tra ve so dong da in
template <class T, size_t N, class C>
int printTableIf(const List<T>& list, const string (&headers)[N], const int (&widths)[N], C condition){
    int count = 0;
    string cells[N];
    Node<T>* p = list.head;
    while(p != nullptr){
        if(condition(p->data)){
            // chi in tieu de khi gap dong dau tien.
            if(count == 0){
                printDivider(widths);
                printRow(headers, widths);
                printDivider(widths);
            }
            toCells(p->data, cells);// overload, the hien tinh da hinh
            printRow(cells, widths);
            count++;
        }
        p = p->next;
    }
    if(count == 0) cout << "(Khong co du lieu)" << BREAK_LINE;
    else printDivider(widths);
    return count;
}

// in toan bo danh sach
template <class T, size_t N>
void printTable(const List<T>& list, const string (&headers)[N], const int (&widths)[N]){
    printTableIf(list, headers, widths, [](const T&){ return true; });
}

template <class T, size_t N, class Cmp>
void printSorted(const List<T>& list, const string (&headers)[N], const int (&widths)[N], Cmp compare){
    List<T> copy;
    copyList(list, copy);// copy sang danh sach khac de khong anh huong danh sach goc.
    sortList(copy, compare);
    printTable(copy, headers, widths);
    clearList(copy);// sau khi in ra console thi giai phong ban copy
}


//====Tim phan tu lon nhat/ nho nhat======//
template <class T, class B> Node<T>* findBest(const List<T>& list, B better){
    Node<T>* best = list.head;
    Node<T>* p = list.head;
    while(p != nullptr){
        if(better(p->data, best->data)) best = p;
        p = p->next;
    }
    return best;
}

template <class T, size_t N, class B>
void printBest(const List<T>& list, const string (&headers)[N], const int (&widths)[N], B better){
    Node<T>* best = findBest(list, better);
    if(best == nullptr){
        cout << "(Khong co du lieu)" << BREAK_LINE;
        return;
    }
    T value = best->data;
    printTableIf(list, headers, widths, [&](const T& x){
        return !better(value, x) && !better(x, value);
    });
}

// ====TIM THEO MA======//

NodeBN* findBN(const ListBN& listBN, const string& maBN){
    return search(listBN, [&](const BenhNhan& b){ return b.maBN == maBN; });
}

NodePK* findPK(const ListPK& listPK, const string& maPK){
    return search(listPK, [&](const PhieuKham& k){ return k.maPK == maPK; });
}

bool normalizeCode(string& code){
    if(code.empty()) return false;
    for(size_t i = 0; i < code.size(); i++){
        if(!isalnum((unsigned char)code[i])) return false;
        code[i] = (char)toupper((unsigned char)code[i]);
    }
    return true;
}

string inputCode(const string& message){
    while(true){
        string s = inputString(message);
        if(normalizeCode(s)) return s;
        cout << "Ma chi gom chu va so, khong co khoang trang" << BREAK_LINE;
    }
}

// INPUT DOI TUONG
string inputMaBN(const ListBN& listBN){
    while(true){
        string ma = inputCode("Ma BN: ");
        if(findBN(listBN, ma) != nullptr) return ma;
        cout << "Khong co benh nhan nay" << BREAK_LINE;
    }
}

int getCurrentDate(){
    time_t now = time(nullptr);
    tm* ltm = localtime(&now);
    return (TM_YEAR_BASE + ltm->tm_year) * 10000 + (ltm->tm_mon + 1) * 100 + ltm->tm_mday;
}

// nhap ngay kham, khong duoc o tuong lai
int inputNgayKham(){
    while(true){
        int d = inputDate("Ngay kham");
        if(d <= getCurrentDate()) return d;
        cout << "Ngay kham khong duoc o tuong lai" << BREAK_LINE;
    }
}

void inputBenhNhan(BenhNhan& b, const ListBN& listBN){

    b.maBN     = nextCode(listBN, PREFIX_BN, [](const BenhNhan& x){return x.maBN;});
    cout << "Ma BN: " << b.maBN << " (Auto generate)" << BREAK_LINE;
    b.hoTen    = inputString("Ho ten: ", MAX_HO_TEN);
    b.gioiTinh = inputString("Gioi tinh", GIOI_TINH);
    b.namSinh  = inputInt("Nam sinh: ", MIN_YEAR, getCurrentYear()); // gioi han nam sinh tu 1900 - now
    b.sdt      = inputString("SDT: ", MAX_SDT);
    b.diaChi   = inputString("Dia chi: ", MAX_DIA_CHI);
    b.bhyt     = inputBool("Co BHYT?");
}

void inputPhieuKham(PhieuKham& k, const ListPK& listPK, const ListBN& listBN){
    // tu dong sinh ma phieu kham
    k.maPK = nextCode(listPK, PREFIX_PK, [](const PhieuKham& x){ return x.maPK; });
    cout << "Ma PK: " << k.maPK << " (Auto generate)" << BREAK_LINE;
    k.maBN      = inputMaBN(listBN);
    k.bacSi     = inputString("Bac si: ", MAX_BAC_SI);
    k.khoa      = inputString("Khoa", KHOA);
    k.chanDoan  = inputString("Chan doan: ", MAX_CHAN_DOAN);
    k.ngayKham  = inputNgayKham();
    k.tienKham  = inputDouble("Tien kham: ");
    k.tienThuoc = inputDouble("Tien thuoc: ");
}


// ====INPUT DANH SACH======//
void inputListBN(ListBN& listBN){
    int n = inputInt("So benh nhan can nhap: ", 1, MAX_ITEM_PER_TRAN);
    for(int i = 1; i <= n; i++){
        cout << "--- Benh nhan thu " << i << " ---" << BREAK_LINE;
        BenhNhan b;
        inputBenhNhan(b, listBN);
        insertLast(listBN, getNode(b));
    }
}

void inputListPK(ListPK& listPK, const ListBN& listBN){
    if(listBN.head == nullptr){
        cout << "Chua co benh nhan, hay nhap benh nhan truoc" << BREAK_LINE;
        return;
    }
    int n = inputInt("So phieu kham can nhap: ", 1, MAX_ITEM_PER_TRAN);
    for(int i = 1; i <= n; i++){
        cout << "--- Phieu kham thu " << i << " ---" << BREAK_LINE;
        PhieuKham k;
        inputPhieuKham(k, listPK, listBN);
        insertLast(listPK, getNode(k));
    }
}

//====DOC/GHI FILE======//
template <size_t N> bool splitLine(const string& line, string (&fields)[N]){
    size_t count = 0;
    string current;
    for(char c : line){
        if(c == SEPARATOR){
            if(count >= N) return false;
            fields[count++] = current;
            current.clear();
        } else if(c != '\r'){
            current += c;
        }
    }
    if(count >= N) return false;
    fields[count++] = current;
    return count == N;
}

bool parseInt(const string& s, int& value){
    try{
        size_t pos;
        value = stoi(s, &pos);
        return pos == s.size();
    }catch(...){ return false; }
}

bool parseDouble(const string& s, double& value){
    try{
        size_t pos;
        value = stod(s, &pos);
        return pos == s.size() && value >= 0;
    }catch(...){ return false; }
}

template <size_t N> string matchValue(const string& s, const string (&acceptedValues)[N]){
    for(size_t i = 0; i < N; i++)
        if(equalsIgnoreCase(s, acceptedValues[i])) return acceptedValues[i];
    return "";
}

string toLine(const BenhNhan& b){
    stringstream ss;
    ss << b.maBN << SEPARATOR << b.hoTen << SEPARATOR << b.gioiTinh << SEPARATOR
       << b.namSinh << SEPARATOR << b.sdt << SEPARATOR << b.diaChi << SEPARATOR
       << (b.bhyt ? 1 : 0);
    return ss.str();
}
bool parseLine(const string& line, BenhNhan& b){
    string f[7];
    if(!splitLine(line, f)) return false;
    b.maBN = f[0];
    if(!normalizeCode(b.maBN)) return false;
    // cac truong chuoi dai qua gioi han nhap thi cat bot cho giong khi nhap tu ban phim
    b.hoTen = truncateText(f[1], MAX_HO_TEN);
    if(b.hoTen.empty()) return false;
    b.gioiTinh = matchValue(f[2], GIOI_TINH);
    if(b.gioiTinh.empty()) return false;
    if(!parseInt(f[3], b.namSinh) || b.namSinh < MIN_YEAR || b.namSinh > getCurrentYear()) return false;
    b.sdt = truncateText(f[4], MAX_SDT);
    b.diaChi = truncateText(f[5], MAX_DIA_CHI);
    if(f[6] != "0" && f[6] != "1") return false;
    b.bhyt = (f[6] == "1");
    return true;
}


string toLine(const PhieuKham& k){
    stringstream ss;
    ss << fixed << setprecision(2);
    ss << k.maPK << SEPARATOR << k.maBN << SEPARATOR << k.bacSi << SEPARATOR
       << k.khoa << SEPARATOR << k.chanDoan << SEPARATOR << k.ngayKham << SEPARATOR
       << k.tienKham << SEPARATOR << k.tienThuoc;
    return ss.str();
}

bool parseLine(const string& line, PhieuKham& k){
    string f[8];
    if(!splitLine(line, f)) return false;
    k.maPK = f[0];
    k.maBN = f[1];
    if(!normalizeCode(k.maPK) || !normalizeCode(k.maBN)) return false;
    k.bacSi = truncateText(f[2], MAX_BAC_SI);
    k.khoa = matchValue(f[3], KHOA);
    if(k.bacSi.empty() || k.khoa.empty()) return false;
    k.chanDoan = truncateText(f[4], MAX_CHAN_DOAN);
    if(!parseInt(f[5], k.ngayKham)) return false;
    if(!isValidDate(k.ngayKham % 100, k.ngayKham / 100 % 100, k.ngayKham / 10000)) return false;
    if(!parseDouble(f[6], k.tienKham) || !parseDouble(f[7], k.tienThuoc)) return false;
    return true;
}

template <class T> bool saveFile(const List<T>& list, const string& fileName){
    ofstream out(fileName);
    if(!out){
        cout << "Khong mo duoc file " << fileName << BREAK_LINE;
        return false;
    }
    Node<T>* p = list.head;
    while(p != nullptr){
        out << toLine(p->data) << BREAK_LINE;
        p = p->next;
    }
    return true;
}

template <class T, class A> int loadFile(List<T>& list, const string& fileName, A accept){
    
    // ifstream/ofstream tu dong file khi ket thuc ham
    //RALL: Resource Acquisition Is Initialization.
    ifstream in(fileName);
    if(!in){
        cout << "Chua co file " << fileName << BREAK_LINE;
        return 0;
    }
    string line;
    int lineNumber = 0, count = 0;
    while(getline(in, line)){
        lineNumber++;
        if(line.empty() || line == "\r") continue;  // bo dong trong
        T x;
        if(!parseLine(line, x)){
            cout << fileName << " dong " << lineNumber << ": sai dinh dang, bo qua" << BREAK_LINE;
            continue;
        }
        if(!accept(x)){
            cout << fileName << " dong " << lineNumber << ": vi pham rang buoc, bo qua" << BREAK_LINE;
            continue;
        }
        insertLast(list, getNode(x));
        count++;
    }
    return count;
}

void loadAll(ListBN& listBN, ListPK& listPK){
    int nBN = loadFile(listBN, FILE_BENHNHAN, [&](const BenhNhan& b){
        return findBN(listBN, b.maBN) == nullptr;
    });
    int nPK = loadFile(listPK, FILE_PHIEUKHAM, [&](const PhieuKham& k){
        return findPK(listPK, k.maPK) == nullptr
            && findBN(listBN, k.maBN) != nullptr;
    });
    cout << "Da doc " << nBN << " benh nhan, " << nPK << " phieu kham" << BREAK_LINE;
}

// ====MENU======//
void clearScreen(){
#ifdef _WIN32
    system("cls");//lenh clear cho window
#else
    system("clear"); // lenh clear cho mac hoac linux
#endif
}

template <size_t N> int showMenu(const string& title, const string (&options)[N], const string& optionMessage = "Chon chuc nang: "){
    cout << BREAK_LINE << "========== " << title << " = =========" << BREAK_LINE;
    for(size_t i = 0; i < N; i++)
        cout << i + 1 << ". " << options[i] << BREAK_LINE;
    cout << "0. Quay lai / Thoat" << BREAK_LINE;
    int choice = inputInt(optionMessage, 0, (int)N);
    clearScreen();
    return choice;
}

// Do can dung lai ham showMenu nen phai dat ham nay o duoi showMenu, neu khong thi compile loi.
void editBN(ListBN& listBN){
    string ma = inputCode("Ma BN can sua: ");
    NodeBN* p = findBN(listBN, ma);
    if(p == nullptr){
        cout << "Khong co benh nhan nay" << BREAK_LINE;
        return;
    }
    BenhNhan& b = p -> data;
    const string fields[] = {"Ho ten", "Gioi tinh", "Nam sinh", "SDT", "Dia chi", "BHYT"};
    bool changed = false;
    int choice;
    do {
        printTableIf(listBN, HEADER_BN, COL_WIDTH_BN, [&](const BenhNhan& x){ return x.maBN == ma; });
        choice = showMenu("SUA BENH NHAN " + ma, fields, "Chon thong tin can sua: ");
        switch(choice){
            case 1: b.hoTen    = inputString("Ho ten: ", MAX_HO_TEN); break;
            case 2: b.gioiTinh = inputString("Gioi tinh", GIOI_TINH); break;
            case 3: b.namSinh  = inputInt("Nam sinh: ", MIN_YEAR, getCurrentYear()); break;
            case 4: b.sdt      = inputString("SDT: ", MAX_SDT); break;
            case 5: b.diaChi   = inputString("Dia chi: ", MAX_DIA_CHI); break;
            case 6: b.bhyt     = inputBool("Co BHYT?"); break;
        }
        if(choice != 0) changed = true;
    } while(choice != 0);
    if(changed){
        saveFile(listBN, FILE_BENHNHAN);
        cout << "Da luu thay doi" << BREAK_LINE;
    }
}

int countPKOfBN(const ListPK& listPK, const string& maBN){
    int count = 0;
    duyet(listPK, [&](const PhieuKham& k){ if(k.maBN == maBN) count++; });
    return count;
}

void deleteBN(ListBN& listBN, const ListPK& listPK){
    string ma = inputCode("Nhap Ma BN can xoa: ");
    if(findBN(listBN, ma) == nullptr){
        cout << "Khong co benh nhan nay" << BREAK_LINE;
        return;
    }
    int soPK = countPKOfBN(listPK, ma);
    if(soPK > 0){
        cout << "Benh nhan con " << soPK << " phieu kham, khong the xoa" << BREAK_LINE;
        return;
    }
    printTableIf(listBN, HEADER_BN, COL_WIDTH_BN, [&](const BenhNhan& x){ return x.maBN == ma; });
    if(!inputBool("Xac nhan xoa?")){
        cout << "Da huy" << BREAK_LINE;
        return;
    }
    removeNode(listBN, [&](const BenhNhan& b){ return b.maBN == ma; });
    saveFile(listBN, FILE_BENHNHAN);
    cout << "Da xoa benh nhan " << ma << BREAK_LINE;
}

// ====TIM KIEM======//
string toLower(string s){
    for(char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}

bool containsIgnoreCase(const string& text, const string& key){
    return toLower(text).find(toLower(key)) != string::npos;
}

void searchBNByName(const ListBN& listBN){
    string key = inputString("Nhap ten can tim: ");
    int n = printTableIf(listBN, HEADER_BN, COL_WIDTH_BN, [&](const BenhNhan& b){
        return containsIgnoreCase(b.hoTen, key);
    });
    cout << "Tim thay " << n << " benh nhan" << BREAK_LINE;
}

void searchPKByMaBN(const ListPK& listPK){
    string ma = inputCode("Nhap ma BN: ");
    int n = printTableIf(listPK, HEADER_PK, COL_WIDTH_PK, [&](const PhieuKham& k){
        return k.maBN == ma;
    });
    cout << "Tim thay " << n << " phieu kham" << BREAK_LINE;
}

void searchBNByBHYT(const ListBN& listBN){
    bool coBHYT = inputBool("Tim benh nhan CO BHYT?");
    int n = printTableIf(listBN, HEADER_BN, COL_WIDTH_BN, [&](const BenhNhan& b){
        return b.bhyt == coBHYT;
    });
    cout << "Tim thay " << n << " benh nhan" << (coBHYT ? " co" : " khong co") << " BHYT" << BREAK_LINE;
}


// ====SAP XEP======//
void sortBN(const ListBN& listBN){
    const string options[] = {"Theo ho ten (A-Z)"
                            ,"Theo ho ten (Z-A)"
                            ,"Theo nam sinh (tang dan)"
                            ,"Theo nam sinh (giam dan)"};
    int choice = showMenu("SAP XEP BENH NHAN", options, "Chon tieu chi: ");
    switch(choice){
        case 1: printSorted(listBN, HEADER_BN, COL_WIDTH_BN, [](const BenhNhan& a, const BenhNhan& b){
                    return toLower(a.hoTen) < toLower(b.hoTen);
                }); break;
        case 2: printSorted(listBN, HEADER_BN, COL_WIDTH_BN, [](const BenhNhan& a, const BenhNhan& b){
                    return toLower(a.hoTen) > toLower(b.hoTen);
                }); break;
        case 3: printSorted(listBN, HEADER_BN, COL_WIDTH_BN, [](const BenhNhan& a, const BenhNhan& b){
                    return a.namSinh < b.namSinh;
                }); break;
        case 4: printSorted(listBN, HEADER_BN, COL_WIDTH_BN, [](const BenhNhan& a, const BenhNhan& b){
                    return a.namSinh > b.namSinh;
                }); break;
    }
}

void sortPK(const ListPK& listPK){
    const string options[] = {"Theo ngay kham (cu -> moi)",
                                "Theo ngay kham (moi -> cu)",
                                "Theo tong tien (giam dan)",
                                "Theo tong tien (tang dan)"};
    int choice = showMenu("SAP XEP PHIEU KHAM", options, "Chon tieu chi: ");
    switch(choice){
        case 1: printSorted(listPK, HEADER_PK, COL_WIDTH_PK, [](const PhieuKham& a, const PhieuKham& b){
                    return a.ngayKham < b.ngayKham;
                }); break;
        case 2: printSorted(listPK, HEADER_PK, COL_WIDTH_PK, [](const PhieuKham& a, const PhieuKham& b){
                    return a.ngayKham > b.ngayKham;
                }); break;
        case 3: printSorted(listPK, HEADER_PK, COL_WIDTH_PK, [](const PhieuKham& a, const PhieuKham& b){
                    return tongTien(a) > tongTien(b);
                }); break;
        case 4: printSorted(listPK, HEADER_PK, COL_WIDTH_PK, [](const PhieuKham& a, const PhieuKham& b){
                    return tongTien(a) < tongTien(b);
                }); break;
    }
}

void requestSuccess(){
    cout << "END REQUEST !!!" << BREAK_LINE;
}

void menuBenhNhan(ListBN& listBN, const ListPK& listPK){
    const string options[] = {
        "Nhap / them benh nhan",
        "In danh sach benh nhan",
        "Sua thong tin benh nhan",
        "Xoa benh nhan",
        "Tim benh nhan theo ten",
        "Tim benh nhan theo BHYT",
        "Sap xep benh nhan"
        
    };
    int choice;
    do {
        choice = showMenu("BENH NHAN", options);
        switch(choice){
            case 1: inputListBN(listBN);
                    saveFile(listBN, FILE_BENHNHAN);
                    break;
            case 2: printTable(listBN, HEADER_BN, COL_WIDTH_BN); break;
            case 3: editBN(listBN); break;
            case 4: deleteBN(listBN, listPK); break;
            case 5: searchBNByName(listBN); break;
            case 6: searchBNByBHYT(listBN); break;
            case 7: sortBN(listBN); break;
        }
        if(choice != 0) requestSuccess();
    } while(choice != 0);
}


void editPK(ListPK& listPK, const ListBN& listBN){
    string ma = inputCode("Ma PK can sua: ");
    NodePK* p = findPK(listPK, ma);
    if(p == nullptr){
        cout << "Khong co phieu kham nay" << BREAK_LINE;
        return;
    }
    PhieuKham& k = p->data;
    const string fields[] = {"Ma BN", "Bac si", "Khoa", "Chan doan", "Ngay kham", "Tien kham", "Tien thuoc"};
    bool changed = false;
    int choice;
    do {
        printTableIf(listPK, HEADER_PK, COL_WIDTH_PK, [&](const PhieuKham& x){ return x.maPK == ma; });
        choice = showMenu("SUA PHIEU KHAM " + ma, fields, "Chon thong tin can sua: ");
        switch(choice){
            case 1: k.maBN      = inputMaBN(listBN); break;
            case 2: k.bacSi     = inputString("Bac si: ", MAX_BAC_SI); break;
            case 3: k.khoa      = inputString("Khoa", KHOA); break;
            case 4: k.chanDoan  = inputString("Chan doan: ", MAX_CHAN_DOAN); break;
            case 5: k.ngayKham  = inputNgayKham(); break;
            case 6: k.tienKham  = inputDouble("Tien kham: "); break;
            case 7: k.tienThuoc = inputDouble("Tien thuoc: "); break;
        }
        if(choice != 0) changed = true;
    } while(choice != 0);
    if(changed){
        saveFile(listPK, FILE_PHIEUKHAM);
        cout << "Da luu thay doi" << BREAK_LINE;
    }
}

void deletePK(ListPK& listPK){
    string ma = inputCode("Ma PK can xoa: ");
    if(findPK(listPK, ma) == nullptr){
        cout << "Khong co phieu kham nay" << BREAK_LINE;
        return;
    }
    printTableIf(listPK, HEADER_PK, COL_WIDTH_PK, [&](const PhieuKham& x){ return x.maPK == ma; });
    if(!inputBool("Xac nhan xoa?")){
        cout << "Da huy" << BREAK_LINE;
        return;
    }
    removeNode(listPK, [&](const PhieuKham& k){ return k.maPK == ma; });
    saveFile(listPK, FILE_PHIEUKHAM);
    cout << "Da xoa phieu kham " << ma << BREAK_LINE;
}

void menuPhieuKham(ListPK& listPK, const ListBN& listBN){
    const string options[] = {
        "Nhap / them phieu kham",
        "In danh sach phieu kham",
        "Sua thong tin phieu kham",
        "Xoa phieu kham",
        "Tim phieu kham theo ma BN",
        "Sap xep phieu kham"
    };
    int choice;
    do {
        choice = showMenu("PHIEU KHAM", options);
        switch(choice){
            case 1: inputListPK(listPK, listBN);
                    saveFile(listPK, FILE_PHIEUKHAM);
                    break;
            case 2: printTable(listPK, HEADER_PK, COL_WIDTH_PK); break;
            case 3: editPK(listPK, listBN); break;
            case 4: deletePK(listPK); break;
            case 5: searchPKByMaBN(listPK); break;
            case 6: sortPK(listPK); break;
        }
        if(choice != 0) requestSuccess();
    } while(choice != 0);
}


void printReportLine(const string& label, const string& value){
    cout << left << setw(32) << label << ": " << value << BREAK_LINE;
}

// ====TONG / TRUNG BINH / DEM======//

// nhap khoang ngay, nhap nguoc thi tu doi cho
void inputKhoangNgay(int& tuNgay, int& denNgay){
    tuNgay  = inputDate("Tu ngay");
    denNgay = inputDate("Den ngay");
    if(tuNgay > denNgay) swapItem(tuNgay, denNgay);
}

// so ngay tu 01/01/MIN_YEAR den ngay date (yyyyMMdd)
// khong dung mktime vi tren Windows mktime khong ho tro ngay truoc 1970
int toDayNumber(int date){
    int y = date / 10000;
    int m = date / 100 % 100;
    int d = date % 100;
    int days = d;
    for(int i = MIN_YEAR; i < y; i++) days += isLeapYear(i) ? 366 : 365; // cac nam truoc
    for(int i = 1; i < m; i++) days += daysInMonth(i, y);                // cac thang truoc trong nam
    return days;
}

// so ngay tu tuNgay den denNgay, tinh ca 2 dau
int soNgayGiua(int tuNgay, int denNgay){
    return toDayNumber(denNgay) - toDayNumber(tuNgay) + 1;
}

// tong 1 loai tien (getTien) cua 1 benh nhan
template <class F>
double tongTienBN(const ListPK& listPK, const string& maBN, F getTien){
    return sumOf(listPK, [&](const PhieuKham& k){ return k.maBN == maBN ? getTien(k) : 0.0; });
}

// doanh thu cac phieu kham trong [tuNgay, denNgay]
double doanhThuKhoang(const ListPK& listPK, int tuNgay, int denNgay){
    return sumOf(listPK, [&](const PhieuKham& k){
        return k.ngayKham >= tuNgay && k.ngayKham <= denNgay ? tongTien(k) : 0.0; });
}

void menuTongTBDem(const ListBN& listBN, const ListPK& listPK){
    const string options[] = {
        "Dem so benh nhan",
        "Dem so benh nhan co BHYT",
        "Dem so benh nhan kham trong ngay",
        "Tong tien kham cua 1 benh nhan",
        "Tong tien thuoc cua 1 benh nhan",
        "Tong tien kham + thuoc cua 1 benh nhan",
        "Doanh thu trong khoang ngay",
        "Doanh thu trong ngay",
        "Doanh thu trung binh / ngay (trong khoang ngay)",
        "Tien kham trung binh / benh nhan",
        "Tien thuoc trung binh / benh nhan",
        "Tien kham trung binh / lan kham cua tung benh nhan"
    };
    int soBN = size(listBN);
    int choice;
    do {
        choice = showMenu("TONG / TRUNG BINH / DEM", options, "Chon yeu cau: ");
        switch(choice){
            case 1: printReportLine("So benh nhan", to_string(soBN)); break;
            case 2: printReportLine("So benh nhan co BHYT",
                        to_string(countIf(listBN, [](const BenhNhan& b){ return b.bhyt; }))); break;
            case 3: {
                int ngay = inputDate("Ngay kham");
                // 1 benh nhan kham nhieu lan trong ngay van chi dem 1
                int n = countIf(listBN, [&](const BenhNhan& b){
                    return search(listPK, [&](const PhieuKham& k){
                        return k.maBN == b.maBN && k.ngayKham == ngay;
                    }) != nullptr;
                });
                printReportLine("So benh nhan kham ngay " + formatDate(ngay), to_string(n));
                break;
            }
            case 4: {
                string ma = inputMaBN(listBN);
                printReportLine("Tong tien kham " + ma,
                    formatMoney(tongTienBN(listPK, ma, [](const PhieuKham& k){ return k.tienKham; })));
                break;
            }
            case 5: {
                string ma = inputMaBN(listBN);
                printReportLine("Tong tien thuoc " + ma,
                    formatMoney(tongTienBN(listPK, ma, [](const PhieuKham& k){ return k.tienThuoc; })));
                break;
            }
            case 6: {
                string ma = inputMaBN(listBN);
                printReportLine("Tong tien kham + thuoc " + ma,
                    formatMoney(tongTienBN(listPK, ma, [](const PhieuKham& k){ return tongTien(k); })));
                break;
            }
            case 7: {
                int tuNgay, denNgay;
                inputKhoangNgay(tuNgay, denNgay);
                printReportLine("Doanh thu " + formatDate(tuNgay) + " - " + formatDate(denNgay),
                    formatMoney(doanhThuKhoang(listPK, tuNgay, denNgay)));
                break;
            }
            case 8: {
                int ngay = inputDate("Ngay");
                printReportLine("Doanh thu ngay " + formatDate(ngay),
                    formatMoney(doanhThuKhoang(listPK, ngay, ngay)));
                break;
            }
            case 9: {
                int tuNgay, denNgay;
                inputKhoangNgay(tuNgay, denNgay);
                int soNgay = soNgayGiua(tuNgay, denNgay);
                printReportLine("So ngay", to_string(soNgay));
                printReportLine("Doanh thu trung binh / ngay",
                    formatMoney(doanhThuKhoang(listPK, tuNgay, denNgay) / soNgay));
                break;
            }
            case 10: printReportLine("Tien kham trung binh / benh nhan",
                        formatMoney(soBN > 0 ? sumOf(listPK, [](const PhieuKham& k){ return k.tienKham; }) / soBN : 0)); break;
            case 11: printReportLine("Tien thuoc trung binh / benh nhan",
                        formatMoney(soBN > 0 ? sumOf(listPK, [](const PhieuKham& k){ return k.tienThuoc; }) / soBN : 0)); break;
            case 12:
                duyet(listBN, [&](const BenhNhan& b){
                    int soLan = countPKOfBN(listPK, b.maBN);
                    double tong = tongTienBN(listPK, b.maBN, [](const PhieuKham& k){ return k.tienKham; });
                    printReportLine(b.maBN + " - " + b.hoTen,
                        soLan > 0 ? formatMoney(tong / soLan) + " (" + to_string(soLan) + " lan)" : "Chua kham");
                });
                break;
        }
        if(choice != 0) requestSuccess();
    } while(choice != 0);
}

// ====THONG KE THEO DIEU KIEN======//

// 1. so benh nhan theo gioi tinh
void thongKeGioiTinh(const ListBN& listBN){
    for(const string& gt : GIOI_TINH)
        printReportLine(gt, to_string(countIf(listBN, [&](const BenhNhan& b){ return b.gioiTinh == gt; })));
}

// 2. so benh nhan theo nhom tuoi
void thongKeNhomTuoi(const ListBN& listBN){
    int nam = getCurrentYear();
    printReportLine("Duoi 18 tuoi", to_string(countIf(listBN, [&](const BenhNhan& b){
        return nam - b.namSinh < 18; })));
    printReportLine("Tu 18 den 60 tuoi", to_string(countIf(listBN, [&](const BenhNhan& b){
        return nam - b.namSinh >= 18 && nam - b.namSinh <= 60; })));
    printReportLine("Tren 60 tuoi", to_string(countIf(listBN, [&](const BenhNhan& b){
        return nam - b.namSinh > 60; })));
}

// 3. so phieu va doanh thu theo khoa
void thongKeKhoa(const ListPK& listPK){
    for(const string& khoa : KHOA){
        int n = countIf(listPK, [&](const PhieuKham& k){ return k.khoa == khoa; });
        double tien = sumOf(listPK, [&](const PhieuKham& k){ return k.khoa == khoa ? tongTien(k) : 0.0; });
        printReportLine(khoa, to_string(n) + " phieu, " + formatMoney(tien));
    }
}
// 4. so phieu va doanh thu tung thang cua 1 nam
void thongKeThang(const ListPK& listPK){
    int nam = inputInt("Nam can thong ke: ", MIN_YEAR, getCurrentYear());
    for(int thang = 1; thang <= 12; thang++){
        int yyyyMM = nam * 100 + thang;
        int n = countIf(listPK, [&](const PhieuKham& k){ return k.ngayKham / 100 == yyyyMM; });
        double tien = sumOf(listPK, [&](const PhieuKham& k){
            return k.ngayKham / 100 == yyyyMM ? tongTien(k) : 0.0; });
        printReportLine("Thang " + to_string(thang), to_string(n) + " phieu, " + formatMoney(tien));
    }
}

// 5. so lan kham va tong chi phi cua tung benh nhan
void thongKeBenhNhan(const ListBN& listBN, const ListPK& listPK){
    NodeBN* p = listBN.head;
    while(p != nullptr){
        string ma = p->data.maBN;
        int n = countPKOfBN(listPK, ma);
        double tien = sumOf(listPK, [&](const PhieuKham& k){ return k.maBN == ma ? tongTien(k) : 0.0; });
        printReportLine(ma + " - " + p->data.hoTen, to_string(n) + " lan, " + formatMoney(tien));
        p = p->next;
    }
}

// 6. phieu kham trong khoang ngay
void thongKeKhoangNgay(const ListPK& listPK){
    int tuNgay  = inputDate("Tu ngay");
    int denNgay = inputDate("Den ngay");
    if(tuNgay > denNgay) swapItem(tuNgay, denNgay);
    int n = printTableIf(listPK, HEADER_PK, COL_WIDTH_PK, [&](const PhieuKham& k){
        return k.ngayKham >= tuNgay && k.ngayKham <= denNgay; });
    double tien = sumOf(listPK, [&](const PhieuKham& k){
        return k.ngayKham >= tuNgay && k.ngayKham <= denNgay ? tongTien(k) : 0.0; });
    printReportLine("So phieu kham", to_string(n));
    printReportLine("Doanh thu", formatMoney(tien));
}

// Yeu cau thong ke theo dieu kien.
void thongKeDieuKien(const ListBN& listBN, const ListPK& listPK){
    const string options[] = {
        "So benh nhan theo gioi tinh",
        "So benh nhan theo nhom tuoi",
        "So phieu / doanh thu theo khoa",
        "So phieu / doanh thu theo thang",
        "So lan kham / chi phi theo benh nhan",
        "Phieu kham trong khoang ngay"
    };
    int choice;
    do {
        choice = showMenu("THONG KE THEO DIEU KIEN", options, "Chon loai thong ke: ");
        switch(choice){
            case 1: thongKeGioiTinh(listBN); break;
            case 2: thongKeNhomTuoi(listBN); break;
            case 3: thongKeKhoa(listPK); break;
            case 4: thongKeThang(listPK); break;
            case 5: thongKeBenhNhan(listBN, listPK); break;
            case 6: thongKeKhoangNgay(listPK); break;
        }
        if(choice != 0) requestSuccess();
    } while(choice != 0);
}


// tim phan tu lon nhat / nho nhat
void menuMaxMin(const ListBN& listBN, const ListPK& listPK){
    const string options[] = {
        "Benh nhan lon tuoi nhat",
        "Benh nhan tre tuoi nhat",
        "Phieu kham co tong tien cao nhat",
        "Phieu kham co tong tien thap nhat",
        "Phieu kham gan day nhat",
        "Phieu kham lau nhat"
    };
    int choice;
    do {
        choice = showMenu("LON NHAT / NHO NHAT", options);
        switch(choice){
            case 1: printBest(listBN, HEADER_BN, COL_WIDTH_BN, [](const BenhNhan& a, const BenhNhan& b){
                        return a.namSinh < b.namSinh;
                    }); break;
            case 2: printBest(listBN, HEADER_BN, COL_WIDTH_BN, [](const BenhNhan& a, const BenhNhan& b){
                        return a.namSinh > b.namSinh;
                    }); break;
            case 3: printBest(listPK, HEADER_PK, COL_WIDTH_PK, [](const PhieuKham& a, const PhieuKham& b){
                        return a.tienKham + a.tienThuoc > b.tienKham + b.tienThuoc;
                    }); break;
            case 4: printBest(listPK, HEADER_PK, COL_WIDTH_PK, [](const PhieuKham& a, const PhieuKham& b){
                        return a.tienKham + a.tienThuoc < b.tienKham + b.tienThuoc;
                    }); break;
            case 5: printBest(listPK, HEADER_PK, COL_WIDTH_PK, [](const PhieuKham& a, const PhieuKham& b){
                        return a.ngayKham > b.ngayKham;
                    }); break;
            case 6: printBest(listPK, HEADER_PK, COL_WIDTH_PK, [](const PhieuKham& a, const PhieuKham& b){
                        return a.ngayKham < b.ngayKham;
                    }); break;
        }
        if(choice != 0) requestSuccess();
    } while(choice != 0);
}

int main(int argc, const char * argv[]) {
  
    // khoi tao danh sach.
    ListBN listBN;
    ListPK listPK;
    init(listBN);
    init(listPK);
    // xem cac file nhu 1 loai database de luu tru du lieu cua phong kham. Moi file luu tru 1 loai doi tuong.
    loadAll(listBN, listPK); // LOAD TU FILE LEN.
    
    // root menu
    const string options[] = {
        "Quan ly benh nhan",
        "Quan ly phieu kham",
        "Tim lon nhat / nho nhat",
        "Tong / trung binh / dem",
        "Thong ke theo dieu kien"
    };
    int choice;
    do {
        choice = showMenu("QUAN LY PHONG KHAM", options);
        switch(choice){
            // Nhap, in danh sach doi tuong, doc va luu file
            // Them ( dung chung chuc nang nhap danh sach), sua xoa doi tuong.
            // Tim kiem doi tuong.
            // Sap xep doi tuong.
            case 1: menuBenhNhan(listBN, listPK); break;
            case 2: menuPhieuKham(listPK, listBN); break;
            // Tim phan tu lon nhat, nho nhat
            case 3: menuMaxMin(listBN, listPK); break;
            // Tinh tong, trung binh, dem
            case 4: menuTongTBDem(listBN, listPK); break;
            // Thong ke theo dieu kien
            case 5: thongKeDieuKien(listBN, listPK); break;
        }
    } while(choice != 0);

    clearList(listBN);
    clearList(listPK);
    cout << "KET THUC CHUONG TRINH!" << BREAK_LINE;
    
    return EXIT_SUCCESS;
}

