#pragma once
#include "external_object.hpp"
#include "utils.hpp"
#include <cstdint>
#include <glm/vec3.hpp>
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
            int ENTITY_BASE; // Entity List Base Address 0x0
            int ENTITY_STEP; // Entity Size/Step 0x4
            int ENTITY_SIZE; // Entity Count 0x8
        };

        inline const node_info* get_node_info()
        {
            return reinterpret_cast<node_info*>(utils::get_address(address, {0x7C}));
        }

        inline uint32_t get_player_count()
        {
            return utils::get_address(address, {0xFC, 0x2C, 0x0});
        }

        void get_entity_list()
        {
        }
    };
} // namespace rooLick