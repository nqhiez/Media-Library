#pragma once
#include <iostream>
class MediaItem {
protected:
	std::string id;  // ID item trong thu vien
	std::string name; // Ten item trong thu vien
	bool isAvailable; // Trang thai item( co san = true | dang muon = false)
	friend std::ostream& operator<<(std::ostream& os, const MediaItem& item);
public:
	MediaItem(std::string id, std::string name, bool isAvailable = true) : id(id), name(name), isAvailable(isAvailable) {} // Them item chung vao thu vien (phai khai bao cac thuoc tinh khac cua item vo nua nhe, con khai bao ntn thi viet trong file class con)
	std::string getId() const { return id; }
	std::string getName() const { return name; }
	bool getStatus() const { return isAvailable; }
	void setStatus(bool available) { isAvailable = available; }
	void checkOut(); // Ham muon item															
	void checkIn(); // Ham tra item 
	virtual double calculateLateFee(int Latedays) = 0; // Ham tinh phi tre han cua item 
	virtual void displayInfo() const = 0; // Ham hien thi thong tin cua item
	virtual void clone() = 0; // Ham clone item
	virtual ~MediaItem() = default; // ham huy 
	virtual std::string getType() const = 0; // Ham tra ve type(Book,DVD,AudioTrack) item 
	virtual std::string serialize() const = 0; // Ham tra ve chuoi thong tin cua item de luu vao file
	bool operator==(const MediaItem& item) const;
};
