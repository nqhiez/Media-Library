#include "AudioTrack.h"
#include "Book.h"
#include "DVD.h"
#include "Inventory.h"

#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

namespace {
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInputBuffer();
            return value;
        }
        std::cout << "Loi: Vui long nhap mot so nguyen hop le!\n";
        clearInputBuffer();
    }
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string text;
    std::getline(std::cin, text);
    return text;
}
} // namespace

int main() {
    Inventory inventory;
    const std::string defaultFile = "data.txt";

    while (true) {
        std::cout << "\n===== POLYMORPHIC MEDIA LIBRARY =====\n"
                  << "1. Them sach (Book)\n"
                  << "2. Them dia DVD\n"
                  << "3. Them ban nhac (AudioTrack)\n"
                  << "4. Tim kiem theo ID\n"
                  << "5. Tim kiem theo tu khoa tieu de\n"
                  << "6. Muon tai lieu (Check Out)\n"
                  << "7. Tra tai lieu & tinh phi tre (Check In)\n"
                  << "8. Liet ke tat ca tai lieu\n"
                  << "9. Luu du lieu ra file\n"
                  << "10. Doc du lieu tu file\n"
                  << "0. Thoat\n";

        int choice = readInt("Chon chuc nang: ");
        if (choice == 0) {
            std::cout << "Tam biet!\n";
            break;
        }

        switch (choice) {
            case 1: {
                std::string id = readLine("ID: ");
                std::string title = readLine("Title: ");
                std::string author = readLine("Author: ");
                std::string isbn = readLine("ISBN: ");
                bool ok = inventory.addItem(std::make_unique<Book>(id, title, author, isbn));
                std::cout << (ok ? "Them Book thanh cong.\n" : "Loi: Trung ID hoac du lieu khong hop le.\n");
                break;
            }
            case 2: {
                std::string id = readLine("ID: ");
                std::string title = readLine("Title: ");
                int runtime = readInt("Runtime (phut): ");
                std::string rating = readLine("Rating (VD: PG-13): ");
                bool ok = inventory.addItem(std::make_unique<DVD>(id, title, runtime, rating));
                std::cout << (ok ? "Them DVD thanh cong.\n" : "Loi: Trung ID hoac du lieu khong hop le.\n");
                break;
            }
            case 3: {
                std::string id = readLine("ID: ");
                std::string title = readLine("Title: ");
                std::string artist = readLine("Artist: ");
                std::string genre = readLine("Genre: ");
                bool ok = inventory.addItem(std::make_unique<AudioTrack>(id, title, artist, genre));
                std::cout << (ok ? "Them AudioTrack thanh cong.\n" : "Loi: Trung ID hoac du lieu khong hop le.\n");
                break;
            }
            case 4: {
                std::string id = readLine("Nhap ID can tim: ");
                MediaItem* item = inventory.searchById(id);
                if (item) {
                    std::cout << *item << "\n";
                } else {
                    std::cout << "Khong tim thay ID: " << id << "\n";
                }
                break;
            }
            case 5: {
                std::string keyword = readLine("Nhap tu khoa tieu de: ");
                inventory.searchByTitle(keyword);
                break;
            }
            case 6: {
                std::string id = readLine("Nhap ID muon muon: ");
                bool ok = inventory.checkOutItem(id);
                std::cout << (ok ? "Muon thanh cong.\n" : "Khong tim thay ID hoac tai lieu da duoc muon.\n");
                break;
            }
            case 7: {
                std::string id = readLine("Nhap ID muon tra: ");
                int daysLate = readInt("So ngay tre han: ");
                double fee = 0.0;
                if (inventory.checkInItem(id, daysLate, fee)) {
                    std::cout << std::fixed << std::setprecision(2)
                              << "Tra thanh cong. Phi tre han: $" << fee << "\n";
                } else {
                    std::cout << "Khong tim thay ID hoac tai lieu chua duoc muon.\n";
                }
                break;
            }
            case 8:
                inventory.listAllItems();
                break;
            case 9: {
                std::string filename = readLine("Ten file [" + defaultFile + "]: ");
                if (filename.empty()) filename = defaultFile;
                std::cout << (inventory.saveToFile(filename) ? "Da luu file thanh cong.\n" : "Loi khi luu file.\n");
                break;
            }
            case 10: {
                std::string filename = readLine("Ten file [" + defaultFile + "]: ");
                if (filename.empty()) filename = defaultFile;
                std::cout << (inventory.loadFromFile(filename) ? "Da doc file thanh cong.\n" : "Loi khi doc file.\n");
                break;
            }
            default:
                std::cout << "Lua chon khong hop le!\n";
                break;
        }
    }

    return 0;
}

    return 0;
}
