#include "DVD.h"
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
constexpr double kDvdDailyLateFee = 10000.0; // Phí trễ hạn (VND/ngày)
}

// Kiểm tra runtime > 0 để tránh dữ liệu không hợp lệ
DVD::DVD(std::string id, std::string name, int runtime, std::string rating, bool isAvailable)
    : MediaItem(std::move(id), std::move(name), isAvailable),
      runtime(runtime),
      rating(std::move(rating)) {
    if (this->runtime <= 0) {
        throw std::invalid_argument("Thoi luong DVD phai > 0.");
    }
}

int DVD::getRuntime() const {
    return runtime;
}

const std::string& DVD::getRating() const {
    return rating;
}

void DVD::displayInfo() const {
    std::cout << "[DVD] ID: " << id
              << " | Ten: " << name
              << " | Thoi luong: " << runtime << " min"
              << " | Danh gia: " << rating
              << " | Trang thai: " << (isAvailable ? "Co san" : "Dang muon");
}

std::string DVD::getType() const {
    return "DVD";
}

// Tính phí trả trễ (trễ <= 0 ngày thì không thu phí)
double DVD::calculateLateFee(int lateDays) {
    if (lateDays <= 0) return 0.0;
    return lateDays * kDvdDailyLateFee;
}

// Tạo bản sao DVD bằng std::make_unique
void DVD::clone() {
    auto copy = std::make_unique<DVD>(*this);
    copy->displayInfo();
    std::cout << '\n';
}

// Định dạng lưu file: DVD|id|name|isAvailable|runtime|rating
std::string DVD::serialize() const {
    return "DVD|" + id + "|" + name + "|" + (isAvailable ? "1" : "0") + "|" + std::to_string(runtime) + "|" + rating;
}
