#pragma once

#include <string>

namespace chzdr
{

struct DeviceIdentityResult
{
    bool success = false;
    std::string deviceId;
    std::string error;
};

// Читает 8-байтовый UUID MT7986 из NVMEM по указанному смещению.
// Путь и смещение задаются параметрами для изолированного тестирования.
DeviceIdentityResult readSocUuid(
    const std::string& nvmemPath = "/sys/bus/nvmem/devices/nvmem0/nvmem",
    long long offset = 0x140);

} // namespace chzdr
