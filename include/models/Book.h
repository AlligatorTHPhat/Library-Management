#pragma once

#include <string>

/***************************************************
* @ Description Class Book
*
* @ Gom cac thong tin ve mot cuon sach :
* + id : ID cua cuon sach (Kieu du lieu : string)
* + name : Ten cua cuon sach (Kieu du lieu : string)
* + author : Ten cua tac gia (Kieu du lieu : string)
* + publisher : Nha xuat ban (Kieu du lieu : string)
* + price : Gia cua cuon sach (Kieu du lieu : string)
* + year : Nam xuat ban cua cuon sach (Kieu du lieu : string)
* + numpage : So trang cua cuon sach (Kieu du lieu : string)
* + dayin : Ngay sach nhap kho (Kieu du lieu : string)
* + status : Tinh trang sach (0 la dang khong duoc muon - 1 la dang duoc muon) (Kieu du lieu : string)
***************************************************/
class Book
{
public:
	std::string ID;
	std::string title;
	std::string author;
	std::string publisher;
	std::string price;
	std::string releaseDate;
	std::string pages;
	std::string entryDate;
	std::string status;
	/**********************************************
	* @ Description ham nhap du lieu cuon sach
	*
	* @ return : None
	**********************************************/
	void getData();

	// Getters
	std::string getID() { return ID; }
	std::string getTitle() { return title; }
	std::string getAuthor() { return author; }
	std::string getPublisher() { return publisher; }
	std::string getPrice() { return price; }
	std::string getReleaseDate() { return releaseDate; }
	std::string getPages() { return pages; }
	std::string getEntryDate() { return entryDate; }
	std::string getStatus() { return status; }

	// Setters
	void setID(std::string id) { ID = id; }
	void setTitle(std::string t) { title = t; }
	void setAuthor(std::string a) { author = a; }
	void setPublisher(std::string p) { publisher = p; }
	void setPrice(std::string pr) { price = pr; }
	void setReleaseDate(std::string rd) { releaseDate = rd; }
	void setPages(std::string p) { pages = p; }
	void setEntryDate(std::string ed) { entryDate = ed; }
	void setStatus(std::string s) { status = s; }

	void getBookFile(std::string fileBookID, std::string fileTitle, std::string fileAuthor, std::string filePublisher, std::string filePrice, std::string fileReleaseDate, std::string filePages, std::string fileEntryDate, std::string fileStatus);
	void display();
};
