#ifndef API_GATEWAY_GATEWAYHTTPSERVER_H
#define API_GATEWAY_GATEWAYHTTPSERVER_H

#include "../Application/GatewayFacade.h"
#include "../include/httplib.h"
#include "../include/json.hpp"
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

class GatewayHttpServer {
private:
    std::shared_ptr<GatewayFacade> facade;
    httplib::Server server;

    std::string escapeHtml(const std::string& text) const {
        std::string out;
        for (char c : text) {
            if (c == '&') out += "&amp;";
            else if (c == '<') out += "&lt;";
            else if (c == '>') out += "&gt;";
            else out += c;
        }
        return out;
    }

    nlohmann::json reportToJson(const BuildReportInfo& r) const {
        return {
            {"id", r.id},
            {"submissionId", r.submissionId},
            {"artifactId", r.artifactId},
            {"student", r.student},
            {"assignment", r.assignment},
            {"isSuccess", r.isSuccess},
            {"status", r.status},
            {"compilerLog", r.compilerLog},
            {"createdAt", r.createdAt}
        };
    }

    nlohmann::json storedToJson(const StoredSubmissionInfo& s) const {
        return {
            {"submission", {
                {"id", s.submissionId},
                {"student", s.student},
                {"assignment", s.assignment},
                {"artifactId", s.artifactId},
                {"submittedAt", s.submittedAt}
            }},
            {"artifact", {
                {"id", s.artifactId},
                {"fileName", s.fileName}
            }}
        };
    }

    void setupRoutes() {
        server.Post("/submissions", [this](const httplib::Request& req, httplib::Response& res) {
            if (!req.is_multipart_form_data() || !req.has_file("file")) {
                res.status = 400;
                res.set_content(
                    nlohmann::json{{"error", "Ожидается multipart/form-data с полями student, assignment и file."}}.dump(2),
                    "application/json; charset=utf-8"
                );
                return;
            }

            std::string student = req.has_file("student") ? req.get_file_value("student").content : "";
            std::string assignment = req.has_file("assignment") ? req.get_file_value("assignment").content : "";
            const auto file = req.get_file_value("file");
            std::string fileName = file.filename.empty() ? "main.cpp" : file.filename;

            SubmitOutcome out = facade->submit(student, assignment, fileName, file.content);
            nlohmann::json body;
            if (!out.error.empty()) {
                body["error"] = out.error;
            }
            if (out.stored.has_value()) {
                auto st = storedToJson(out.stored.value());
                body["submission"] = st["submission"];
                body["artifact"] = st["artifact"];
            }
            if (out.report.has_value()) {
                body["buildReport"] = reportToJson(out.report.value());
            }

            res.status = out.statusCode;
            res.set_content(body.dump(2), "application/json; charset=utf-8");
        });

        server.Get("/assignments/([^/]+)/reports", [this](const httplib::Request& req, httplib::Response& res) {
            std::string assignmentId = req.matches[1].str();
            ReportsOutcome out = facade->getAssignmentReports(assignmentId);

            if (!out.data.has_value()) {
                res.status = out.statusCode;
                res.set_content(nlohmann::json{{"error", out.error}}.dump(2), "application/json; charset=utf-8");
                return;
            }

            nlohmann::json arr = nlohmann::json::array();
            for (const auto& r : out.data->reports) {
                arr.push_back(reportToJson(r));
            }

            nlohmann::json body = {
                {"assignment", out.data->assignment},
                {"totalSubmissions", out.data->totalSubmissions},
                {"successfulBuilds", out.data->successfulBuilds},
                {"failedBuilds", out.data->failedBuilds},
                {"reports", arr}
            };
            res.status = 200;
            res.set_content(body.dump(2), "application/json; charset=utf-8");
        });

        server.Get("/assignments/([^/]+)/view", [this](const httplib::Request& req, httplib::Response& res) {
            std::string assignmentId = req.matches[1].str();
            ReportsOutcome out = facade->getAssignmentReports(assignmentId);

            std::ostringstream html;
            html << "<!DOCTYPE html><html><head><meta charset='UTF-8'><title>Reports</title>"
                 << "<style>body{font-family:Arial,sans-serif;max-width:800px;margin:20px auto;}"
                 << ".card{border:1px solid gray;padding:12px;margin-bottom:12px;}"
                 << ".ok{color:green;font-weight:bold;}"
                 << ".fail{color:red;font-weight:bold;}"
                 << "pre{background:#eee;padding:10px;white-space:pre-wrap;}"
                 << "</style></head><body>";

            if (!out.data.has_value()) {
                html << "<div class='card'><span class='fail'>Ошибка " << out.statusCode << "</span><p>"
                     << escapeHtml(out.error) << "</p></div></body></html>";
                res.status = out.statusCode;
                res.set_content(html.str(), "text/html; charset=utf-8");
                return;
            }

            html << "<h2>Задание: " << escapeHtml(out.data->assignment) << "</h2>"
                 << "<p>Всего сдач: " << out.data->totalSubmissions
                 << " | Успешно: " << out.data->successfulBuilds
                 << " | Ошибок: " << out.data->failedBuilds << "</p>";

            if (out.data->reports.empty()) {
                html << "<p>Сдач пока нет.</p>";
            }

            for (const auto& r : out.data->reports) {
                html << "<div class='card'>"
                     << "<span class='" << (r.isSuccess ? "ok" : "fail") << "'>[" << escapeHtml(r.status) << "]</span> "
                     << "<b>" << escapeHtml(r.student) << "</b> (сдача #" << r.submissionId << ", "
                     << escapeHtml(r.createdAt) << ")"
                     << "<pre>" << escapeHtml(r.compilerLog) << "</pre></div>";
            }

            html << "</body></html>";
            res.status = 200;
            res.set_content(html.str(), "text/html; charset=utf-8");
        });
    }

public:
    explicit GatewayHttpServer(std::shared_ptr<GatewayFacade> facade) : facade(facade) {
        setupRoutes();
    }

    void run() {
        std::cout << "API Gateway listening on 0.0.0.0:8080" << std::endl;
        server.listen("0.0.0.0", 8080);
    }
};

#endif
