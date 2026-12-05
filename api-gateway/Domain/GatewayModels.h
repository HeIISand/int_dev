#ifndef API_GATEWAY_GATEWAYMODELS_H
#define API_GATEWAY_GATEWAYMODELS_H

#include <string>
#include <vector>

struct StoredSubmissionInfo {
    int submissionId = 0;
    std::string student;
    std::string assignment;
    std::string submittedAt;
    int artifactId = 0;
    std::string fileName;
};

struct BuildReportInfo {
    int id = 0;
    int submissionId = 0;
    int artifactId = 0;
    std::string student;
    std::string assignment;
    bool isSuccess = false;
    std::string status;
    std::string compilerLog;
    std::string createdAt;
};

struct AssignmentReportsInfo {
    std::string assignment;
    int totalSubmissions = 0;
    int successfulBuilds = 0;
    int failedBuilds = 0;
    std::vector<BuildReportInfo> reports;
};

#endif
