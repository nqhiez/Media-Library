#include "Book.h"
#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace {
constexpr double kBookDailyLateFee = 5000.0; // Phí trễ hạn (VND/ngày)
}

Book::Book(std::string id, std::string name, std::string author, std::string isbn, bool isAvailable)
    : MediaItem(std::move(id), std::move(name), isAvailable),
      author(std::move(author)),
      isbn(std::move(isbn)) {
}

const std::string& Book::getAuthor() const {
    return author;
}

const std::string& Book::getIsbn() const {
    return isbn;
}

void Book::displayInfo() const {
    std::cout << "[Book] ID: " << id
              << " | Ten: " << name
              << " | Tac gia: " << author
              << " | ISBN: " << isbn
              << " | Trang thai: " << (isAvailable ? "Co san" : "Dang muon");
}

std::string Book::getType() const {
    return "Book";
}

// Tính phí trả trễ (trễ <= 0 ngày thì không thu phí)
double Book::calculateLateFee(int lateDays) {
    if (lateDays <= 0) return 0.0;
    return lateDays * kBookDailyLateFee;
}

// Tạo bản sao Book bằng std::make_unique
void Book::clone() {
    auto copy = std::make_unique<Book>(*this);
    copy->displayInfo();
    std::cout << '\n';
}

// Định dạng lưu file: BOOK|id|name|isAvailable|author|isbn
std::string Book::serialize() const {
    return "BOOK|" + id + "|" + name + "|" + (isAvailable ? "1" : "0") + "|" + author + "|" + isbn;
}
