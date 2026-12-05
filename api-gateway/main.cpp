#include "Application/GatewayFacade.h"
#include "Domain_Services/IBuildClient.h"
#include "Domain_Services/IStoreClient.h"
#include "Infrastructure/GatewayHttpServer.h"
#include "Infrastructure/HttpBuildClient.h"
#include "Infrastructure/HttpStoreClient.h"
#include "include/di.h"
#include <memory>

namespace di = boost::di;

int main() {
    const auto injector = di::make_injector(
        di::bind<IStoreClient>.to<HttpStoreClient>(),
        di::bind<IBuildClient>.to<HttpBuildClient>()
    );

    auto server = injector.create<std::shared_ptr<GatewayHttpServer>>();
    server->run();
    return 0;
}
