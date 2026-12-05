#ifndef BUILD_SERVICE_IARTIFACTDOWNLOADER_H
#define BUILD_SERVICE_IARTIFACTDOWNLOADER_H

#include <string>

class IArtifactDownloader {
public:
    virtual ~IArtifactDownloader() = default;

    virtual std::string download(int artifactId) const = 0;
};

#endif
