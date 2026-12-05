#ifndef FILE_STORING_SERVICE_STOREHTTPSERVER_H
#define FILE_STORING_SERVICE_STOREHTTPSERVER_H

#include "../Application/StorageFacade.h"
#include "../include/httplib.h"
#include "../include/json.hpp"
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

class StoreHttpServer {
private:
    std::shared_ptr<StorageFacade> facade;
    httplib::Server server;

    void setupRoutes() {
        server.Post("/submissions", [this](const httplib::Request& req, httplib::Response& res) {
            try {
                if (!req.is_multipart_form_data() || !req.has_file("file")) {
                    res.status = 400;
                    res.set_content(nlohmann::json{{"error", "Не передан файл."}}.dump(2), "application/json; charset=utf-8");
                    return;
                }

                std::string student = req.has_file("student") ? req.get_file_value("student").content : "";
                std::string assignment = req.has_file("assignment") ? req.get_file_value("assignment").content : "";
                const auto file = req.get_file_value("file");
                std::string fileName = file.filename.empty() ? "main.cpp" : file.filename;

                std::pair<Submission, Artifact> created = facade->createSubmission(student, assignment, fileName, file.content);
                const Submission& submission = created.first;
                const Artifact& artifact = created.second;

                nlohmann::json body = {
                    {"submission", {
                        {"id", submission.getId()},
                        {"student", submission.getStudentName()},
                        {"assignment", submission.getAssignmentId()},
                        {"artifactId", submission.getArtifactId()},
                        {"submittedAt", submission.getSubmittedAt()}
                    }},
                    {"artifact", {
                        {"id", artifact.getId()},
                        {"fileName", artifact.getFileName()}
                    }}
                };
                res.status = 201;
                res.set_content(body.dump(2), "application/json; charset=utf-8");
            } catch (const std::invalid_argument& ex) {
                res.status = 400;
                res.set_content(nlohmann::json{{"error", ex.what()}}.dump(2), "application/json; charset=utf-8");
            } catch (const std::exception& ex) {
                res.status = 500;
                res.set_content(nlohmann::json{{"error", ex.what()}}.dump(2), "application/json; charset=utf-8");
            }
        });

        server.Get("/artifacts/(\\d+)/file", [this](const httplib::Request& req, httplib::Response& res) {
            try {
                int id = std::stoi(req.matches[1].str());
                std::string content = facade->getArtifactContent(id);
                res.status = 200;
                res.set_content(content, "text/plain; charset=utf-8");
            } catch (const std::exception& ex) {
                res.status = 404;
                res.set_content(nlohmann::json{{"error", ex.what()}}.dump(2), "application/json; charset=utf-8");
            }
        });
    }

public:
    explicit StoreHttpServer(std::shared_ptr<StorageFacade> facade) : facade(facade) {
        setupRoutes();
    }

    void run() {
        std::cout << "File Storing Service listening on 0.0.0.0:8081" << std::endl;
        server.listen("0.0.0.0", 8081);
    }
};

#endif
