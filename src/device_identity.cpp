#include "device_identity.hpp"

#include <array>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace chzdr
{
namespace
{

constexpr std::size_t kSocUuidSize = 8;

DeviceIdentityResult failure(const std::string& message)
{
    DeviceIdentityResult result;
    result.error = message;
    return result;
}

} // namespace

DeviceIdentityResult readSocUuid(const std::string& nvmemPath, long long offset)
{
    if (nvmemPath.empty())
    {
        return failure("Не задан путь к NVMEM");
    }

    if (offset < 0)
    {
        return failure("Некорректное смещение UUID в NVMEM");
    }

    std::ifstream input(nvmemPath, std::ios::binary);
    if (!input.is_open())
    {
        return failure("Не удалось открыть NVMEM: " + nvmemPath);
    }

    input.seekg(static_cast<std::streamoff>(offset), std::ios::beg);
    if (!input.good())
    {
        return failure("Не удалось перейти к UUID в NVMEM");
    }

    std::array<unsigned char, kSocUuidSize> bytes{};
    input.read(reinterpret_cast<char*>(bytes.data()),
               static_cast<std::streamsize>(bytes.size()));

    if (input.gcount() != static_cast<std::streamsize>(bytes.size()))
    {
        return failure("NVMEM содержит меньше 8 байт по смещению UUID");
    }

    bool allZero = true;
    bool allOnes = true;
    for (const unsigned char value : bytes)
    {
        allZero = allZero && (value == 0x00);
        allOnes = allOnes && (value == 0xFF);
    }

    if (allZero)
    {
        return failure("UUID SoC содержит только нулевые байты");
    }

    if (allOnes)
    {
        return failure("UUID SoC содержит только байты 0xFF");
    }

    std::ostringstream formatted;
    formatted << std::hex << std::nouppercase << std::setfill('0');
    for (const unsigned char value : bytes)
    {
        formatted << std::setw(2) << static_cast<unsigned int>(value);
    }

    DeviceIdentityResult result;
    result.success = true;
    result.deviceId = formatted.str();
    return result;
}

} // namespace chzdr
