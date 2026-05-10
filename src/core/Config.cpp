#include "../../include/core/Config.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>

Config::Config(const std::string& dataPath) : dataPath(dataPath) {
    loadDefaults();
}

void Config::loadDefaults() {
    // Set default values
    settings["storage_type"] = "file";
    settings["connection_string"] = "users.dat";
    settings["chat_server_type"] = "file";
    settings["chat_server_connection_string"] = "messages";
}

std::string Config::prependDataPath(const std::string& path) const {
    // If path is already absolute or starts with dataPath, return as is
    if (path.empty() || dataPath.empty()) {
        return path;
    }

    // Check if path is absolute
#ifdef _WIN32
    if (path.length() >= 2 && path[1] == ':') {
        return path; // Absolute Windows path (C:\...)
    }
#else
    if (!path.empty() && path[0] == '/') {
        return path; // Absolute Linux/Mac path
    }
#endif

    // Check if path already starts with dataPath
    std::string dataPathWithSlash = dataPath + "/";
    if (path.find(dataPathWithSlash) == 0) {
        return path;
    }

    // Prepend dataPath to relative path
    return dataPath + "/" + path;
}

bool Config::loadFromFile(const std::string& filename) {
    std::string fullFilename = prependDataPath(filename);
    std::ifstream file(fullFilename);

    if (!file.is_open()) {
        std::cout << "Configuration file " << fullFilename << " not found. Using default values.\n\n";
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        // Skip empty lines and comments
        if (line.empty() || line[0] == '#') {
            continue;
        }

        // Split line into key and value
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);

            // Remove spaces around key and value
            key.erase(0, key.find_first_not_of(" \t"));
            key.erase(key.find_last_not_of(" \t") + 1);
            value.erase(0, value.find_first_not_of(" \t"));
            value.erase(value.find_last_not_of(" \t") + 1);

            settings[key] = value;
        }
    }

    file.close();
    std::cout << "Configuration loaded from file: " << fullFilename << "\n\n";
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

    // Add dataPath only for file storage
    if (storageType == "file") {
        // IMPORTANT: prependDataPath must be applied to BOTH config value
        // AND default value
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

    // Add dataPath only for file chat server
    if (serverType == "file") {
        // IMPORTANT: prependDataPath must be applied to BOTH config value
        // AND default value
        return prependDataPath(connectionString);
    }
    return connectionString;
}