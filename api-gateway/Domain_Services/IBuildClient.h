#ifndef API_GATEWAY_IBUILDCLIENT_H
#define API_GATEWAY_IBUILDCLIENT_H

#include "../Domain/GatewayModels.h"
#include <string>

class IBuildClient {
public:
    virtual ~IBuildClient() = default;

    virtual BuildReportInfo analyze(
        int submissionId,
        int artifactId,
        const std::string& student,
        const std::string& assignment
    ) const = 0;

    virtual AssignmentReportsInfo getAssignmentReports(const std::string& assignmentId) const = 0;
};

#endif
