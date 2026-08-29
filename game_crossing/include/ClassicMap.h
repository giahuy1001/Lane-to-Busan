#pragma once

#include "EndlessMap.h"
#include <vector>

class ClassicMap
{
public:
    void init(int level)
    {
        m_blocks.clear();

        if (level <= 5)
        {
            m_blocks.reserve(1);

            MapBlock block;
            block.blockID = 0;
            block.mapImageKey = "map_level_" + std::to_string(level);
            block.biome = BiomeType::Urban; 
            block.startY = -EndlessMap::BLOCK_HEIGHT * 1;
            block.endY = 0;

            loadMapFromFile(level, block.lanes, block.manholeCols, block.shieldCols);

            m_blocks.push_back(block);
        }
        else
        {
            m_blocks.reserve(2);

            for (int i = 0; i < 2; ++i)
            {
                MapBlock block;
                block.blockID = static_cast<std::uint32_t>(i);
                block.mapImageKey = "map_level_" + std::to_string(level) + (i == 0 ? "" : ".1");

                block.biome = (i == 0) ? BiomeType::Urban : BiomeType::Desert;

                block.startY = -EndlessMap::BLOCK_HEIGHT * (i + 1);
                block.endY = -EndlessMap::BLOCK_HEIGHT * i;

                if (i == 0)
                {
                    loadMapFromFile(level, block.lanes, block.manholeCols, block.shieldCols);
                }
                else
                {
                    std::string filename = "assets/map/map_level_" + std::to_string(level) + ".1.txt";
                    loadMapFromFile(filename, block.lanes, block.manholeCols, block.shieldCols);
                }

                m_blocks.push_back(block);
            }
        }
    }
    float topLimit() const { return m_blocks.empty() ? 0.f : m_blocks.back().startY; }
    float bottomLimit() const { return m_blocks.empty() ? 0.f : m_blocks.front().endY; }
    std::vector<MapBlock>& getMutableBlocks() { return m_blocks; }
    const std::vector<MapBlock>& getBlocks() const { return m_blocks; }

private:
    std::vector<MapBlock> m_blocks;
};
