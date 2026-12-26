#pragma once

#include <string>

void slipDisplay();
bool checkReaderID(std::string readerID);
void createSlip();
void returnSlip();
void updateSlip(std::string bookID, std::string readerID);
