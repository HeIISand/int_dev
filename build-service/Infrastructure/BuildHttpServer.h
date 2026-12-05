#ifndef BUILD_SERVICE_BUILDHTTPSERVER_H
#define BUILD_SERVICE_BUILDHTTPSERVER_H

#include "../Application/BuildFacade.h"
#include "../include/httplib.h"
#include "../include/json.hpp"
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

class BuildHttpServer {
private:
    std::shared_ptr<BuildFacade> facade;
    httplib::Server server;

    nlohmann::json reportToJson(const BuildReport& r) const {
        return {
            {"id", r.getId()},
            {"submissionId", r.getSubmissionId()},
            {"artifactId", r.getArtifactId()},
            {"student", r.getStudentName()},
            {"assignment", r.getAssignmentId()},
            {"isSuccess", r.isSuccess()},
            {"status", r.getStatus()},
            {"compilerLog", r.getCompilerLog()},
            {"createdAt", r.getCreatedAt()}
        };
    }

    void setupRoutes() {
        server.Post("/analyze", [this](const httplib::Request& req, httplib::Response& res) {
            try {
                auto body = nlohmann::json::parse(req.body);
                BuildReport report = facade->analyzeSubmission(
                    body.at("submissionId").get<int>(),
                    body.at("artifactId").get<int>(),
                    body.at("student").get<std::string>(),
                    body.at("assignment").get<std::string>()
                );
                res.status = 200;
                res.set_content(reportToJson(report).dump(2), "application/json; charset=utf-8");
            } catch (const std::invalid_argument& ex) {
                res.status = 400;
                res.set_content(nlohmann::json{{"error", ex.what()}}.dump(2), "application/json; charset=utf-8");
            } catch (const std::exception& ex) {
                res.status = 503;
                res.set_content(nlohmann::json{{"error", ex.what()}}.dump(2), "application/json; charset=utf-8");
            }
        });

        server.Get("/assignments/([^/]+)/reports", [this](const httplib::Request& req, httplib::Response& res) {
            std::string assignmentId = req.matches[1].str();
            AssignmentSummary summary = facade->getAssignmentSummary(assignmentId);

            nlohmann::json arr = nlohmann::json::array();
            for (const auto& r : summary.reports) {
                arr.push_back(reportToJson(r));
            }

            nlohmann::json resp = {
                {"assignment", summary.assignmentId},
                {"totalSubmissions", summary.totalSubmissions},
                {"successfulBuilds", summary.successfulBuilds},
                {"failedBuilds", summary.failedBuilds},
                {"reports", arr}
            };
            res.status = 200;
            res.set_content(resp.dump(2), "application/json; charset=utf-8");
        });
    }

public:
    explicit BuildHttpServer(std::shared_ptr<BuildFacade> facade) : facade(facade) {
        setupRoutes();
    }

    void run() {
        std::cout << "Build Service listening on 0.0.0.0:8082" << std::endl;
        server.listen("0.0.0.0", 8082);
    }
};

#endif
