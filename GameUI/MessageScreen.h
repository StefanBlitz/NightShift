#pragma once

#include <functional>
#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

#include "ButtonGroup.h"
#include "IScreen.h"

struct MessageButton
{
    std::string label;
    std::function<void()> action;
};

class MessageScreen : public IScreen
{
public:
    MessageScreen(const sf::Font& font, const std::string& title, const std::string& subtitle,
        std::vector<MessageButton> buttons);

    void setSubtitle(const std::string& subtitle);

    void handleEvent(const sf::Event& event) override;
    void update(double deltaSeconds) override;
    void draw(sf::RenderTarget& target) const override;

private:
    sf::Text title_;
    sf::Text subtitle_;
    ButtonGroup buttons_;
};