#pragma once
#include "entity.hpp"
#include "external_object.hpp"
#include "glm/ext/vector_float3.hpp"
#include "utils.hpp"
#include <basetsd.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <glm/vec3.hpp>
#include <optional>
#include <processthreadsapi.h>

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
            return reinterpret_cast<node_info*>(utils::get_address(address, {0x7C}));
        }

        inline uint32_t get_player_count()
        {
            return utils::get_address(address, {0xFC, 0x2C, 0x0});
        }

        static std::optional<entity> get_entity_from_node(const uintptr_t node)
        {
            uintptr_t actual_entity = utils::get_address(node, {0x10, 0xC4, 0x4});
            if (actual_entity)
            {
                return std::optional<entity>(actual_entity);
            }
            return std::nullopt;
        }

        void iterate_nodes(const std::function<void(uintptr_t)>& function)
        {
            if (!get_node_info())
                return;
            const node_info node_info = *get_node_info();
            for (size_t i = 0; i < node_info.ENTITY_SIZE; ++i)
            {
                uintptr_t addr = node_info.ENTITY_BASE + (i * node_info.ENTITY_STEP);
                uintptr_t addressNext;
                do
                {
                    addressNext = *reinterpret_cast<uintptr_t*>(addr);
                    if (addressNext != 1)
                    {
                        function(addr);
                    }
                    addr = addressNext & 0xFFFFFFFE;
                } while ((addressNext & 0xFFFFFFFE) != 0);
            }
        }

        void iterate_entity_list(const std::function<void(entity)>& function)
        {
            iterate_nodes([&function](uintptr_t node) {
                auto entity = get_entity_from_node(node);
                if (entity.has_value())
                {
                    function(entity.value());
                }
            });
        }

        std::optional<entity> get_closest_entity(const glm::vec3* source_pos)
        {
            if (!source_pos)
                return std::nullopt;

            entity closest_entity(0x0);
            float closest_distance = std::numeric_limits<float>::max();
            iterate_entity_list([&](entity ent) {
                if (ent.get_position())
                {
                    float distance = glm::distance(*source_pos, *ent.get_position());
                    if (distance < closest_distance)
                    {
                        closest_distance = distance;
                        closest_entity = ent;
                    }
                }
            });
            if (closest_entity.address)
            {
                return std::optional<entity>(closest_entity);
            }
            else
            {
                return std::nullopt;
            }
        }
    };
} // namespace rooLick