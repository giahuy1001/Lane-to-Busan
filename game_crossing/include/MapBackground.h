
#pragma once

#include <SFML/Graphics.hpp>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class MapBackground
{
public:
    bool loadTheme(const std::string& season);
    void clear();

    std::vector<int> availableLevelNumbers() const;

    void drawBlock(sf::RenderTarget& target, const std::string& key,
                   std::uint32_t fallbackIndex, float worldStartY,
                   float blockHeight, float cameraY) const;

private:
    struct Asset {
        sf::Texture texture;
        sf::Sprite sprite;
        Asset() : sprite(texture) {}
    };

    const Asset* resolve(const std::string& key, std::uint32_t fallbackIndex) const;
    std::unordered_map<std::string, std::unique_ptr<Asset>> assets_;
    std::vector<std::string> order_;
};
