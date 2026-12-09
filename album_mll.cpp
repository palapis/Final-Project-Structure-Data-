#include "album_mll.h"
#include "bst.h"
#include <ostream>

Album* createParent(const InfoAlbum& info) {
    if (info.id <= 0 || info.tahun <= 0) return nullptr;
    return new Album{info, nullptr, nullptr};
}

Album* findParent(const ListAlbum& list, int id) {
    for (Album* p = list.first; p != nullptr; p = p->next) {
        if (p->data.id == id) return p;
    }
    return nullptr;
}

bool insertParent(ListAlbum& list, Album* baru) {
    if (baru == nullptr) return false;
    if (findParent(list, baru->data.id) != nullptr) {
        delete baru;
        return false;
    }
    if (list.first == nullptr) list.first = baru;
    else {
        Album* akhir = list.first;
        while (akhir->next != nullptr) akhir = akhir->next;
        akhir->next = baru;
    }
    return true;
}

std::string formatDuration(int totalSeconds) {
    const long long magnitude = totalSeconds < 0 ? -static_cast<long long>(totalSeconds) : totalSeconds;
    const long long seconds = magnitude % 60;
    return (totalSeconds < 0 ? "-" : "") + std::to_string(magnitude / 60) + ":" +
           (seconds < 10 ? "0" : "") + std::to_string(seconds);
}

Lagu* createChild(const InfoLagu& info) {
    if (info.id <= 0 || info.durasiDetik <= 0) return nullptr;
    return new Lagu{info, nullptr};
}

Lagu* findChild(const ListAlbum& list, int idAlbum, int idLagu) {
    const BstNode* entry = findBST(list.songIndex, idAlbum, idLagu);
    return entry == nullptr ? nullptr : entry->song;
}

bool insertChild(ListAlbum& list, int idAlbum, Lagu* baru) {
    if (baru == nullptr) return false;
    Album* parent = findParent(list, idAlbum);
    if (parent == nullptr) {
        delete baru;
        return false;
    }
    try {
        if (!insertBST(list.songIndex, idAlbum, baru->data.id, baru)) {
            delete baru;
            return false;
        }
    } catch (...) {
        delete baru;
        throw;
    }
    Lagu** tautan = &parent->firstChild;
    while (*tautan != nullptr) tautan = &(*tautan)->next;
    *tautan = baru;
    return true;
}

bool deleteChild(ListAlbum& list, int idAlbum, int idLagu) {
    Album* parent = findParent(list, idAlbum);
    if (parent == nullptr) return false;
    Lagu** tautan = &parent->firstChild;
    while (*tautan != nullptr && (*tautan)->data.id != idLagu) {
        tautan = &(*tautan)->next;
    }
    if (*tautan == nullptr) return false;
    Lagu* hapus = *tautan;
    deleteBST(list.songIndex, idAlbum, idLagu);
    *tautan = hapus->next;
    delete hapus;
    return true;
}

bool deleteParent(ListAlbum& list, int id) {
    Album** tautan = &list.first;
    while (*tautan != nullptr && (*tautan)->data.id != id) {
        tautan = &(*tautan)->next;
    }
    if (*tautan == nullptr) return false;
    Album* hapus = *tautan;
    *tautan = hapus->next;
    Lagu* anak = hapus->firstChild;
    while (anak != nullptr) {
        Lagu* berikutnya = anak->next;
        deleteBST(list.songIndex, id, anak->data.id);
        delete anak;
        anak = berikutnya;
    }
    delete hapus;
    return true;
}

void printParent(const ListAlbum& list, std::ostream& out) {
    if (list.first == nullptr) {
        out << "Album list is empty.\n";
        return;
    }
    for (Album* p = list.first; p != nullptr; p = p->next) {
        out << "[" << p->data.id << "] " << p->data.judul
            << " - " << p->data.artis << " (" << p->data.tahun << ")\n";
    }
}

namespace {
void printSongs(const Album* parent, std::ostream& out) {
    if (parent->firstChild == nullptr) {
        out << "  No songs yet.\n";
        return;
    }
    for (Lagu* p = parent->firstChild; p != nullptr; p = p->next) {
        out << "  [" << p->data.id << "] " << p->data.judul
            << " - " << formatDuration(p->data.durasiDetik) << "\n";
    }
}
} // namespace

void printChild(const ListAlbum& list, int idAlbum, std::ostream& out) {
    Album* parent = findParent(list, idAlbum);
    if (parent == nullptr) out << "Album not found.\n";
    else printSongs(parent, out);
}

void printAll(const ListAlbum& list, std::ostream& out) {
    if (list.first == nullptr) {
        out << "Album list is empty.\n";
        return;
    }
    for (Album* p = list.first; p != nullptr; p = p->next) {
        out << "[" << p->data.id << "] " << p->data.judul
            << " - " << p->data.artis << " (" << p->data.tahun << ")\n";
        printSongs(p, out);
    }
}

void clearList(ListAlbum& list) {
    clearBST(list.songIndex);
    while (list.first != nullptr) {
        Album* p = list.first;
        list.first = p->next;
        Lagu* lagu = p->firstChild;
        while (lagu != nullptr) {
            Lagu* berikutnya = lagu->next;
            delete lagu;
            lagu = berikutnya;
        }
        delete p;
    }
}

ListAlbum::~ListAlbum() {
    clearList(*this);
}
