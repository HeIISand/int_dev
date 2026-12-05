#ifndef FILE_STORING_SERVICE_SUBMISSION_H
#define FILE_STORING_SERVICE_SUBMISSION_H

#include <stdexcept>
#include <string>

class Submission {
private:
    int id;
    std::string studentName;
    std::string assignmentId;
    int artifactId;
    std::string submittedAt;

public:
    Submission(int id, const std::string& studentName, const std::string& assignmentId, int artifactId, const std::string& submittedAt)
        : id(id), studentName(studentName), assignmentId(assignmentId), artifactId(artifactId), submittedAt(submittedAt) {
        if (id <= 0 || artifactId <= 0) {
            throw std::invalid_argument("ID сдачи и ID артефакта должны быть положительными.");
        }
        if (studentName.empty() || assignmentId.empty()) {
            throw std::invalid_argument("Имя студента и идентификатор задания не могут быть пустыми.");
        }
    }

    int getId() const { return id; }
    const std::string& getStudentName() const { return studentName; }
    const std::string& getAssignmentId() const { return assignmentId; }
    int getArtifactId() const { return artifactId; }
    const std::string& getSubmittedAt() const { return submittedAt; }
};

#endif
