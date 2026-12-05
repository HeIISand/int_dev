#ifndef FILE_STORING_SERVICE_ISUBMISSIONREPOSITORY_H
#define FILE_STORING_SERVICE_ISUBMISSIONREPOSITORY_H

#include "../Domain/Artifact.h"
#include "../Domain/Submission.h"
#include <optional>

class ISubmissionRepository {
public:
    virtual ~ISubmissionRepository() = default;

    virtual int getNextId() = 0;
    virtual void save(const Submission& submission, const Artifact& artifact) = 0;
    virtual std::optional<Artifact> getArtifactById(int id) const = 0;
};

#endif
