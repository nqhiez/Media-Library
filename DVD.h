#pragma once
#include "MediaItem.h"
#include <string>

class DVD : public MediaItem {
private:
    int runtime;        // Thời lượng (phút, > 0)
    std::string rating; // Phân loại độ tuổi (G, PG-13, R...)

public:
	DVD(std::string id, std::string name, int runtime, std::string rating, bool isAvailable = true) : MediaItem(id, name, isAvailable), runtime(runtime), rating(rating) {}
    ~DVD() override = default;

    int getRuntime() const;
    const std::string& getRating() const;

    void displayInfo() const override;
    std::string getType() const override;
    void clone() override;
    double calculateLateFee(int lateDays);
    std::string serialize() const;
};
