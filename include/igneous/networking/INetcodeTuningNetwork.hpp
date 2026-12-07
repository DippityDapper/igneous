#pragma once

#include "igneous/networking/ClientConnectionWatchdog.hpp"
#include "igneous/networking/ServerPeerActivityTracker.hpp"

namespace Engine
{
    /// Seam over a transport's timeout/keepalive mechanism, so consumers can reach the
    /// watchdog/tracker without depending on the concrete transport (ENetNetwork, SteamNetwork).
    class INetcodeTuningNetwork
    {
      public:
        virtual ~INetcodeTuningNetwork() = default;

        virtual ClientConnectionWatchdog& GetWatchdog() = 0;

        virtual ServerPeerActivityTracker& GetServerPeers() = 0;
    };
}
