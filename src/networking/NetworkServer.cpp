#include "igneous/networking/NetworkServer.hpp"

#include "igneous/networking/ILoopbackNetwork.hpp"
#include "igneous/networking/IPeerDisconnectNetwork.hpp"
#include "igneous/networking/NetworkPeerIds.hpp"

namespace Engine
{
    NetworkServer::NetworkServer(std::unique_ptr<NetworkInterface> networkInterface, std::unique_ptr<IdentityProvider> identityProvider)
        : netInterface(std::move(networkInterface))
        , identity(std::move(identityProvider))
    {
        netInterface->onMessageReceived = [this](const NetworkMessage& message)
        { OnNetworkMessageReceived(message); };
    }

    void NetworkServer::OnNetworkMessageReceived(const NetworkMessage& message)
    {
        switch (message.type)
        {
            case NetworkEventType::ClientConnected:
                if (onPeerConnected)
                    onPeerConnected(message.peerId);
                break;
            case NetworkEventType::ClientDisconnected:
                if (onPeerDisconnected)
                    onPeerDisconnected(message.peerId);
                break;
            case NetworkEventType::Message:
                router.DispatchMessage(message.peerId, message.data);
                break;
            default:
                break;
        }
    }

    size_t NetworkServer::ConnectToHandler(uint16_t packetType, PacketRouter::Handler handler)
    {
        return router.Connect(packetType, std::move(handler));
    }

    void NetworkServer::DisconnectFromHandler(uint16_t packetType, size_t handlerId)
    {
        router.Disconnect(packetType, handlerId);
    }

    void NetworkServer::ConnectClient(uint64_t clientId, const std::string& username, uint32_t peerId)
    {
        if (peerId == NetworkPeerIds::Invalid)
            return;
        if (clientIdToPeerId.contains(clientId) || peerIdToClientId.contains(peerId))
            return;

        clientIdToPeerId[clientId] = peerId;
        peerIdToClientId[peerId] = clientId;
        peerIdToUsername[peerId] = username;
    }

    void NetworkServer::DisconnectClient(uint64_t clientId)
    {
        auto it = clientIdToPeerId.find(clientId);
        if (it == clientIdToPeerId.end())
            return;

        uint32_t peerId = it->second;
        clientIdToPeerId.erase(it);
        peerIdToClientId.erase(peerId);
        peerIdToUsername.erase(peerId);

        if (peerId != NetworkPeerIds::Local)
        {
            if (auto* disconnectNetwork = dynamic_cast<IPeerDisconnectNetwork*>(netInterface.get()))
                disconnectNetwork->DisconnectPeer(peerId);
        }
    }

    uint64_t NetworkServer::GetClientId(uint32_t peerId) const
    {
        auto it = peerIdToClientId.find(peerId);
        return it != peerIdToClientId.end() ? it->second : 0;
    }

    std::string NetworkServer::GetUsername(uint32_t peerId) const
    {
        auto it = peerIdToUsername.find(peerId);
        return it != peerIdToUsername.end() ? it->second : "";
    }

    std::string NetworkServer::GetUsername(uint64_t clientId) const
    {
        return GetUsername(GetPeerId(clientId));
    }

    bool NetworkServer::TryGetClientIdByUsername(const std::string& username, uint64_t& outClientId) const
    {
        if (username.empty())
            return false;

        for (const auto& [peerId, peerUsername]: peerIdToUsername)
        {
            if (peerUsername != username)
                continue;

            auto it = peerIdToClientId.find(peerId);
            if (it == peerIdToClientId.end())
                continue;

            outClientId = it->second;
            return true;
        }

        return false;
    }

    uint32_t NetworkServer::GetPeerId(uint64_t clientId) const
    {
        auto it = clientIdToPeerId.find(clientId);
        return it != clientIdToPeerId.end() ? it->second : NetworkPeerIds::Invalid;
    }

    std::vector<uint32_t> NetworkServer::GetPeers() const
    {
        std::vector<uint32_t> peers;
        peers.reserve(peerIdToClientId.size());
        for (const auto& [peerId, clientId]: peerIdToClientId)
            peers.push_back(peerId);
        return peers;
    }

    bool NetworkServer::IsLocalServer() const
    {
        auto* loopback = dynamic_cast<ILoopbackNetwork*>(netInterface.get());
        return loopback && loopback->GetLoopback().IsLinked();
    }

    void NetworkServer::DisconnectPeer(uint32_t peerId)
    {
        if (auto* disconnectNetwork = dynamic_cast<IPeerDisconnectNetwork*>(netInterface.get()))
            disconnectNetwork->DisconnectPeer(peerId);
    }

    void NetworkServer::SendToClient(uint32_t peerId, const std::vector<uint8_t>& data, TransportType flags)
    {
        netInterface->SendToClient(peerId, data, flags);
    }

    void NetworkServer::SendToClient(uint64_t clientId, const std::vector<uint8_t>& data, TransportType flags)
    {
        netInterface->SendToClient(GetPeerId(clientId), data, flags);
    }

    void NetworkServer::Clean()
    {
        netInterface->onMessageReceived = nullptr;
        netInterface->Clean();
        identity->Clean();
        clientIdToPeerId.clear();
        peerIdToClientId.clear();
        peerIdToUsername.clear();
        router.Clear();
    }
}
