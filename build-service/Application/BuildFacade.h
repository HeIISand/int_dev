#ifndef BUILD_SERVICE_BUILDFACADE_H
#define BUILD_SERVICE_BUILDFACADE_H

#include "../Domain/BuildReport.h"
#include "../Domain_Services/IArtifactDownloader.h"
#include "../Domain_Services/IBuildReportRepository.h"
#include "../Domain_Services/ICompiler.h"
#include <ctime>
#include <memory>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

struct AssignmentSummary {
    std::string assignmentId;
    int totalSubmissions = 0;
    int successfulBuilds = 0;
    int failedBuilds = 0;
    std::vector<BuildReport> reports;
};

class BuildFacade {
private:
    std::shared_ptr<IBuildReportRepository> repository;
    std::shared_ptr<IArtifactDownloader> downloader;
    std::shared_ptr<ICompiler> compiler;
    mutable std::mutex mutex;

    std::string currentTimestamp() const {
        std::time_t now = std::time(nullptr);
        std::string s = std::ctime(&now);
        if (!s.empty() && s.back() == '\n') {
            s.pop_back();
        }
        return s;
    }

public:
    BuildFacade(std::shared_ptr<IBuildReportRepository> repository, std::shared_ptr<IArtifactDownloader> downloader, std::shared_ptr<ICompiler> compiler)
        : repository(repository), downloader(downloader), compiler(compiler) {}

    BuildReport analyzeSubmission(
        int submissionId,
        int artifactId,
        const std::string& studentName,
        const std::string& assignmentId
    ) {
        std::string content = downloader->download(artifactId);

        std::lock_guard<std::mutex> lock(mutex);
        int reportId = repository->getNextId();

        bool ok = false;
        std::string logText;

        if (content.empty()) {
            logText = "Ошибка: загружен пустой файл (0 байт).";
        } else {
            std::pair<bool, std::string> compileResult = compiler->compile(reportId, content);
            ok = compileResult.first;
            logText = compileResult.second;
        }

        BuildReport report(
            reportId,
            submissionId,
            artifactId,
            studentName,
            assignmentId,
            ok,
            logText,
            currentTimestamp()
        );
        repository->save(report);
        return report;
    }

    AssignmentSummary getAssignmentSummary(const std::string& assignmentId) const {
        std::lock_guard<std::mutex> lock(mutex);
        AssignmentSummary summary;
        summary.assignmentId = assignmentId;
        summary.reports = repository->getByAssignment(assignmentId);
        summary.totalSubmissions = static_cast<int>(summary.reports.size());

        for (const auto& r : summary.reports) {
            if (r.isSuccess()) {
                ++summary.successfulBuilds;
            } else {
                ++summary.failedBuilds;
            }
        }
        return summary;
    }
};

#endif
