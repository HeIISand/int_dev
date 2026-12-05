#ifndef BUILD_SERVICE_BUILDREPORT_H
#define BUILD_SERVICE_BUILDREPORT_H

#include <stdexcept>
#include <string>

class BuildReport {
private:
    int id;
    int submissionId;
    int artifactId;
    std::string studentName;
    std::string assignmentId;
    bool success;
    std::string compilerLog;
    std::string createdAt;

public:
    BuildReport(int id, int submissionId, int artifactId, const std::string& studentName, const std::string& assignmentId, bool success, const std::string& compilerLog, const std::string& createdAt)
        : id(id), submissionId(submissionId), artifactId(artifactId), studentName(studentName), assignmentId(assignmentId), success(success), compilerLog(compilerLog), createdAt(createdAt) {
        if (id <= 0 || submissionId <= 0 || artifactId <= 0) {
            throw std::invalid_argument("ID отчёта, сдачи и артефакта должны быть положительными.");
        }
        if (studentName.empty() || assignmentId.empty()) {
            throw std::invalid_argument("Имя студента и задание не могут быть пустыми.");
        }
    }

    int getId() const { return id; }
    int getSubmissionId() const { return submissionId; }
    int getArtifactId() const { return artifactId; }
    const std::string& getStudentName() const { return studentName; }
    const std::string& getAssignmentId() const { return assignmentId; }
    bool isSuccess() const { return success; }
    std::string getStatus() const { return success ? "SUCCESS" : "FAILED"; }
    const std::string& getCompilerLog() const { return compilerLog; }
    const std::string& getCreatedAt() const { return createdAt; }
};

#endif
