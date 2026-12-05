#include "Application/BuildFacade.h"
#include "Domain_Services/IArtifactDownloader.h"
#include "Domain_Services/IBuildReportRepository.h"
#include "Domain_Services/ICompiler.h"
#include "Infrastructure/BuildHttpServer.h"
#include "Infrastructure/GppCompiler.h"
#include "Infrastructure/HttpArtifactDownloader.h"
#include "Infrastructure/JsonBuildReportRepository.h"
#include "include/di.h"
#include <memory>

namespace di = boost::di;

int main() {
    const auto injector = di::make_injector(
        di::bind<IBuildReportRepository>.to<JsonBuildReportRepository>(),
        di::bind<IArtifactDownloader>.to<HttpArtifactDownloader>(),
        di::bind<ICompiler>.to<GppCompiler>()
    );

    auto server = injector.create<std::shared_ptr<BuildHttpServer>>();
    server->run();
    return 0;
}
