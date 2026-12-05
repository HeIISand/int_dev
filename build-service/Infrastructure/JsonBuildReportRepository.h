#ifndef BUILD_SERVICE_JSONBUILDREPORTREPOSITORY_H
#define BUILD_SERVICE_JSONBUILDREPORTREPOSITORY_H

#include "../Domain_Services/IBuildReportRepository.h"
#include "../include/json.hpp"
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

class JsonBuildReportRepository : public IBuildReportRepository {
private:
    std::string jsonPath = "data/reports.json";
    std::vector<BuildReport> reports;
    int nextId = 1;

    void loadFromDisk() {
        std::ifstream in(jsonPath);
        if (!in.is_open()) {
            return;
        }
        try {
            nlohmann::json root = nlohmann::json::parse(in);
            nextId = root.value("nextId", 1);

            for (const auto& item : root.value("reports", nlohmann::json::array())) {
                reports.emplace_back(
                    item.at("id").get<int>(),
                    item.at("submissionId").get<int>(),
                    item.at("artifactId").get<int>(),
                    item.at("studentName").get<std::string>(),
                    item.at("assignmentId").get<std::string>(),
                    item.at("isSuccess").get<bool>(),
                    item.at("compilerLog").get<std::string>(),
                    item.at("createdAt").get<std::string>()
                );
            }
        } catch (const std::exception&) {
            return;
        }
    }

    void saveToDisk() const {
        std::filesystem::create_directories("data");
        nlohmann::json arr = nlohmann::json::array();
        for (const auto& r : reports) {
            arr.push_back({
                {"id", r.getId()},
                {"submissionId", r.getSubmissionId()},
                {"artifactId", r.getArtifactId()},
                {"studentName", r.getStudentName()},
                {"assignmentId", r.getAssignmentId()},
                {"isSuccess", r.isSuccess()},
                {"compilerLog", r.getCompilerLog()},
                {"createdAt", r.getCreatedAt()}
            });
        }

        std::ofstream out(jsonPath);
        out << nlohmann::json{{"nextId", nextId}, {"reports", arr}}.dump(2);
    }

public:
    JsonBuildReportRepository() {
        loadFromDisk();
    }

    int getNextId() override {
        return nextId++;
    }

    void save(const BuildReport& report) override {
        reports.push_back(report);
        saveToDisk();
    }

    std::vector<BuildReport> getByAssignment(const std::string& assignmentId) const override {
        std::vector<BuildReport> result;
        for (const auto& r : reports) {
            if (r.getAssignmentId() == assignmentId) {
                result.push_back(r);
            }
        }
        return result;
    }
};

#endif
