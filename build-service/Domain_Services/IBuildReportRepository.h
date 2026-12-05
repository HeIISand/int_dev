#ifndef BUILD_SERVICE_IBUILDREPORTREPOSITORY_H
#define BUILD_SERVICE_IBUILDREPORTREPOSITORY_H

#include "../Domain/BuildReport.h"
#include <string>
#include <vector>

class IBuildReportRepository {
public:
    virtual ~IBuildReportRepository() = default;

    virtual int getNextId() = 0;
    virtual void save(const BuildReport& report) = 0;
    virtual std::vector<BuildReport> getByAssignment(const std::string& assignmentId) const = 0;
};

#endif
