#ifndef API_GATEWAY_HTTPSTORECLIENT_H
#define API_GATEWAY_HTTPSTORECLIENT_H

#include "../Domain_Services/IStoreClient.h"
#include "../include/httplib.h"
#include "../include/json.hpp"
#include <stdexcept>
#include <string>

class HttpStoreClient : public IStoreClient {
public:
    StoredSubmissionInfo saveSubmission(
        const std::string& student,
        const std::string& assignment,
        const std::string& fileName,
        const std::string& content
    ) const override {
        httplib::Client client("file-storing-service", 8081);
        client.set_connection_timeout(2, 0);
        client.set_read_timeout(10, 0);

        httplib::MultipartFormDataItems items = {
            {"student", student, "", ""},
            {"assignment", assignment, "", ""},
            {"file", content, fileName, "application/octet-stream"}
        };

        auto res = client.Post("/submissions", items);
        if (!res) {
            throw std::runtime_error("Сервис хранения файлов (File Storing Service) недоступен.");
        }
        if (res->status == 400) {
            try {
                nlohmann::json errJson = nlohmann::json::parse(res->body);
                throw std::invalid_argument(errJson.value("error", "Некорректные данные сдачи."));
            } catch (const std::invalid_argument&) {
                throw;
            } catch (const std::exception&) {
                throw std::invalid_argument("Некорректные данные сдачи.");
            }
        }
        if (res->status != 201) {
            throw std::runtime_error("Ошибка при обращении к File Storing Service.");
        }

        nlohmann::json j = nlohmann::json::parse(res->body);
        StoredSubmissionInfo info;
        info.submissionId = j.at("submission").at("id").get<int>();
        info.student = j.at("submission").at("student").get<std::string>();
        info.assignment = j.at("submission").at("assignment").get<std::string>();
        info.submittedAt = j.at("submission").at("submittedAt").get<std::string>();
        info.artifactId = j.at("artifact").at("id").get<int>();
        info.fileName = j.at("artifact").at("fileName").get<std::string>();
        return info;
    }
};

#endif
