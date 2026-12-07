#pragma once

#include "igneous/networking/IdentityProvider.hpp"
#include "igneous/networking/NetworkInterface.hpp"
#include "igneous/networking/PacketRouter.hpp"

#include <functional>
#include <memory>

namespace Engine
{
    /// Engine-level wrapper around a NetworkInterface + IdentityProvider pair: routes
    /// incoming messages to per-packet-type handlers and translates connection lifecycle
    /// events into plain callbacks. Owns both objects it's constructed with.
    class NetworkClient
    {
      public:
        std::function<void()> onServerDisconnected;
        std::function<void()> onConnected;
        std::function<void()> onConnectionFailed;

        NetworkClient(std::unique_ptr<NetworkInterface> networkInterface, std::unique_ptr<IdentityProvider> identityProvider);

        NetworkInterface* GetNetworkInterface() const
        {
            return netInterface.get();
        }

        IdentityProvider* GetIdentityProvider() const
        {
            return identity.get();
        }

        size_t ConnectToHandler(uint16_t packetType, PacketRouter::Handler handler);

        void DisconnectFromHandler(uint16_t packetType, size_t handlerId);

        void SendToServer(const std::vector<uint8_t>& data, TransportType flags);

        bool IsLocalClient() const;

        std::vector<uint8_t> GetAuthToken(uint64_t serverId);

        uint64_t GetMyId();

        std::string GetMyUsername();

        void Clean();

      private:
        std::unique_ptr<NetworkInterface> netInterface;
        std::unique_ptr<IdentityProvider> identity;
        PacketRouter router{};

        void OnNetworkMessageReceived(const NetworkMessage& message);
    };
}
