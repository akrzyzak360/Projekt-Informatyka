#pragma once
#include <SFML/Graphics.hpp>
#include <array>

class Stone : public sf::RectangleShape
{
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    {
        m_punktyZycia = L;
        m_jestZniszczony = false;
        setSize(rozmiar);
        this->setPosition(startPos);
        setOutlineThickness(0.f);
        aktualizujKolor();
    }
    void aktualizujKolor()
    {
        this->setFillColor(m_colorLUT[m_punktyZycia]);
    };

    void rysuj(sf::RenderTarget& cel) const
    {
        if (!m_jestZniszczony)
        {
            cel.draw(*this);
        }
    }

    void trafienie()
    {
        if (m_jestZniszczony)
        {
            return;
        }

        m_punktyZycia -= 1;
        aktualizujKolor();

        if (m_punktyZycia <= 0)
        {
            m_jestZniszczony = true;
            return;
        }
    }

    bool isDestroyed() const { return m_jestZniszczony; }
};