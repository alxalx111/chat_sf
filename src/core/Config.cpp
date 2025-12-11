#include "../../include/core/Config.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>

Config::Config(const std::string& dataPath) : dataPath(dataPath) {
    loadDefaults();
}

void Config::loadDefaults() {
    // Устанавливаем значения по умолчанию
    settings["storage_type"] = "file";
    settings["connection_string"] = "users.dat";
    settings["chat_server_type"] = "file";
    settings["chat_server_connection_string"] = "messages";
}

std::string Config::prependDataPath(const std::string& path) const {
    // Если путь уже абсолютный или начинается с dataPath, не изменяем его
    if (path.empty() || dataPath.empty()) {
        return path;
    }

    // Проверяем, является ли путь абсолютным
#ifdef _WIN32
    if (path.length() >= 2 && path[1] == ':') {
        return path; // Абсолютный путь Windows (C:\...)
    }
#else
    if (!path.empty() && path[0] == '/') {
        return path; // Абсолютный путь Linux/Mac
    }
#endif

    // Проверяем, начинается ли путь уже с dataPath
    std::string dataPathWithSlash = dataPath + "/";
    if (path.find(dataPathWithSlash) == 0) {
        return path;
    }

    // Добавляем dataPath к относительному пути
    return dataPath + "/" + path;
}

bool Config::loadFromFile(const std::string& filename) {
    std::string fullFilename = prependDataPath(filename);
    std::ifstream file(fullFilename);

    if (!file.is_open()) {
        std::cout << "Конфигурационный файл " << fullFilename << " не найден. Используются значения по умолчанию.\n\n";
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        // Пропускаем пустые строки и комментарии
        if (line.empty() || line[0] == '#') {
            continue;
        }

        // Разделяем строку на ключ и значение
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);

            // Удаляем пробелы вокруг ключа и значения
            key.erase(0, key.find_first_not_of(" \t"));
            key.erase(key.find_last_not_of(" \t") + 1);
            value.erase(0, value.find_first_not_of(" \t"));
            value.erase(value.find_last_not_of(" \t") + 1);

            settings[key] = value;
        }
    }

    file.close();
    std::cout << "Конфигурация загружена из файла: " << fullFilename << "\n\n";
    return true;
}

std::string Config::getString(const std::string& key, const std::string& defaultValue) const {
    auto it = settings.find(key);
    if (it != settings.end()) {
        return it->second;
    }
    return defaultValue;
}

int Config::getInt(const std::string& key, int defaultValue) const {
    auto it = settings.find(key);
    if (it != settings.end()) {
        try {
            return std::stoi(it->second);
        }
        catch (...) {
            return defaultValue;
        }
    }
    return defaultValue;
}

bool Config::getBool(const std::string& key, bool defaultValue) const {
    auto it = settings.find(key);
    if (it != settings.end()) {
        std::string value = it->second;
        std::transform(value.begin(), value.end(), value.begin(), ::tolower);
        return (value == "true" || value == "1" || value == "yes");
    }
    return defaultValue;
}

std::string Config::getStorageType() const {
    return getString("storage_type", "file");
}

std::string Config::getConnectionString() const {
    std::string connectionString = getString("connection_string", "users.dat");
    std::string storageType = getStorageType();

    // Добавляем dataPath только для файлового хранилища
    if (storageType == "file") {
        // ВАЖНО: prependDataPath должен применяться КАК к значению из конфига,
        // ТАК и к значению по умолчанию
        return prependDataPath(connectionString);
    }
    return connectionString;
}

std::string Config::getChatServerType() const {
    return getString("chat_server_type", "file");
}

std::string Config::getChatServerConnectionString() const {
    std::string connectionString = getString("chat_server_connection_string", "messages");
    std::string serverType = getChatServerType();

    // Добавляем dataPath только для файлового чат-сервера
    if (serverType == "file") {
        // ВАЖНО: prependDataPath должен применяться КАК к значению из конфига,
        // ТАК и к значению по умолчанию
        return prependDataPath(connectionString);
    }
    return connectionString;
}