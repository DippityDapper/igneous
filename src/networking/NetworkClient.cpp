#include "igneous/networking/NetworkClient.hpp"

#include "igneous/networking/ILoopbackNetwork.hpp"

namespace Engine
{
    NetworkClient::NetworkClient(std::unique_ptr<NetworkInterface> networkInterface, std::unique_ptr<IdentityProvider> identityProvider)
        : netInterface(std::move(networkInterface))
        , identity(std::move(identityProvider))
    {
        netInterface->onMessageReceived = [this](const NetworkMessage& message)
        { OnNetworkMessageReceived(message); };
    }

    void NetworkClient::OnNetworkMessageReceived(const NetworkMessage& message)
    {
        switch (message.type)
        {
            case NetworkEventType::ServerDisconnected:
                if (onServerDisconnected)
                    onServerDisconnected();
                break;
            case NetworkEventType::ConnectionSuccess:
                if (onConnected)
                    onConnected();
                break;
            case NetworkEventType::ConnectionFailure:
                if (onConnectionFailed)
                    onConnectionFailed();
                break;
            case NetworkEventType::Message:
                router.DispatchMessage(message.peerId, message.data);
                break;
            default:
                break;
        }
    }

    size_t NetworkClient::ConnectToHandler(uint16_t packetType, PacketRouter::Handler handler)
    {
        return router.Connect(packetType, std::move(handler));
    }

    void NetworkClient::DisconnectFromHandler(uint16_t packetType, size_t handlerId)
    {
        router.Disconnect(packetType, handlerId);
    }

    void NetworkClient::SendToServer(const std::vector<uint8_t>& data, TransportType flags)
    {
        netInterface->SendToServer(data, flags);
    }

    bool NetworkClient::IsLocalClient() const
    {
        auto* loopback = dynamic_cast<ILoopbackNetwork*>(netInterface.get());
        return loopback && loopback->GetLoopback().IsLinked();
    }

    std::vector<uint8_t> NetworkClient::GetAuthToken(uint64_t serverId)
    {
        return identity->GetAuthToken(serverId);
    }

    uint64_t NetworkClient::GetMyId()
    {
        if (identity->GetLocalId() <= 0)
            identity->GenerateLocalId();
        return identity->GetLocalId();
    }

    std::string NetworkClient::GetMyUsername()
    {
        if (identity->GetLocalUsername().empty())
            identity->GenerateLocalUsername();
        return identity->GetLocalUsername();
    }

    void NetworkClient::Clean()
    {
        netInterface->onMessageReceived = nullptr;
        netInterface->Clean();
        identity->Clean();
        router.Clear();
    }
}
