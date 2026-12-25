#include "device_identity.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{

constexpr long long kTestOffset = 16;

void require(bool condition, const std::string& message)
{
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}

std::filesystem::path writeFixture(const std::string& name,
                                   const std::vector<unsigned char>& bytes)
{
    const auto path = std::filesystem::temp_directory_path() /
                      ("chzdr-device-identity-" + name + ".bin");
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    require(output.is_open(), "Не удалось создать тестовый файл");

    if (!bytes.empty())
    {
        output.write(reinterpret_cast<const char*>(bytes.data()),
                     static_cast<std::streamsize>(bytes.size()));
    }
    output.close();
    return path;
}

void testValidUuid()
{
    std::vector<unsigned char> bytes(kTestOffset, 0xA5);
    const std::vector<unsigned char> uuid{
        0xF5, 0xEE, 0x30, 0xC0, 0x62, 0x78, 0x5A, 0x90};
    bytes.insert(bytes.end(), uuid.begin(), uuid.end());

    const auto path = writeFixture("valid", bytes);
    const auto result = chzdr::readSocUuid(path.string(), kTestOffset);
    std::filesystem::remove(path);

    require(result.success, "Корректный UUID должен быть принят");
    require(result.deviceId == "f5ee30c062785a90",
            "UUID должен форматироваться в 16 строчных hex-символов");
}

void testShortInput()
{
    const auto path = writeFixture("short", std::vector<unsigned char>(kTestOffset + 7, 0x12));
    const auto result = chzdr::readSocUuid(path.string(), kTestOffset);
    std::filesystem::remove(path);

    require(!result.success, "Короткие данные должны быть отклонены");
}

void testInvalidValues()
{
    for (const unsigned char value : {0x00, 0xFF})
    {
        const auto path = writeFixture(
            value == 0x00 ? "zero" : "ones",
            std::vector<unsigned char>(kTestOffset + 8, value));
        const auto result = chzdr::readSocUuid(path.string(), kTestOffset);
        std::filesystem::remove(path);
        require(!result.success, "Недопустимое UUID-значение должно быть отклонено");
    }
}

void testMissingFile()
{
    const auto result = chzdr::readSocUuid(
        (std::filesystem::temp_directory_path() / "chzdr-nonexistent-nvmem").string(),
        kTestOffset);
    require(!result.success, "Отсутствующий NVMEM должен приводить к ошибке");
}

} // namespace

int main()
{
    try
    {
        testValidUuid();
        testShortInput();
        testInvalidValues();
        testMissingFile();
        std::cout << "Все тесты device_identity пройдены" << std::endl;
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Ошибка теста device_identity: " << error.what() << std::endl;
        return 1;
    }
}
