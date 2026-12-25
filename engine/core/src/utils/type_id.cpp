#include <engine/utils/type_id.h>

#include <EASTL/unordered_map.h>

#include <mutex>

namespace engine::utils
{
    namespace
    {
        eastl::unordered_map<std::string, type_id, eastl::string_hash<std::string>> TypesStorage;
        std::mutex TypesStorageMutex;
    }

    type_id get_type_id(const std::string_view name)
    {
        const std::lock_guard lock(TypesStorageMutex);
        const auto [iter, inserted] = TypesStorage.try_emplace(std::string(name), TypesStorage.size());
        return iter->second;
    }

    std::string_view get_type_name(const type_id id)
    {
        const std::lock_guard lock(TypesStorageMutex);
        const auto iter = eastl::find_if(TypesStorage.begin(), TypesStorage.end(), [id](const eastl::pair<std::string, type_id>& pair) {
            return pair.second == id;
        });
        return iter != TypesStorage.end() ? iter->first : std::string_view{};
    }
}
