#pragma once
#include "entity.hpp"
#include "external_object.hpp"
#include "utils.hpp"
#include <chrono>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/norm.hpp>
#include <optional>
#include <processthreadsapi.h>
#include <unordered_set>
#include <vector>

namespace rooLick
{
    class world : public external_object
    {
      public:
        explicit world(uintptr_t address) : external_object(address)
        {
        }
        struct node_info
        {
            uintptr_t ENTITY_BASE; // Entity List Base Address 0x0
            uint32_t ENTITY_STEP;  // Entity Size/Step 0x4
            uint32_t ENTITY_SIZE;  // Entity Count 0x8
        };

        inline const node_info* get_node_info()
        {
            return reinterpret_cast<node_info*>(utils::get_address<0x7C>(address));
        }

        inline uint32_t* get_player_count()
        {
            return reinterpret_cast<uint32_t*>(utils::get_address<0xFC, 0x2C>(address));
        }

        inline std::vector<entity>& get_entity_list()
        {
            // TODO maybe rework this to cache by frame count instead, UB when entity is destroyed in game yet our
            // entity object still lives in the 100 ms gap
            auto now = std::chrono::steady_clock::now();
            if (now - last_entity_list_update >= std::chrono::milliseconds(100))
            {
                update_entity_list();
                last_entity_list_update = now;
            }

            return entity_list;
        }

        template <float MaxDistance = std::numeric_limits<float>::infinity(), typename Predicate = std::nullptr_t>
            requires(std::same_as<std::decay_t<Predicate>, std::nullptr_t> || std::invocable<Predicate, entity&>)
        [[nodiscard]]
        std::optional<entity> get_closest_entity(const glm::vec3* source_pos, Predicate&& filter = nullptr)
        {
            if (!source_pos || MaxDistance <= 0.f)
                return std::nullopt;

            constexpr float max_distance_sq = MaxDistance * MaxDistance;

            entity* closest = nullptr;
            float closest_distance_sq = max_distance_sq;

            for (auto& ent : get_entity_list())
            {
                const auto* pos = ent.get_position();
                if (!pos)
                    continue;

                if constexpr (!std::same_as<std::decay_t<Predicate>, std::nullptr_t>)
                {
                    if (!std::invoke(filter, ent))
                        continue;
                }

                const float distance_sq = glm::distance2(*source_pos, *pos);

                if (distance_sq < closest_distance_sq)
                {
                    closest_distance_sq = distance_sq;
                    closest = &ent;
                }
            }

            if (closest)
                return *closest;

            return std::nullopt;
        }

      private:
        std::chrono::time_point<std::chrono::steady_clock> last_entity_list_update;
        std::vector<entity> entity_list;
        void update_entity_list()
        {
            const node_info* info = get_node_info();
            if (!info)
                return;

            const size_t size = info->ENTITY_SIZE;
            const uintptr_t base = info->ENTITY_BASE;
            const uintptr_t step = info->ENTITY_STEP;

            std::unordered_set<uintptr_t> current_entities;
            current_entities.reserve(size);

            for (size_t i = 0; i < size; ++i)
            {
                uintptr_t addr = base + (i * step);

                while (addr)
                {
                    uintptr_t addressNext = *reinterpret_cast<uintptr_t*>(addr);
                    if (addressNext != 1)
                    {
                        if (uintptr_t actual_entity = utils::get_address<0xC4, 0x4, 0x0>(addr + 0x10))
                        {
                            current_entities.insert(actual_entity);
                        }
                    }

                    addr = addressNext & 0xFFFFFFFE;
                }
            }

            std::erase_if(entity_list, [&](const entity& ent) { return !current_entities.contains(ent.address); });

            for (uintptr_t addr : current_entities)
            {
                auto it = std::find_if(entity_list.begin(), entity_list.end(),
                                       [&](const entity& ent) { return ent.address == addr; });

                if (it == entity_list.end())
                {
                    entity_list.emplace_back(addr);
                }
            }
        }
    };
} // namespace rooLick