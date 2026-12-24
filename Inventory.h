#ifndef INVENTORY_H
#define INVENTORY_H

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "MediaItem.h"

class Inventory {
public:

    bool addItem(std::unique_ptr<MediaItem> item); 
    void listAllItems(std::ostream& os) const;

    
    MediaItem* searchById(int id);  
    void searchByTitle(const std::string& keyword, std::ostream& os) const;

  
    bool checkOutItem(int id);
    bool checkInItem(int id, int daysLate, double& lateFee);

 
    void saveToFile(const std::string& path) const;
    void loadFromFile(const std::string& path); 

private:
    std::vector<std::unique_ptr<MediaItem>> items_;
};

#endif


