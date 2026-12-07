#pragma once

#include "igneous/networking/NetworkSession.hpp"

#include <string>
#include <vector>

namespace Engine
{
    /// Static façade over the current NetworkSession — the surface most game code should
    /// actually call through, rather than reaching into NetworkSession/NetworkClient/
    /// NetworkServer directly.
    class NetworkAPI
    {
      public:
        static bool HasClient()
        {
            return NetworkSession::HasClient();
        }

        static bool HasServer()
        {
            return NetworkSession::HasServer();
        }

        static NetworkClient* GetClient()
        {
            return NetworkSession::client.get();
        }

        static NetworkServer* GetServer()
        {
            return NetworkSession::server.get();
        }

        /// Drives both transports' Poll(). Must be called every frame — a real ENet/Steam
        /// transport never delivers anything otherwise (loopback only survives skipping this
        /// because it dispatches synchronously).
        static void Poll()
        {
            if (NetworkSession::server)
                NetworkSession::server->GetNetworkInterface()->Poll();
            if (NetworkSession::client)
                NetworkSession::client->GetNetworkInterface()->Poll();
        }

        static size_t ConnectClientHandler(uint16_t packetType, PacketRouter::Handler handler)
        {
            return NetworkSession::client ? NetworkSession::client->ConnectToHandler(packetType, std::move(handler)) : 0;
        }

        static void DisconnectClientHandler(uint16_t packetType, size_t handlerId)
        {
            if (NetworkSession::client)
                NetworkSession::client->DisconnectFromHandler(packetType, handlerId);
        }

        static void SendToServer(const std::vector<uint8_t>& data, TransportType flags)
        {
            if (NetworkSession::client)
                NetworkSession::client->SendToServer(data, flags);
        }

        static uint64_t GetMyClientId()
        {
            return NetworkSession::client ? NetworkSession::client->GetMyId() : 0;
        }

        static std::string GetMyUsername()
        {
            return NetworkSession::client ? NetworkSession::client->GetMyUsername() : "";
        }

        static bool IsLocalClient()
        {
            return NetworkSession::client && NetworkSession::client->IsLocalClient();
        }

        static size_t ConnectServerHandler(uint16_t packetType, PacketRouter::Handler handler)
        {
            return NetworkSession::server ? NetworkSession::server->ConnectToHandler(packetType, std::move(handler)) : 0;
        }

        static void DisconnectServerHandler(uint16_t packetType, size_t handlerId)
        {
            if (NetworkSession::server)
                NetworkSession::server->DisconnectFromHandler(packetType, handlerId);
        }

        static void RegisterClient(uint64_t clientId, const std::string& username, uint32_t peerId)
        {
            if (NetworkSession::server)
                NetworkSession::server->ConnectClient(clientId, username, peerId);
        }

        static void UnregisterClient(uint64_t clientId)
        {
            if (NetworkSession::server)
                NetworkSession::server->DisconnectClient(clientId);
        }

        static void SendToClient(uint32_t peerId, const std::vector<uint8_t>& data, TransportType flags)
        {
            if (NetworkSession::server)
                NetworkSession::server->SendToClient(peerId, data, flags);
        }

        static void SendToClient(uint64_t clientId, const std::vector<uint8_t>& data, TransportType flags)
        {
            if (NetworkSession::server)
                NetworkSession::server->SendToClient(clientId, data, flags);
        }

        static uint64_t GetClientId(uint32_t peerId)
        {
            return NetworkSession::server ? NetworkSession::server->GetClientId(peerId) : 0;
        }

        static std::string GetUsername(uint64_t clientId)
        {
            return NetworkSession::server ? NetworkSession::server->GetUsername(clientId) : "";
        }

        static bool TryGetClientIdByUsername(const std::string& username, uint64_t& outClientId)
        {
            return NetworkSession::server && NetworkSession::server->TryGetClientIdByUsername(username, outClientId);
        }

        static uint32_t GetPeerId(uint64_t clientId)
        {
            return NetworkSession::server ? NetworkSession::server->GetPeerId(clientId) : 0;
        }

        static std::vector<uint32_t> GetServerPeers()
        {
            return NetworkSession::server ? NetworkSession::server->GetPeers() : std::vector<uint32_t>{};
        }

        static bool IsLocalServer()
        {
            return NetworkSession::server && NetworkSession::server->IsLocalServer();
        }

        static void Clean()
        {
            NetworkSession::Clean();
        }
    };
}
