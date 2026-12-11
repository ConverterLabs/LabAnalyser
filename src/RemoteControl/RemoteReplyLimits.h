#pragma once

#include <cstddef>
#include <cstdint>

namespace RemoteReplyLimits {

// Older servers ignore GET payloads. Older clients do not send this marker.
constexpr char LargeVectorRequest[] = "large-vector-v1";
constexpr std::size_t HeaderBytes = 1 + sizeof(uint32_t);
constexpr std::size_t LegacyReplyBytes = 1024 * 1024;
constexpr std::size_t LargeVectorReplyBytes = 1024 * LegacyReplyBytes;

}
