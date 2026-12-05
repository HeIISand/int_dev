#ifndef API_GATEWAY_GATEWAYFACADE_H
#define API_GATEWAY_GATEWAYFACADE_H

#include "../Domain/GatewayModels.h"
#include "../Domain_Services/IBuildClient.h"
#include "../Domain_Services/IStoreClient.h"
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>

struct SubmitOutcome {
    int statusCode = 201;
    std::string error;
    std::optional<StoredSubmissionInfo> stored;
    std::optional<BuildReportInfo> report;
};

struct ReportsOutcome {
    int statusCode = 200;
    std::string error;
    std::optional<AssignmentReportsInfo> data;
};

class GatewayFacade {
private:
    std::shared_ptr<IStoreClient> storeClient;
    std::shared_ptr<IBuildClient> buildClient;

public:
    GatewayFacade(std::shared_ptr<IStoreClient> storeClient, std::shared_ptr<IBuildClient> buildClient)
        : storeClient(storeClient), buildClient(buildClient) {}

    SubmitOutcome submit(
        const std::string& student,
        const std::string& assignment,
        const std::string& fileName,
        const std::string& content
    ) const {
        if (student.empty() || assignment.empty()) {
            return {400, "Поля student и assignment обязательны.", std::nullopt, std::nullopt};
        }

        StoredSubmissionInfo stored;
        try {
            stored = storeClient->saveSubmission(student, assignment, fileName, content);
        } catch (const std::invalid_argument& ex) {
            return {400, ex.what(), std::nullopt, std::nullopt};
        } catch (const std::exception& ex) {
            return {503, ex.what(), std::nullopt, std::nullopt};
        }

        try {
            BuildReportInfo report = buildClient->analyze(stored.submissionId, stored.artifactId, student, assignment);
            return {201, "", stored, report};
        } catch (const std::exception& ex) {
            return {503, ex.what(), stored, std::nullopt};
        }
    }

    ReportsOutcome getAssignmentReports(const std::string& assignmentId) const {
        try {
            return {200, "", buildClient->getAssignmentReports(assignmentId)};
        } catch (const std::exception& ex) {
            return {503, ex.what(), std::nullopt};
        }
    }
};

#endif
