#pragma once

#include <string>

/***************************************************
* @ Description Class Card
*
* @ Gom cac thong tin ve mot cuon sach :
* + num : so phieu muon (Kieu du lieu : string)
* + id_reader : ID cua cuon ban doc (Kieu du lieu : string)
* + id_book : ID cua cuon sach (Kieu du lieu : string)
* + day_rent : Ngay muon sach (Kieu du lieu : string)
* + day_giveback : Ngay phai tra sach (Kieu du lieu : string)
* + status : Trang thai cua phieu muon (1 la dang su dung - 0 la khong su dung) (Kieu du lieu : string)
***************************************************/
class LoanSlip
{
public:
	std::string numSlip;
	std::string readerID;
	std::string bookID;
	std::string borrowDate;
	std::string paymentDate;
	std::string status;

	/**************************************************
	* @ Description Ham lay du lieu tu ban phim
	*
	* @ return None
	**************************************************/
	void getData();

	// Getters
	std::string getNumSlip() { return numSlip; }
	std::string getBookID() { return bookID; }
	std::string getReaderID() { return readerID; }
	std::string getBorrowDate() { return borrowDate; }
	std::string getPaymentDate() { return paymentDate; }
	std::string getStatus() { return status; }

	// Setters
	void setNumSlip(std::string num) { numSlip = num; }
	void setReaderID(std::string reader) { readerID = reader; }
	void setBookID(std::string book) { bookID = book; }
	void setBorrowDate(std::string borrow) { borrowDate = borrow; }
	void setPaymentDate(std::string payment) { paymentDate = payment; }
	void setStatus(std::string stat) { status = stat; }

	void getSlipFile(std::string fileNumSlip, std::string fileBookID, std::string fileReaderID, std::string fileBorrowDate, std::string filePayment, std::string fileStatus); //Lay du lieu tu file
	void display();
};