#ifndef FILE_STORING_SERVICE_ARTIFACT_H
#define FILE_STORING_SERVICE_ARTIFACT_H

#include <stdexcept>
#include <string>

class Artifact {
private:
    int id;
    std::string fileName;
    std::string storagePath;

public:
    Artifact(int id, const std::string& fileName, const std::string& storagePath) : id(id), fileName(fileName), storagePath(storagePath) {
        if (id <= 0) {
            throw std::invalid_argument("ID артефакта должен быть положительным.");
        }
        if (fileName.empty() || storagePath.empty()) {
            throw std::invalid_argument("Имя файла и путь хранения не могут быть пустыми.");
        }
    }

    int getId() const { return id; }
    const std::string& getFileName() const { return fileName; }
    const std::string& getStoragePath() const { return storagePath; }
};

#endif
