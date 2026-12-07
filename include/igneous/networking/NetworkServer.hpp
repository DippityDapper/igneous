#pragma once

#include "igneous/networking/IdentityProvider.hpp"
#include "igneous/networking/NetworkInterface.hpp"
#include "igneous/networking/PacketRouter.hpp"

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>

namespace Engine
{
    /// Engine-level wrapper around a NetworkInterface + IdentityProvider pair on the server
    /// side: routes incoming messages, tracks the clientId<->peerId mapping, and translates
    /// peer connect/disconnect events into plain callbacks. Owns both objects it's constructed with.
    class NetworkServer
    {
      public:
        std::function<void(uint32_t)> onPeerConnected;
        std::function<void(uint32_t)> onPeerDisconnected;

        NetworkServer(std::unique_ptr<NetworkInterface> networkInterface, std::unique_ptr<IdentityProvider> identityProvider);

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

        void ConnectClient(uint64_t clientId, const std::string& username, uint32_t peerId);

        void DisconnectClient(uint64_t clientId);

        uint64_t GetClientId(uint32_t peerId) const;

        std::string GetUsername(uint32_t peerId) const;

        std::string GetUsername(uint64_t clientId) const;

        bool TryGetClientIdByUsername(const std::string& username, uint64_t& outClientId) const;

        uint32_t GetPeerId(uint64_t clientId) const;

        std::vector<uint32_t> GetPeers() const;

        bool IsLocalServer() const;

        void DisconnectPeer(uint32_t peerId);

        void SendToClient(uint32_t peerId, const std::vector<uint8_t>& data, TransportType flags);

        void SendToClient(uint64_t clientId, const std::vector<uint8_t>& data, TransportType flags);

        void Clean();

      private:
        std::unique_ptr<NetworkInterface> netInterface;
        std::unique_ptr<IdentityProvider> identity;
        PacketRouter router{};

        std::unordered_map<uint64_t, uint32_t> clientIdToPeerId{};
        std::unordered_map<uint32_t, uint64_t> peerIdToClientId{};
        std::unordered_map<uint32_t, std::string> peerIdToUsername{};

        void OnNetworkMessageReceived(const NetworkMessage& message);
    };
}
