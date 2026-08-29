#pragma once

#include <SFML/Graphics.hpp>
#include "UIState.h"
#include <string>
#include <functional>

class Button
{
public:
    enum class Style { Primary, Subtle, Danger, IconOnly };

    Button(const sf::Font& font,
           sf::Vector2f pos, sf::Vector2f size, std::string label,
           Style style = Style::Primary);

    sf::Vector2f position() const { return box_.getPosition(); }

    sf::Vector2f size()     const { return box_.getSize(); }

    sf::FloatRect bounds()  const { return box_.getGlobalBounds(); }

    void setEnabled(bool e);

    bool isEnabled() const { return enabled_; }

    void setFocused(bool f);

    void setLabel(const std::string& s);

    void setAlpha(float a);

    void update(sf::Vector2f mousePos);
    bool contains(sf::Vector2f mousePos) const;
    bool consumeClick(sf::Vector2f mousePos);
    bool consumeEnter();

    void draw(sf::RenderWindow& win, const sf::Font& font);

private:
    sf::RectangleShape box_;
    sf::Text           label_;
    Style              style_;
    bool               enabled_     = true;
    bool               hovered_     = false;
    bool               focused_     = false;
    bool               clickArmed_  = false;
    bool               enterArmed_  = false;
    float              alpha_       = 1.0f;
    bool               fontAttached_= false;

    void applyColors();
};
