#include <iostream>
#include "Book.h"
#include "DVD.h"
#include "AudioTrack.h"

int main() {

    std::cout << "===== MEDIA LIBRARY =====\n";

    Book book(
        "B001",
        "C++ Programming",
        "Nguyen Van A",
        "9781234567890"
    );

    book.displayInfo();

    std::cout << "\nLate fee: "
        << book.calculateLateFee(5)
        << std::endl;

    return 0;
}