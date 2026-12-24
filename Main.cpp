#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include "AudioTrack.h"
#include "Book.h"
#include "DVD.h"
#include "Inventory.h"

namespace {
struct InputClosed {};

std::string readLine(const std::string& prompt) {
    std::cout << prompt << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw InputClosed();
    }
    const auto first = line.find_first_not_of(" \t\r");
    if (first == std::string::npos) {
        return "";
    }
    const auto last = line.find_last_not_of(" \t\r");
    return line.substr(first, last - first + 1);
}

int readInt(const std::string& prompt, int minimum) {
    while (true) {
        const std::string text = readLine(prompt);
        try {
            std::size_t used = 0;
            const int value = std::stoi(text, &used);
            if (used == text.size() && value >= minimum) {
                return value;
            }
        } catch (const std::logic_error&) {
        }
        std::cout << "Vui long nhap so nguyen >= " << minimum << ".\n";
    }
}

void addMenu(Inventory& inventory) {
    const int type = readInt("Loai (1=Sach, 2=DVD, 3=Nhac): ", 1);
    if (type > 3) {
        std::cout << "Loai khong hop le.\n";
        return;
    }

    const std::string id = readLine("ID: ");
    if (id.empty()) {
        std::cout << "ID khong duoc de trong.\n";
        return;
    }
    if (inventory.searchById(id) != nullptr) {
        std::cout << "ID nay da ton tai.\n";
        return;
    }

    try {
        const std::string title = readLine("Ten: ");
        std::unique_ptr<MediaItem> item;

        if (type == 1) {
            const std::string author = readLine("Tac gia: ");
            const std::string isbn = readLine("ISBN: ");
            item = std::make_unique<Book>(id, title, author, isbn, true);
        } else if (type == 2) {
            const int runtime = readInt("Thoi luong (phut): ", 1);
            const std::string rating = readLine("Xep hang (G, PG-13, ...): ");
            item = std::make_unique<DVD>(id, title, runtime, rating, true);
        } else {
            const std::string artist = readLine("Nghe si: ");
            const std::string genre = readLine("The loai: ");
            item = std::make_unique<AudioTrack>(id, title, artist, genre, true);
        }

        if (!inventory.addItem(std::move(item))) {
            std::cout << "Khong them duoc tai lieu.\n";
            return;
        }
    } catch (const std::invalid_argument& error) {
        std::cout << "Loi: " << error.what() << '\n';
        return;
    }

    std::cout << "Da them.\n";
}

void searchMenu(const Inventory& inventory) {
    const int mode = readInt("Tim theo (1=ID, 2=Ten): ", 1);
    if (mode == 1) {
        const std::string id = readLine("ID: ");
        const MediaItem* item = inventory.searchById(id);
        if (item != nullptr) {
            std::cout << *item << '\n';
        } else {
            std::cout << "Khong tim thay.\n";
        }
    } else if (mode == 2) {
        const std::string keyword = readLine("Tu khoa: ");
        inventory.searchByTitle(keyword);
    } else {
        std::cout << "Khong co lua chon nay.\n";
    }
}

void borrowMenu(Inventory& inventory) {
    const std::string id = readLine("ID can muon: ");
    if (inventory.checkOutItem(id)) {
        std::cout << "Muon thanh cong.\n";
        return;
    }
    if (inventory.searchById(id) != nullptr) {
        std::cout << "Tai lieu dang duoc muon.\n";
    } else {
        std::cout << "Khong tim thay ID.\n";
    }
}

void returnMenu(Inventory& inventory) {
    const std::string id = readLine("ID can tra: ");
    const MediaItem* item = inventory.searchById(id);
    if (item == nullptr) {
        std::cout << "Khong tim thay ID.\n";
        return;
    }
    // MediaItem::getStatus() tra ve isAvailable (true = co san, false = dang muon)
    if (item->getStatus()) {
        std::cout << "Tai lieu nay chua duoc muon.\n";
        return;
    }

    const int daysLate = readInt("So ngay tre (0 neu dung han): ", 0);
    double fee = 0.0;
    if (!inventory.checkInItem(id, daysLate, fee)) {
        std::cout << "Khong tra duoc tai lieu.\n";
        return;
    }
    std::cout << "Da tra. Phi tre: " << std::fixed << std::setprecision(0)
              << fee << " VND\n";
}

void save(const Inventory& inventory, const std::string& path) {
    if (!inventory.saveToFile(path)) {
        std::cout << "Loi: Khong ghi duoc file " << path << ".\n";
        return;
    }
    std::cout << "Da luu vao " << path << ".\n";
}

void load(Inventory& inventory, const std::string& path) {
    if (!inventory.loadFromFile(path)) {
        std::cout << "Loi: Khong doc duoc file " << path << ".\n";
        return;
    }
    std::cout << "Da doc tu " << path << ".\n";
}
} // namespace

int main() {
    const std::string path = "data.txt";
    Inventory inventory;

    try {
        while (true) {
            std::cout << "\n===== QUAN LY THU VIEN =====\n"
                         "1. Them tai lieu\n"
                         "2. Tim kiem\n"
                         "3. Muon\n"
                         "4. Tra\n"
                         "5. Danh sach\n"
                         "6. Luu file\n"
                         "7. Doc file\n"
                         "0. Thoat\n";

            switch (readInt("Chon: ", 0)) {
                case 1:
                    addMenu(inventory);
                    break;
                case 2:
                    searchMenu(inventory);
                    break;
                case 3:
                    borrowMenu(inventory);
                    break;
                case 4:
                    returnMenu(inventory);
                    break;
                case 5:
                    inventory.listAllItems();
                    break;
                case 6:
                    save(inventory, path);
                    break;
                case 7:
                    load(inventory, path);
                    break;
                case 0:
                    return 0;
                default:
                    std::cout << "Khong co lua chon nay.\n";
                    break;
            }
        }
    } catch (const InputClosed&) {
        std::cout << "\nDa ket thuc nhap lieu.\n";
    }

    return 0;
}
