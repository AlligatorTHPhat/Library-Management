#pragma once

#include <string>
#include <vector>

bool fileIsEmpty(std::string filename);
void tokenize(std::string& str, char delim, std::vector<std::string>& out);
