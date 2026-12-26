#include "Inventory.h"

#include "AudioTrack.h"
#include "Book.h"
#include "DVD.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>
#include <algorithm>
#include <cctype>
#include <string>
namespace {
    bool isBlank(const std::string& s) {
        return std::all_of(s.begin(), s.end(), [](unsigned char c) {
            return std::isspace(c);
            });
    }

    std::string toLowerCopy(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
            });
        return s;
    }
} 

bool Inventory::addItem(std::unique_ptr<MediaItem> item) {
    if (!item || isBlank(item->getId()) || isBlank(item->getName())) return false;

    for (const auto& existing : items) {
        if (*existing == *item || existing->getId() == item->getId()) {
            return false; 
        }
    }

    items.push_back(std::move(item));
    return true;
}

void Inventory::listAllItems() const {
    if (items.empty()) {
        std::cout << "Kho hien tai dang trong.\n";
        return;
    }
    for (const auto& item : items) {
        std::cout << *item << "\n";
    }
}

MediaItem* Inventory::searchById(const std::string& id) const {
    for (const auto& item : items) {
        if (item->getId() == id) {
            return item.get();
        }
    }
    return nullptr;
}

void Inventory::searchByTitle(const std::string& keyword) const {
    if (isBlank(keyword)) {
        std::cout << "Vui long nhap tu khoa.\n";
        return;
    }

    const std::string needle = toLowerCopy(keyword);
    bool found = false;
    for (const auto& item : items) {
        if (toLowerCopy(item->getName()).find(needle) != std::string::npos) {
            std::cout << *item << "\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "Khong tim thay tai lieu phu hop voi tu khoa \"" << keyword << "\".\n";
    }
}

bool Inventory::checkOutItem(const std::string& id) {
    MediaItem* item = searchById(id);
    if (item == nullptr || !item->getStatus()) return false;

    item->checkOut();
    return true;
}


bool Inventory::checkInItem(const std::string& id, int daysLate, double& outLateFee) {
    outLateFee = 0.0;

    MediaItem* item = searchById(id);
    if (item == nullptr || item->getStatus()) return false;

    outLateFee = item->calculateLateFee(daysLate);
    item->checkIn();
    return true;
}




std::vector<std::string> Inventory::splitPipe(const std::string& line) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string token;
    while (std::getline(ss, token, '|')) {
        parts.push_back(token);
    }
    return parts;
}

bool Inventory::saveToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) return false;

    for (const auto& item : items) {
        out << item->serialize() << "\n";        
    }
    return true;
}

bool Inventory::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) return false;

    std::vector<std::unique_ptr<MediaItem>> loaded;
    std::string line;

    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::vector<std::string> p = splitPipe(line);
        if (p.size() != 6) continue;

        const std::string& type = p[0];
        const std::string& id = p[1];
        const std::string& title = p[2];
       const bool isAvailable = (p[3] == "1"); 
        try {
            if (type == "BOOK") {
                loaded.push_back(std::make_unique<Book>(id, title, p[4], p[5], isAvailable));
            } else if (type == "DVD") {
                const int runtime = std::stoi(p[4]);
                loaded.push_back(std::make_unique<DVD>(id, title, runtime, p[5], isAvailable));
            } else if (type == "AUDIO") {
                loaded.push_back(std::make_unique<AudioTrack>(id, title, p[4], p[5], isAvailable));
            }
        } catch (const std::exception&) {
            continue;
        }
    }
    items = std::move(loaded);
    return true;
}
