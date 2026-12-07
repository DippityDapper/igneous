#pragma once

#include <cstdint>
#include <functional>
#include <unordered_map>
#include <vector>

#include "igneous/networking/Serializer.hpp"

namespace Engine
{
    /// Packet dispatch keyed on a raw wire-format ushort, not a shared enum — the transport
    /// layer never owns a concrete packet catalog. Each consuming system defines its own
    /// packet-type enum and casts to uint16_t when registering/sending.
    class PacketRouter
    {
      public:
        using Handler = std::function<void(uint32_t peerId, const std::vector<uint8_t>& data)>;

        size_t Connect(uint16_t type, Handler handler);

        void Dispatch(uint16_t type, uint32_t peerId, const std::vector<uint8_t>& data);

        void DispatchMessage(uint32_t peerId, const std::vector<uint8_t>& data);

        void Disconnect(uint16_t type, size_t handlerId);

        void Clear();

      private:
        struct HandlerEntry
        {
            size_t id = 0;
            Handler handler{};
        };

        std::unordered_map<uint16_t, std::vector<HandlerEntry>> handlers{};
        size_t nextHandlerId = 1;
    };
}
