#pragma once

#include "igneous/networking/NetworkClient.hpp"
#include "igneous/networking/NetworkServer.hpp"

#include <memory>

namespace Engine
{
    /// Per-process network session state: at most one client and one server
    /// (solo/host/join), reached through NetworkAPI rather than directly.
    class NetworkSession
    {
      public:
        static inline std::unique_ptr<NetworkClient> client = nullptr;
        static inline std::unique_ptr<NetworkServer> server = nullptr;

        static bool HasClient()
        {
            return client != nullptr;
        }

        static bool HasServer()
        {
            return server != nullptr;
        }

        static void SetClient(std::unique_ptr<NetworkClient> newClient)
        {
            client = std::move(newClient);
        }

        static void SetServer(std::unique_ptr<NetworkServer> newServer)
        {
            server = std::move(newServer);
        }

        static void Clean()
        {
            if (server)
            {
                server->Clean();
                server = nullptr;
            }
            if (client)
            {
                client->Clean();
                client = nullptr;
            }
        }
    };
}
