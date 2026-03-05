#pragma once
#include "entity.hpp"
#include "external_object.hpp"
#include "imgui.h"
#include "utils.hpp"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/norm.hpp>
#include <imgui.h>
#include <optional>
#include <processthreadsapi.h>
#include <reshade.hpp>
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
            int current_frame = ImGui::GetFrameCount();
            if (current_frame != last_entity_list_frame_count)
            {
                update_entity_list();
                last_entity_list_frame_count = current_frame;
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
        int last_entity_list_frame_count = 0;
        std::unordered_set<uintptr_t> m_current_entities;
        std::vector<entity> entity_list;

        void update_entity_list()
        {
            // TODO use unordered_map for entity list instead have node ptr as the key
            const node_info* info = get_node_info();
            if (!info)
                return;

            const size_t size = info->ENTITY_SIZE;
            const uintptr_t base = info->ENTITY_BASE;
            const uintptr_t step = info->ENTITY_STEP;

            m_current_entities.clear();

            for (size_t i = 0; i < size; ++i)
            {
                uintptr_t addr = base + i * step;

                while (addr)
                {
                    const uintptr_t next = *reinterpret_cast<const uintptr_t*>(addr);
                    if (next != 1)
                    {
                        if (uintptr_t actual = utils::get_address<0xC4, 0x4, 0x0>(addr + 0x10))
                        {
                            m_current_entities.insert(actual);
                        }
                    }
                    addr = next & 0xFFFFFFFE;
                }
            }

            auto new_end = std::remove_if(entity_list.begin(), entity_list.end(), [&](const entity& ent) {
                return !m_current_entities.erase(ent.address); // erase returns true if it existed
            });

            entity_list.erase(new_end, entity_list.end());
            for (uintptr_t addr : m_current_entities)
            {
                entity_list.emplace_back(addr);
            }
        }
    };
} // namespace rooLick