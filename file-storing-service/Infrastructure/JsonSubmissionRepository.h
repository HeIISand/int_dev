#ifndef FILE_STORING_SERVICE_JSONSUBMISSIONREPOSITORY_H
#define FILE_STORING_SERVICE_JSONSUBMISSIONREPOSITORY_H

#include "../Domain_Services/ISubmissionRepository.h"
#include "../include/json.hpp"
#include <filesystem>
#include <fstream>
#include <optional>
#include <string>
#include <vector>

class JsonSubmissionRepository : public ISubmissionRepository {
private:
    std::string jsonPath = "data/submissions.json";
    std::vector<Submission> submissions;
    std::vector<Artifact> artifacts;
    int nextId = 1;

    void loadFromDisk() {
        std::ifstream in(jsonPath);
        if (!in.is_open()) {
            return;
        }
        try {
            nlohmann::json root = nlohmann::json::parse(in);
            nextId = root.value("nextId", 1);

            for (const auto& item : root.value("artifacts", nlohmann::json::array())) {
                artifacts.emplace_back(
                    item.at("id").get<int>(),
                    item.at("fileName").get<std::string>(),
                    item.at("storagePath").get<std::string>()
                );
            }
            for (const auto& item : root.value("submissions", nlohmann::json::array())) {
                submissions.emplace_back(
                    item.at("id").get<int>(),
                    item.at("studentName").get<std::string>(),
                    item.at("assignmentId").get<std::string>(),
                    item.at("artifactId").get<int>(),
                    item.at("submittedAt").get<std::string>()
                );
            }
        } catch (const std::exception&) {
            return;
        }
    }

    void saveToDisk() const {
        std::filesystem::create_directories("data");
        nlohmann::json artArr = nlohmann::json::array();
        for (const auto& a : artifacts) {
            artArr.push_back({
                {"id", a.getId()},
                {"fileName", a.getFileName()},
                {"storagePath", a.getStoragePath()}
            });
        }

        nlohmann::json subArr = nlohmann::json::array();
        for (const auto& s : submissions) {
            subArr.push_back({
                {"id", s.getId()},
                {"studentName", s.getStudentName()},
                {"assignmentId", s.getAssignmentId()},
                {"artifactId", s.getArtifactId()},
                {"submittedAt", s.getSubmittedAt()}
            });
        }

        std::ofstream out(jsonPath);
        out << nlohmann::json{{"nextId", nextId}, {"artifacts", artArr}, {"submissions", subArr}}.dump(2);
    }

public:
    JsonSubmissionRepository() {
        loadFromDisk();
    }

    int getNextId() override {
        return nextId++;
    }

    void save(const Submission& submission, const Artifact& artifact) override {
        artifacts.push_back(artifact);
        submissions.push_back(submission);
        saveToDisk();
    }

    std::optional<Artifact> getArtifactById(int id) const override {
        for (const auto& a : artifacts) {
            if (a.getId() == id) {
                return a;
            }
        }
        return std::nullopt;
    }
};

#endif
