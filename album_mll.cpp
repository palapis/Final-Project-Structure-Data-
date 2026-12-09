#include "album_mll.h"
#include <ostream>

Album* createParent(const InfoAlbum& info) {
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
    int seconds = totalSeconds % 60;
    return std::to_string(totalSeconds / 60) + ":" +
           (seconds < 10 ? "0" : "") + std::to_string(seconds);
}

Lagu* createChild(const InfoLagu& info) {
    return new Lagu{info, nullptr};
}

Lagu* findChild(const ListAlbum& list, int idAlbum, int idLagu) {
    Album* parent = findParent(list, idAlbum);
    if (parent == nullptr) return nullptr;
    for (Lagu* p = parent->firstChild; p != nullptr; p = p->next) {
        if (p->data.id == idLagu) return p;
    }
    return nullptr;
}

bool insertChild(ListAlbum& list, int idAlbum, Lagu* baru) {
    if (baru == nullptr) return false;
    Album* parent = findParent(list, idAlbum);
    if (parent == nullptr || findChild(list, idAlbum, baru->data.id) != nullptr) {
        delete baru;
        return false;
    }
    if (parent->firstChild == nullptr) parent->firstChild = baru;
    else {
        Lagu* akhir = parent->firstChild;
        while (akhir->next != nullptr) akhir = akhir->next;
        akhir->next = baru;
    }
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

void printChild(const ListAlbum& list, int idAlbum, std::ostream& out) {
    Album* parent = findParent(list, idAlbum);
    if (parent == nullptr) {
        out << "Album not found.\n";
        return;
    }
    if (parent->firstChild == nullptr) {
        out << "  No songs yet.\n";
        return;
    }
    for (Lagu* p = parent->firstChild; p != nullptr; p = p->next) {
        out << "  [" << p->data.id << "] " << p->data.judul
            << " - " << formatDuration(p->data.durasiDetik) << "\n";
    }
}

void printAll(const ListAlbum& list, std::ostream& out) {
    if (list.first == nullptr) {
        out << "Album list is empty.\n";
        return;
    }
    for (Album* p = list.first; p != nullptr; p = p->next) {
        out << "[" << p->data.id << "] " << p->data.judul
            << " - " << p->data.artis << " (" << p->data.tahun << ")\n";
        printChild(list, p->data.id, out);
    }
}

void clearList(ListAlbum& list) {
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
