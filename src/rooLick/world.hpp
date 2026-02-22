#pragma once
#include "entity.hpp"
#include "external_object.hpp"
#include "utils.hpp"
#include <chrono>
#include <optional>
#include <processthreadsapi.h>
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
            auto now = std::chrono::steady_clock::now();
            if (now - last_entity_list_update >= std::chrono::milliseconds(200))
            {
                update_entity_list();
                last_entity_list_update = now;
            }

            return entity_list;
        }

        std::optional<entity> get_closest_entity(const glm::vec3* source_pos)
        {
            if (!source_pos)
                return std::nullopt;

            entity closest_entity(0x0);
            float closest_distance = std::numeric_limits<float>::max();
            for (auto& ent : get_entity_list())
            {
                if (ent.get_position())
                {
                    float distance = glm::distance(*source_pos, *ent.get_position());
                    if (distance < closest_distance)
                    {
                        closest_distance = distance;
                        closest_entity = ent;
                    }
                }
            }

            if (closest_entity.address)
            {
                return std::optional<entity>(closest_entity);
            }
            else
            {
                return std::nullopt;
            }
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

            entity_list.clear();
            if (entity_list.capacity() < size)
                entity_list.reserve(size);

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
                            entity_list.emplace_back(actual_entity);
                        }
                    }
                    addr = addressNext & 0xFFFFFFFE;
                }
            }
        }
    };
} // namespace rooLick