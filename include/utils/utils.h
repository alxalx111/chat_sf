#pragma once
#include <string>
#include <vector>
#include <algorithm>

std::string simpleHash(const std::string& password);
bool isValidUsername(const std::string& username);
bool isValidPassword(const std::string& password, bool requireStrong = false); 
bool isStrongPassword(const std::string& password);
std::string getPasswordRequirements();

// Шаблонная функция для проверки символов
template<typename Container>
bool containsOnlyCharsFrom(const std::string& str, const Container& allowedChars);