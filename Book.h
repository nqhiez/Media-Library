#pragma once
#include "MediaItem.h"
#include <string>

class Book : public MediaItem {
private:
    std::string author; // Tác giả
    std::string isbn;   // Mã ISBN

public:
	Book(std::string id, std::string name, std::string author, std::string isbn, bool isAvailable = true) : MediaItem(id, name, isAvailable), author(author), isbn(isbn) {}
    ~Book() override = default;

    const std::string& getAuthor() const;
    const std::string& getIsbn() const;

    void displayInfo() const override;
    std::string getType() const override;
    void clone() override;
    double calculateLateFee(int lateDays);
    std::string serialize() const;
};
