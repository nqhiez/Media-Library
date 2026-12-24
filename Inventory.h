#ifndef INVENTORY_H
#define INVENTORY_H

#include <memory>
#include <string>
#include <vector>
#include "MediaItem.h"

class Inventory {
public:
    bool addItem(std::unique_ptr<MediaItem> item);
    void listAllItems() const;
    MediaItem* searchById(const std::string& id) const;
    void searchByTitle(const std::string& keyword) const;
    bool checkOutItem(const std::string& id);
    bool checkInItem(const std::string& id, int daysLate, double& outLateFee);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);

private:
    std::vector<std::unique_ptr<MediaItem>> items;
    static std::vector<std::string> splitPipe(const std::string& line);
};

#endif
