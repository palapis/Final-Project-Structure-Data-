#include "album_mll.h"
#include "bst.h"
#include <climits>
#include <iostream>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
std::string trim(const std::string& text) {
    const std::string whitespace = std::string(" \t\n\v\f") + char(13);
    const auto first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) return "";
    return text.substr(first, text.find_last_not_of(whitespace) - first + 1);
}

bool bacaAngka(const std::string& label, int& nilai) {
    std::string baris;
    while (true) {
        std::cout << label;
        if (!std::getline(std::cin, baris)) return false;
        std::istringstream input(baris);
        char sisa;
        if ((input >> nilai) && !(input >> sisa)) return true;
        std::cout << "Enter a valid integer.\n";
    }
}

bool bacaTeks(const std::string& label, std::string& hasil) {
    while (true) {
        std::cout << label;
        if (!std::getline(std::cin, hasil)) return false;
        hasil = trim(hasil);
        if (!hasil.empty()) return true;
        std::cout << "Text cannot be empty.\n";
    }
}

bool bacaDurasi(int& totalSeconds) {
    static const std::regex format(R"(^([0-9]+):([0-5][0-9])$)");
    std::string baris;
    while (true) {
        std::cout << "Duration (M:SS): ";
        if (!std::getline(std::cin, baris)) return false;
        std::smatch bagian;
        baris = trim(baris);
        if (std::regex_match(baris, bagian, format)) {
            try {
                long long menit = std::stoll(bagian[1].str());
                int detik = std::stoi(bagian[2].str());
                if (menit <= (INT_MAX - detik) / 60 && menit * 60 + detik > 0) {
                    totalSeconds = static_cast<int>(menit * 60 + detik);
                    return true;
                }
            } catch (const std::out_of_range&) {
                // Durasi yang melebihi batas integer diminta ulang.
            }
        }
        std::cout << "Enter duration as M:SS (e.g. 3:15), greater than zero.\n";
    }
}

void isiDemo(ListAlbum& daftar) {
    if (daftar.first != nullptr) {
        std::cout << "Sample data can only be loaded when the list is empty.\n";
        return;
    }
    insertParent(daftar, createParent({1, "Sky", "Nara", 2024}));
    insertParent(daftar, createParent({2, "Earth", "Sora", 2025}));
    insertParent(daftar, createParent({3, "Ocean", "Mira", 2026}));
    insertChild(daftar, 1, createChild({11, "Dawn", 145}));
    insertChild(daftar, 1, createChild({12, "Noon", 208}));
    insertChild(daftar, 2, createChild({21, "Rain", 180}));
    insertChild(daftar, 2, createChild({22, "Rainbow", 220}));
    insertChild(daftar, 2, createChild({23, "Night", 195}));
    std::cout << "Sample data loaded: 3 albums and 5 songs.\n";
}

void menu() {
    std::cout << "\n=== MLL MUSIC ALBUMS AND SONGS ===\n"
              << "1. Manage albums\n"
              << "2. Manage songs\n"
              << "3. Show all\n"
              << "4. Load sample data (3 albums, 5 songs)\n"
              << "5. Song index (BST)\n"
              << "0. Exit\n";
}

bool menuAlbum(ListAlbum& daftar) {
    int pilihan, idAlbum;
    while (true) {
        std::cout << "\n--- MANAGE ALBUMS ---\n"
                  << "1. Add album\n2. Delete album\n3. Find album\n"
                  << "4. Show albums\n0. Back\n";
        if (!bacaAngka("Album option: ", pilihan)) return false;
        if (pilihan == 0) return true;
        if (pilihan == 4) { printParent(daftar, std::cout); continue; }
        if (pilihan < 1 || pilihan > 4) {
            std::cout << "Invalid option.\n";
            continue;
        }
        if (!bacaAngka("Album ID: ", idAlbum)) return false;
        if (pilihan == 1) {
            if (idAlbum <= 0) {
                std::cout << "Album ID must be positive.\n";
                continue;
            }
            if (findParent(daftar, idAlbum) != nullptr) {
                std::cout << "Album ID already exists.\n";
                continue;
            }
            InfoAlbum info{idAlbum, "", "", 0};
            if (!bacaTeks("Album title: ", info.judul) ||
                !bacaTeks("Artist: ", info.artis) ||
                !bacaAngka("Release year: ", info.tahun)) return false;
            if (info.tahun <= 0) {
                std::cout << "Release year must be positive.\n";
                continue;
            }
            std::cout << (insertParent(daftar, createParent(info)) ?
                          "Album added.\n" : "Album ID already exists.\n");
        } else if (pilihan == 2) {
            std::cout << (deleteParent(daftar, idAlbum) ?
                          "Album and its songs deleted.\n" : "Album not found.\n");
        } else {
            Album* p = findParent(daftar, idAlbum);
            if (p == nullptr) std::cout << "Album not found.\n";
            else std::cout << "Found: " << p->data.judul << " - " << p->data.artis
                           << " (" << p->data.tahun << ")\n";
        }
    }
}

bool menuLagu(ListAlbum& daftar) {
    int pilihan, idAlbum, idLagu;
    while (true) {
        std::cout << "\n--- MANAGE SONGS ---\n"
                  << "1. Add song\n2. Delete song\n3. Find song\n"
                  << "4. Show songs by album\n0. Back\n";
        if (!bacaAngka("Song option: ", pilihan)) return false;
        if (pilihan == 0) return true;
        if (pilihan < 1 || pilihan > 4) {
            std::cout << "Invalid option.\n";
            continue;
        }
        if (!bacaAngka("Album ID: ", idAlbum)) return false;
        if (pilihan == 4) { printChild(daftar, idAlbum, std::cout); continue; }
        if (pilihan == 1 && findParent(daftar, idAlbum) == nullptr) {
            std::cout << "Album not found.\n";
            continue;
        }
        if (!bacaAngka("Song ID: ", idLagu)) return false;
        if (pilihan == 1) {
            if (idLagu <= 0) {
                std::cout << "Song ID must be positive.\n";
                continue;
            }
            if (findChild(daftar, idAlbum, idLagu) != nullptr) {
                std::cout << "Song ID already exists in this album.\n";
                continue;
            }
            InfoLagu info{idLagu, "", 0};
            if (!bacaTeks("Song title: ", info.judul) ||
                !bacaDurasi(info.durasiDetik)) return false;
            std::cout << (insertChild(daftar, idAlbum, createChild(info)) ?
                          "Song added.\n" : "Song ID already exists in this album.\n");
        } else if (pilihan == 2) {
            std::cout << (deleteChild(daftar, idAlbum, idLagu) ?
                          "Song deleted.\n" : "Song or album not found.\n");
        } else {
            Lagu* p = findChild(daftar, idAlbum, idLagu);
            if (p == nullptr) std::cout << "Song or album not found.\n";
            else std::cout << "Found: " << p->data.judul
                           << " (" << formatDuration(p->data.durasiDetik) << ")\n";
        }
    }
}
bool menuBST(ListAlbum& daftar) {
    int pilihan, albumId, songId;
    while (true) {
        std::cout << "\n--- SONG INDEX (BST) ---\n"
                  << "1. Find song (BST)\n2. In-order\n3. Pre-order\n4. Post-order\n"
                  << "5. Reverse in-order\n6. Lowest/highest key\n"
                  << "7. Node count and tree height\n8. Delete song (MLL + BST)\n0. Back\n";
        if (!bacaAngka("BST option: ", pilihan)) return false;
        if (pilihan == 0) return true;
        if (pilihan == 1 || pilihan == 8) {
            if (!bacaAngka("Album ID: ", albumId) || !bacaAngka("Song ID: ", songId)) return false;
            if (pilihan == 8) {
                std::cout << (deleteChild(daftar, albumId, songId) ?
                              "Song deleted from MLL and BST.\n" : "Song or album not found.\n");
            } else {
                const BstNode* found = findBST(daftar.songIndex, albumId, songId);
                if (found == nullptr) std::cout << "Song not found in BST.\n";
                else std::cout << "BST found: " << found->song->data.judul << " ("
                               << formatDuration(found->song->data.durasiDetik) << ")\n";
            }
        } else if (pilihan >= 2 && pilihan <= 5) {
            const Traversal orders[]{Traversal::InOrder, Traversal::PreOrder,
                                     Traversal::PostOrder, Traversal::ReverseInOrder};
            const char* names[]{"In-order:", "Pre-order:", "Post-order:", "Reverse in-order:"};
            std::cout << names[pilihan - 2] << '\n';
            if (daftar.songIndex == nullptr) std::cout << "Song index is empty.\n";
            else printBST(daftar.songIndex, orders[pilihan - 2], std::cout);
        } else if (pilihan == 6) {
            const BstNode* low = minBST(daftar.songIndex);
            const BstNode* high = maxBST(daftar.songIndex);
            if (low == nullptr) std::cout << "Song index is empty.\n";
            else std::cout << "Lowest key: (" << low->albumId << ", " << low->songId << ")\n"
                           << "Highest key: (" << high->albumId << ", " << high->songId << ")\n";
        } else if (pilihan == 7) {
            std::cout << "BST nodes: " << countBST(daftar.songIndex) << '\n'
                      << "BST height: " << heightBST(daftar.songIndex) << '\n';
        } else std::cout << "Invalid option.\n";
    }
}
} 

int main() {
    ListAlbum daftar;
    int pilihan;
    while (true) {
        menu();
        if (!bacaAngka("Option: ", pilihan) || pilihan == 0) break;
        if (pilihan == 1 && !menuAlbum(daftar)) break;
        else if (pilihan == 2 && !menuLagu(daftar)) break;
        else if (pilihan == 3) printAll(daftar, std::cout);
        else if (pilihan == 4) isiDemo(daftar);
        else if (pilihan == 5) { if (!menuBST(daftar)) break; }
        else if (pilihan < 1 || pilihan > 5) std::cout << "Invalid option.\n";
    }
    clearList(daftar);
    std::cout << "Program finished.\n";
    return 0;
}
