#ifndef BUILD_SERVICE_GPPCOMPILER_H
#define BUILD_SERVICE_GPPCOMPILER_H

#include "../Domain_Services/ICompiler.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <utility>

class GppCompiler : public ICompiler {
public:
    std::pair<bool, std::string> compile(int jobId, const std::string& code) const override {
        std::filesystem::path workDir =
            std::filesystem::temp_directory_path() / ("int_dev_" + std::to_string(jobId));
        std::filesystem::remove_all(workDir);
        std::filesystem::create_directories(workDir);

        std::string srcPath = (workDir / "main.cpp").string();
        std::string appPath = (workDir / "app").string();
        std::string logPath = (workDir / "build.log").string();

        std::ofstream out(srcPath);
        out << code;
        out.close();

        std::string cmd = "timeout 10s g++ -std=c++20 -Wall \"" + srcPath + "\" -o \"" + appPath + "\" > \"" + logPath + "\" 2>&1";
        int exitCode = std::system(cmd.c_str());

        std::ifstream in(logPath);
        std::string logOutput;
        std::string line;
        while (std::getline(in, line)) {
            logOutput += line + "\n";
        }

        if (logOutput.empty()) {
            logOutput = (exitCode == 0)
                ? "Сборка завершена успешно."
                : "Ошибка сборки или превышен лимит времени компиляции (10 сек).";
        }

        std::filesystem::remove_all(workDir);
        return {exitCode == 0, logOutput};
    }
};

#endif
