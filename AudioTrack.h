#pragma once
#include "MediaItem.h"
#include <string>

class AudioTrack : public MediaItem {
private:
    std::string artist; // Nghệ sĩ trình bày
    std::string genre;  // Thể loại nhạc

public:
	AudioTrack(std::string id, std::string name, std::string artist, std::string genre, bool isAvailable = true) : MediaItem(id, name, isAvailable), artist(artist), genre(genre) {}
    ~AudioTrack() override = default;

    const std::string& getArtist() const;
    const std::string& getGenre() const;

    void displayInfo() const override;
    std::string getType() const override;
    void clone() override;
    double calculateLateFee(int lateDays);
    std::string serialize() const;
};
