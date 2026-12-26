#include "AudioTrack.h"
#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace {
constexpr double kAudioDailyLateFee = 7000.0; // Phí trễ hạn (VND/ngày)
}

AudioTrack::AudioTrack(std::string id, std::string name, std::string artist, std::string genre, bool isAvailable)
    : MediaItem(std::move(id), std::move(name), isAvailable),
      artist(std::move(artist)),
      genre(std::move(genre)) {
}

const std::string& AudioTrack::getArtist() const {
    return artist;
}

const std::string& AudioTrack::getGenre() const {
    return genre;
}

void AudioTrack::displayInfo() const {
    std::cout << "[AudioTrack] ID: " << id
              << " | Ten: " << name
              << " | Nghe si: " << artist
              << " | The loai: " << genre
              << " | Trang thai: " << (isAvailable ? "Co san" : "Dang muon");
}

std::string AudioTrack::getType() const {
    return "AudioTrack";
}

// Tính phí trả trễ (trễ <= 0 ngày thì không thu phí)
double AudioTrack::calculateLateFee(int lateDays) {
    if (lateDays <= 0) return 0.0;
    return lateDays * kAudioDailyLateFee;
}

// Tạo bản sao AudioTrack bằng std::make_unique
void AudioTrack::clone() {
    auto copy = std::make_unique<AudioTrack>(*this);
    copy->displayInfo();
    std::cout << '\n';
}

// Định dạng lưu file: AUDIO|id|name|isAvailable|artist|genre
std::string AudioTrack::serialize() const {
    return "AUDIO|" + id + "|" + name + "|" + (isAvailable ? "1" : "0") + "|" + artist + "|" + genre;
}
