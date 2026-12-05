#ifndef BUILD_SERVICE_ICOMPILER_H
#define BUILD_SERVICE_ICOMPILER_H

#include <string>
#include <utility>

class ICompiler {
public:
    virtual ~ICompiler() = default;

    virtual std::pair<bool, std::string> compile(int jobId, const std::string& code) const = 0;
};

#endif
