#ifndef BUILD_SERVICE_HTTPARTIFACTDOWNLOADER_H
#define BUILD_SERVICE_HTTPARTIFACTDOWNLOADER_H

#include "../Domain_Services/IArtifactDownloader.h"
#include "../include/httplib.h"
#include <stdexcept>
#include <string>

class HttpArtifactDownloader : public IArtifactDownloader {
public:
    std::string download(int artifactId) const override {
        httplib::Client client("file-storing-service", 8081);
        client.set_connection_timeout(3, 0);
        client.set_read_timeout(10, 0);

        auto res = client.Get("/artifacts/" + std::to_string(artifactId) + "/file");
        if (!res || res->status != 200) {
            throw std::runtime_error("Не удалось скачать файл из File Storing Service.");
        }
        return res->body;
    }
};

#endif
