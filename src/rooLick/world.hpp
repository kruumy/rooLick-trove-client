#pragma once
#include "deep_pointer.hpp"
#include "entity.hpp"
#include "external_object.hpp"
#include <cstdint>
#include <glm/vec3.hpp>
#include <optional>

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
            int ENTITY_BASE; // Entity List Base Address 0x0
            int ENTITY_STEP; // Entity Size/Step 0x4
            int ENTITY_SIZE; // Entity Count 0x8
        };

        deep_pointer<node_info> node_info{address, {0x7C}};

        deep_pointer<int> player_count{address, {0xFC, 0x2C}};

        std::optional<entity> get_entity(int i)
        {
            if (!node_info || !node_info->ENTITY_BASE)
            {
                return std::nullopt;
            }
            uintptr_t result_addr = node_info->ENTITY_BASE + (i * node_info->ENTITY_STEP);
        }
    };
} // namespace rooLick