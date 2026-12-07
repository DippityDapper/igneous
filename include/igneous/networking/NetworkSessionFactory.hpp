#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <type_traits>

#include "igneous/networking/ENetNetwork.hpp"
#include "igneous/networking/ILoopbackNetwork.hpp"
#include "igneous/networking/LocalIdentity.hpp"
#include "igneous/networking/LocalNetwork.hpp"
#include "igneous/networking/NetworkSession.hpp"
#include "igneous/networking/SteamIdentity.hpp"
#include "igneous/networking/SteamNetwork.hpp"

namespace Engine
{
    /// Factory methods that populate NetworkSession with a fully-wired NetworkClient and/or
    /// NetworkServer over a given transport. Mirrors the six connection modes every igneous
    /// game needs (solo, host, join, and their Steam equivalents) so games don't each have to
    /// hand-roll this against the raw NetworkInterface/IdentityProvider types.
    class NetworkSessionFactory
    {
      public:
        static constexpr const char* DefaultLocalIdentityPath = "data/shared/local_user.txt";

        template<typename A, typename B>
        static void LinkLoopback(A& a, B& b)
        {
            static_assert(std::is_base_of_v<ILoopbackNetwork, A>, "A must implement ILoopbackNetwork");
            static_assert(std::is_base_of_v<NetworkInterface, A>, "A must implement NetworkInterface");
            static_assert(std::is_base_of_v<ILoopbackNetwork, B>, "B must implement ILoopbackNetwork");
            static_assert(std::is_base_of_v<NetworkInterface, B>, "B must implement NetworkInterface");

            a.GetLoopback().SetPeer(&b);
            b.GetLoopback().SetPeer(&a);
        }

        // --- Local (in-process loopback, no real networking) ---

        static void CreateLocalClientServer(const std::string& identityPath = DefaultLocalIdentityPath)
        {
            if (NetworkSession::HasClient() || NetworkSession::HasServer())
                return;

            auto serverNet = std::make_unique<LocalNetwork>();
            auto clientNet = std::make_unique<LocalNetwork>();
            LinkLoopback(*serverNet, *clientNet);
            serverNet->Connect(true);
            clientNet->Connect(false);

            NetworkSession::SetServer(std::make_unique<NetworkServer>(std::move(serverNet), std::make_unique<LocalIdentity>(identityPath)));
            NetworkSession::SetClient(std::make_unique<NetworkClient>(std::move(clientNet), std::make_unique<LocalIdentity>(identityPath)));
        }

        // --- ENet (LAN/WAN) ---

        static void CreateEnetServer(int port, int maxClients, bool localOnly, const std::string& identityPath = DefaultLocalIdentityPath)
        {
            if (NetworkSession::HasServer())
                return;

            auto serverNet = std::make_unique<ENetNetwork>();
            serverNet->Connect(port, maxClients, localOnly);
            NetworkSession::SetServer(std::make_unique<NetworkServer>(std::move(serverNet), std::make_unique<LocalIdentity>(identityPath)));
        }

        static void CreateEnetClient(int port, const std::string& ip, const std::string& identityPath = DefaultLocalIdentityPath)
        {
            if (NetworkSession::HasClient())
                return;

            auto clientNet = std::make_unique<ENetNetwork>();
            clientNet->Connect(port, ip);
            NetworkSession::SetClient(std::make_unique<NetworkClient>(std::move(clientNet), std::make_unique<LocalIdentity>(identityPath)));
        }

        static void CreateEnetClientServer(int port, int maxClients, bool localOnly, const std::string& identityPath = DefaultLocalIdentityPath)
        {
            if (NetworkSession::HasClient() || NetworkSession::HasServer())
                return;

            auto serverNet = std::make_unique<ENetNetwork>();
            serverNet->Connect(port, maxClients, localOnly);
            auto clientNet = std::make_unique<ENetNetwork>();
            clientNet->Connect();
            LinkLoopback(*serverNet, *clientNet);

            NetworkSession::SetServer(std::make_unique<NetworkServer>(std::move(serverNet), std::make_unique<LocalIdentity>(identityPath)));
            NetworkSession::SetClient(std::make_unique<NetworkClient>(std::move(clientNet), std::make_unique<LocalIdentity>(identityPath)));
        }

        // --- Steam ---

        static void CreateSteamServer()
        {
            if (NetworkSession::HasServer())
                return;

            auto serverNet = std::make_unique<SteamNetwork>();
            serverNet->Connect();
            NetworkSession::SetServer(std::make_unique<NetworkServer>(std::move(serverNet), std::make_unique<SteamIdentity>()));
        }

        static void CreateSteamClient(uint64_t hostSteamId)
        {
            if (NetworkSession::HasClient())
                return;

            auto clientNet = std::make_unique<SteamNetwork>();
            clientNet->Connect(hostSteamId);
            NetworkSession::SetClient(std::make_unique<NetworkClient>(std::move(clientNet), std::make_unique<SteamIdentity>()));
        }

        static void CreateSteamClientServer()
        {
            if (NetworkSession::HasClient() || NetworkSession::HasServer())
                return;

            auto serverNet = std::make_unique<SteamNetwork>();
            auto clientNet = std::make_unique<SteamNetwork>();
            LinkLoopback(*serverNet, *clientNet);
            serverNet->Connect();
            clientNet->Connect(0);

            NetworkSession::SetServer(std::make_unique<NetworkServer>(std::move(serverNet), std::make_unique<SteamIdentity>()));
            NetworkSession::SetClient(std::make_unique<NetworkClient>(std::move(clientNet), std::make_unique<SteamIdentity>()));
        }
    };
}
