#ifndef API_GATEWAY_ISTORECLIENT_H
#define API_GATEWAY_ISTORECLIENT_H

#include "../Domain/GatewayModels.h"
#include <string>

class IStoreClient {
public:
    virtual ~IStoreClient() = default;

    virtual StoredSubmissionInfo saveSubmission(
        const std::string& student,
        const std::string& assignment,
        const std::string& fileName,
        const std::string& content
    ) const = 0;
};

#endif
