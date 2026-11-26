#ifndef PERPUSTAKAAN_H
#define PERPUSTAKAAN_H

#include <iostream>
#include <string>
using namespace std;

// ============================================================
//  KONSTANTA LAYANAN
// ============================================================
const int MASA_PINJAM    = 7;
const int BATAS_SISWA    = 3;
const int BATAS_GURU     = 5;
const int DENDA_PER_HARI = 500;

// ============================================================
//  STRUCT DATE
// ============================================================
struct Date {
    int d;
    int m;
    int y;
};

// ============================================================
//  QUEUE — DAFTAR TUNGGU
// ============================================================
struct NodeAntrean {
    int idAnggota;
    NodeAntrean* next;
};

struct Antrean {
    NodeAntrean* front;
    NodeAntrean* rear;
};

// ============================================================
//  BST — DATA BUKU
// ============================================================
struct Buku {
    int id;
    int stok;
    int dipinjam;
    string judul;
    string pengarang;
    Antrean antrean;
    Buku* left;
    Buku* right;
};

// ============================================================
//  MLL — TRANSAKSI
// ============================================================
struct Transaksi {
    int idTransaksi;
    int idBuku;
    int denda;
    Date tglPinjam;
    Date tglJatuhTempo;
    Date tglKembali;
    bool sudahKembali;
    bool dendaLunas;
    Transaksi* next;
};

// ============================================================
//  MLL — ANGGOTA
// ============================================================
struct Anggota {
    int id;
    string nama;
    string jenis;
    bool aktif;
    Transaksi* headTransaksi;
    Anggota* next;
};

// ============================================================
//  STACK — RIWAYAT AKSI
// ============================================================
struct Aksi {
    string jenis;
    int idAnggota;
    int idBuku;
    int idTransaksi;
    Aksi* next;
};

struct Stack {
    Aksi* top;
};

// ============================================================
//  GLOBAL DATA
// ============================================================
extern Buku*    rootBuku;
extern Anggota* headAnggota;
extern Stack    stackAksi;
extern int      lastIdTrx;

// ============================================================
//  FUNGSI DATE
// ============================================================
int  daysInMonth(int m, int y);
int  dateToDays(Date dt);
Date daysToDate(int total);
Date addDays(Date dt, int n);
int  diffDays(Date a, Date b);
void printDate(Date dt);
Date inputDate();

// ============================================================
//  FUNGSI QUEUE
// ============================================================
void initAntrean(Antrean& q);
void enqueue(Antrean& q, int id);
int  dequeue(Antrean& q);
bool isEmptyAntrean(Antrean& q);

// ============================================================
//  FUNGSI BST BUKU
// ============================================================
Buku* tambahBuku(Buku* root, int id, string judul, string pengarang, int stok);
Buku* cariBuku(Buku* root, int id);
void  tampilBuku(Buku* root);
void  hapusBuku(Buku* root, int id);

// ============================================================
//  FUNGSI MLL ANGGOTA
// ============================================================
Anggota* tambahAnggota(Anggota* head, int id, string nama, string jenis);
Anggota* cariAnggota(Anggota* head, int id);
void     tampilAnggota(Anggota* head);

// ============================================================
//  FUNGSI STACK
// ============================================================
void  initStack(Stack& s);
void  push(Stack& s, string jenis, int idAnggota, int idBuku, int idTransaksi);
Aksi* pop(Stack& s);
bool  isEmptyStack(Stack& s);

// ============================================================
//  LOGIKA PEMINJAMAN
// ============================================================
void pinjam(int idAnggota, int idBuku, Date tgl);
void kembalikan(int idAnggota, int idBuku, Date tgl);
void undo();

// ============================================================
//  LAPORAN
// ============================================================
void laporanTerlambat(Date tgl);
void totalDenda();

#endif