#pragma once
#include "MediaItem.h"
#include <string>

class Book : public MediaItem {
private:
    std::string author;
    std::string isbn;
public:
    Book(std::string id, std::string name, std::string author, std::string isbn, bool isAvailable = true);
    ~Book() override = default;

    void displayInfo() const override;
    std::string getType() const override;
    void clone() override;
    double calculateLateFee(int lateDays);
    std::string serialize() const;
};
