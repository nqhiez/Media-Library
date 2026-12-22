#include "Inventory.h"

#include "AudioTrack.h"
#include "Book.h"
#include "DVD.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>


bool Inventory::addItem(std::unique_ptr<MediaItem> item) {
    if (!item) return false;

    for (const auto& existing : items) {
        if (*existing == *item) {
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
    bool found = false;
    for (const auto& item : items) {
        if (item->getTitle().find(keyword) != std::string::npos) {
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
    if (!item) return false;
    return item->checkOut();
}

bool Inventory::checkInItem(const std::string& id, int daysLate, double& outLateFee) {
    MediaItem* item = searchById(id);
    if (!item || !item->isCheckedOut()) return false;

    outLateFee = item->calculateLateFee(daysLate);
    return item->checkIn();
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
        item->serialize(out);
        out << "\n";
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
        bool checkedOut = (p[3] == "1");

        try {
            if (type == "BOOK") {
                loaded.push_back(std::make_unique<Book>(id, title, p[4], p[5], checkedOut));
            } else if (type == "DVD") {
                loaded.push_back(std::make_unique<DVD>(id, title, std::stoi(p[4]), p[5], checkedOut));
            } else if (type == "AUDIO") {
                loaded.push_back(std::make_unique<AudioTrack>(id, title, p[4], p[5], checkedOut));
            }
        } catch (...) {
            return false;
        }
    }

    items = std::move(loaded);
    return true;
}
