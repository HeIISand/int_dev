#ifndef FILE_STORING_SERVICE_STORAGEFACADE_H
#define FILE_STORING_SERVICE_STORAGEFACADE_H

#include "../Domain/Artifact.h"
#include "../Domain/Submission.h"
#include "../Domain_Services/IArtifactStorage.h"
#include "../Domain_Services/ISubmissionRepository.h"
#include <ctime>
#include <filesystem>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <utility>

class StorageFacade {
private:
    std::shared_ptr<ISubmissionRepository> repository;
    std::shared_ptr<IArtifactStorage> fileStorage;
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
    StorageFacade(std::shared_ptr<ISubmissionRepository> repository, std::shared_ptr<IArtifactStorage> fileStorage)
        : repository(repository), fileStorage(fileStorage) {}

    std::pair<Submission, Artifact> createSubmission(
        const std::string& studentName,
        const std::string& assignmentId,
        const std::string& fileName,
        const std::string& content
    ) {
        std::lock_guard<std::mutex> lock(mutex);

        std::string cleanName = std::filesystem::path(fileName).filename().string();
        if (cleanName.empty() || cleanName == "." || cleanName == "..") {
            throw std::invalid_argument("Некорректное имя файла.");
        }

        int id = repository->getNextId();
        std::string savedPath = fileStorage->saveFile(id, cleanName, content);

        Artifact artifact(id, cleanName, savedPath);
        Submission submission(id, studentName, assignmentId, id, currentTimestamp());

        repository->save(submission, artifact);
        return {submission, artifact};
    }

    std::string getArtifactContent(int artifactId) const {
        std::lock_guard<std::mutex> lock(mutex);
        auto art = repository->getArtifactById(artifactId);
        if (!art.has_value()) {
            throw std::runtime_error("Артефакт не найден.");
        }
        return fileStorage->readFile(art->getStoragePath());
    }
};

#endif
