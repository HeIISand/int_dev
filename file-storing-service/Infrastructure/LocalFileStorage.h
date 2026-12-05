#ifndef FILE_STORING_SERVICE_LOCALFILESTORAGE_H
#define FILE_STORING_SERVICE_LOCALFILESTORAGE_H

#include "../Domain_Services/IArtifactStorage.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

class LocalFileStorage : public IArtifactStorage {
private:
    std::string filesDir = "data/files";

public:
    LocalFileStorage() {
        std::filesystem::create_directories(filesDir);
    }

    std::string saveFile(int artifactId, const std::string& fileName, const std::string& content) override {
        std::string storedName = std::to_string(artifactId) + "_" + fileName;
        std::ofstream out(filesDir + "/" + storedName);
        if (!out.is_open()) {
            throw std::runtime_error("Не удалось сохранить файл на диск.");
        }
        out << content;
        out.close();
        return storedName;
    }

    std::string readFile(const std::string& storagePath) const override {
        std::ifstream in(filesDir + "/" + storagePath);
        if (!in.is_open()) {
            throw std::runtime_error("Файл артефакта не найден на диске.");
        }
        std::string result;
        std::string line;
        while (std::getline(in, line)) {
            result += line + "\n";
        }
        return result;
    }
};

#endif
