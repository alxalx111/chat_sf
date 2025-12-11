#pragma once

#include <string>
#include <unordered_map>

class Config {
private:
    std::unordered_map<std::string, std::string> settings;
    std::string dataPath;

    void loadDefaults();
    std::string prependDataPath(const std::string& path) const;

public:
    Config(const std::string& dataPath = "");
    bool loadFromFile(const std::string& filename = "chat.cfg");

    std::string getString(const std::string& key, const std::string& defaultValue = "") const;
    int getInt(const std::string& key, int defaultValue = 0) const;
    bool getBool(const std::string& key, bool defaultValue = false) const;

    // Геттеры для конкретных параметров
    std::string getStorageType() const;
    std::string getConnectionString() const;

    // Новые методы для чат-сервера
    std::string getChatServerType() const;
    std::string getChatServerConnectionString() const;
};