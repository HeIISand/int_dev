#ifndef API_GATEWAY_HTTPBUILDCLIENT_H
#define API_GATEWAY_HTTPBUILDCLIENT_H

#include "../Domain_Services/IBuildClient.h"
#include "../include/httplib.h"
#include "../include/json.hpp"
#include <stdexcept>
#include <string>

class HttpBuildClient : public IBuildClient {
private:
    BuildReportInfo parseReport(const nlohmann::json& j) const {
        BuildReportInfo r;
        r.id = j.at("id").get<int>();
        r.submissionId = j.at("submissionId").get<int>();
        r.artifactId = j.at("artifactId").get<int>();
        r.student = j.at("student").get<std::string>();
        r.assignment = j.at("assignment").get<std::string>();
        r.isSuccess = j.at("isSuccess").get<bool>();
        r.status = j.at("status").get<std::string>();
        r.compilerLog = j.at("compilerLog").get<std::string>();
        r.createdAt = j.at("createdAt").get<std::string>();
        return r;
    }

public:
    BuildReportInfo analyze(
        int submissionId,
        int artifactId,
        const std::string& student,
        const std::string& assignment
    ) const override {
        httplib::Client client("build-service", 8082);
        client.set_connection_timeout(2, 0);
        client.set_read_timeout(25, 0);

        nlohmann::json reqBody = {
            {"submissionId", submissionId},
            {"artifactId", artifactId},
            {"student", student},
            {"assignment", assignment}
        };

        auto res = client.Post("/analyze", reqBody.dump(), "application/json");
        if (!res) {
            throw std::runtime_error(
                "Файл сохранён, но сервис проверки сборки (Build Service) сейчас недоступен."
            );
        }
        if (res->status != 200) {
            throw std::runtime_error("Сервис сборки вернул ошибку при анализе.");
        }
        return parseReport(nlohmann::json::parse(res->body));
    }

    AssignmentReportsInfo getAssignmentReports(const std::string& assignmentId) const override {
        httplib::Client client("build-service", 8082);
        client.set_connection_timeout(2, 0);
        client.set_read_timeout(5, 0);

        auto res = client.Get("/assignments/" + assignmentId + "/reports");
        if (!res || res->status != 200) {
            throw std::runtime_error("Сервис проверки сборки (Build Service) недоступен.");
        }

        auto j = nlohmann::json::parse(res->body);
        AssignmentReportsInfo info;
        info.assignment = j.at("assignment").get<std::string>();
        info.totalSubmissions = j.at("totalSubmissions").get<int>();
        info.successfulBuilds = j.at("successfulBuilds").get<int>();
        info.failedBuilds = j.at("failedBuilds").get<int>();
        for (const auto& item : j.at("reports")) {
            info.reports.push_back(parseReport(item));
        }
        return info;
    }
};

#endif
