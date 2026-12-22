#include "AudioTrack.h"
#include "Book.h"
#include "DVD.h"
#include "Inventory.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {
void printMenu() {
    std::cout << "\n=== Polymorphic Media Library ===\n"
              << "1. Add Book\n"
              << "2. Add DVD\n"
              << "3. Add Audio Track\n"
              << "4. Search by title\n"
              << "5. Check out item\n"
              << "6. Check in item\n"
              << "7. List inventory\n"
              << "8. Save inventory\n"
              << "9. Load inventory\n"
              << "0. Exit\n"
              << "Choice: ";
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a valid integer.\n";
    }
}

void addBook(Inventory& inventory) {
    const int id = inventory.nextId();
    const std::string title = readLine("Title: ");
    const int year = readInt("Year: ");
    const std::string isbn = readLine("ISBN: ");
    const std::string author = readLine("Author: ");
    const std::string genre = readLine("Genre: ");
    inventory.add(std::make_unique<Book>(id, title, year, isbn, author, genre));
    std::cout << "Added Book with ID " << id << ".\n";
}

void addDVD(Inventory& inventory) {
    const int id = inventory.nextId();
    const std::string title = readLine("Title: ");
    const int year = readInt("Year: ");
    const int runtime = readInt("Runtime (minutes): ");
    const std::string rating = readLine("Rating: ");
    inventory.add(
        std::make_unique<DVD>(id, title, year, runtime, rating));
    std::cout << "Added DVD with ID " << id << ".\n";
}

void addAudioTrack(Inventory& inventory) {
    const int id = inventory.nextId();
    const std::string title = readLine("Title: ");
    const int year = readInt("Year: ");
    const std::string artist = readLine("Artist: ");
    const std::string album = readLine("Album: ");
    const int duration = readInt("Duration (seconds): ");
    inventory.add(std::make_unique<AudioTrack>(
        id, title, year, artist, album, duration));
    std::cout << "Added Audio Track with ID " << id << ".\n";
}

void search(Inventory& inventory) {
    const std::string query = readLine("Title search: ");
    const auto matches = inventory.searchByTitle(query);
    if (matches.empty()) {
        std::cout << "No matching items.\n";
        return;
    }
    for (const MediaItem* item : matches) {
        std::cout << *item << '\n';
    }
}

void changeCheckoutStatus(Inventory& inventory, bool checkOut) {
    const int id = readInt("Media ID: ");
    const bool changed = checkOut ? inventory.checkOut(id)
                                  : inventory.checkIn(id);
    if (!changed) {
        std::cout << "No available status change for ID " << id << ".\n";
        return;
    }
    std::cout << (checkOut ? "Checked out" : "Checked in") << " ID "
              << id << ".\n";
}
}  // namespace

int main() {
    Inventory inventory;
    int choice = -1;

    while (choice != 0) {
        printMenu();
        choice = readInt("");

        try {
            switch (choice) {
            case 1:
                addBook(inventory);
                break;
            case 2:
                addDVD(inventory);
                break;
            case 3:
                addAudioTrack(inventory);
                break;
            case 4:
                search(inventory);
                break;
            case 5:
                changeCheckoutStatus(inventory, true);
                break;
            case 6:
                changeCheckoutStatus(inventory, false);
                break;
            case 7:
                inventory.displayAll(std::cout);
                break;
            case 8:
                inventory.saveToFile(readLine("Save file path: "));
                std::cout << "Inventory saved.\n";
                break;
            case 9:
                inventory.loadFromFile(readLine("Load file path: "));
                std::cout << "Inventory loaded.\n";
                break;
            case 0:
                std::cout << "Goodbye.\n";
                break;
            default:
                std::cout << "Unknown choice.\n";
                break;
            }
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    }
    return 0;
}
