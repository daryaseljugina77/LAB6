#ifndef INPUT_H
#define INPUT_H

#include <string>

bool readInt(const std::string& prompt, int& value,
             int minValue, int maxValue);

bool readPrice(const std::string& prompt, std::string& value);

bool readString(const std::string& prompt, std::string& value);

bool readPhone(const std::string& prompt, std::string& phone);

bool readDate(const std::string& prompt, std::string& date);

#endif
