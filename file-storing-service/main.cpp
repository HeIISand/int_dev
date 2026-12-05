#include "Application/StorageFacade.h"
#include "Domain_Services/IArtifactStorage.h"
#include "Domain_Services/ISubmissionRepository.h"
#include "Infrastructure/JsonSubmissionRepository.h"
#include "Infrastructure/LocalFileStorage.h"
#include "Infrastructure/StoreHttpServer.h"
#include "include/di.h"
#include <memory>

namespace di = boost::di;

int main() {
    const auto injector = di::make_injector(
        di::bind<IArtifactStorage>.to<LocalFileStorage>(),
        di::bind<ISubmissionRepository>.to<JsonSubmissionRepository>()
    );

    auto server = injector.create<std::shared_ptr<StoreHttpServer>>();
    server->run();
    return 0;
}
