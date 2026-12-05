#ifndef FILE_STORING_SERVICE_IARTIFACTSTORAGE_H
#define FILE_STORING_SERVICE_IARTIFACTSTORAGE_H

#include <string>

class IArtifactStorage {
public:
    virtual ~IArtifactStorage() = default;

    virtual std::string saveFile(int artifactId, const std::string& fileName, const std::string& content) = 0;
    virtual std::string readFile(const std::string& storagePath) const = 0;
};

#endif
