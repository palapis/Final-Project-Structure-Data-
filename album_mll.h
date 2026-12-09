#ifndef ALBUM_MLL_H
#define ALBUM_MLL_H

#include <iosfwd>
#include <string>

struct InfoAlbum {
    int id;
    std::string judul;
    std::string artis;
    int tahun;
};

struct InfoLagu {
    int id;
    std::string judul;
    int durasiDetik;
};

struct Lagu {
    InfoLagu data;
    Lagu* next;
};

struct Album {
    InfoAlbum data;
    Album* next;
    Lagu* firstChild;
};

struct ListAlbum {
    Album* first = nullptr;
};

// Saat insert gagal (ID duplikat/parent tidak ditemukan), node baru dibebaskan
Album* createParent(const InfoAlbum& info);
bool insertParent(ListAlbum& list, Album* baru);
Album* findParent(const ListAlbum& list, int id);
bool deleteParent(ListAlbum& list, int id);
void printParent(const ListAlbum& list, std::ostream& out);

std::string formatDuration(int totalSeconds);
Lagu* createChild(const InfoLagu& info);
bool insertChild(ListAlbum& list, int idAlbum, Lagu* baru);
Lagu* findChild(const ListAlbum& list, int idAlbum, int idLagu);
bool deleteChild(ListAlbum& list, int idAlbum, int idLagu);
void printChild(const ListAlbum& list, int idAlbum, std::ostream& out);
void printAll(const ListAlbum& list, std::ostream& out);
void clearList(ListAlbum& list);

#endif
