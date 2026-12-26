#include "MediaItem.h"
#include <iostream>
using namespace std;
bool MediaItem::operator==(const MediaItem& item) const {   // so sanh == 
	if (this->getType() == item.getType() && this->name == item.name && this->id == item.id ) { // so sanh type, id va name cua item??? 
		return true;
	}
	else {
		return false;
	}
}
ostream& operator<<(ostream& os, const MediaItem& item) { // cach hien thi thong tin cua item
	item.displayInfo();
	return os;
}
void MediaItem::checkOut() { // muon item
	if (isAvailable == true) {
		isAvailable = false;
		cout << this->getType() << " " << name << " duoc muon thanh cong!" << endl;
	}
	else {
		cout << this->getType() << " " << name << " hien tai khong co san!" << endl;
	}
}
void MediaItem::checkIn() { // tra item
	if (isAvailable == false) {
		isAvailable = true;
		cout << this->getType() << " " << name << " da duoc tra ve!" << endl;
	}
	else {
		cout << this->getType() << " " << name << " da co san trong thu vien!" << endl;
	}
}