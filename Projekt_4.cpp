#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>    
#include <array>
#include "Stone.h"
#include "Paletka.h"
#include "BlockData.h"



class Pilka
{
private:
    float x, y;   
    float vx, vy; 
    float promien;
    sf::CircleShape ksztalt;

public:
 
    Pilka(float startX, float startY, float startVx, float startVy, float r)
        : x(startX), y(startY), vx(startVx), vy(startVy), promien(r)
    {
        ksztalt.setRadius(promien);
        ksztalt.setOrigin(promien, promien);
        ksztalt.setPosition(x, y);
        ksztalt.setFillColor(sf::Color::White);
    }

    void przesun(float dt)
    {
        x += vx * dt;
        y += vy * dt;
        ksztalt.setPosition(x, y);
    }

    void odbijPoziomo()
    {
        vx = -vx;
    }

    void odbijPionowo()
    {
        vy = -vy;
    }

    void kolizjaSciany(float szerokoscOkna, float wysokoscOkna)
    {
        if (x - promien <= 0.f)
        {
            odbijPoziomo();
            x = promien; 
            std::cout << "HIT LEWA SCIANA\n";
        }

        else if (x + promien >= szerokoscOkna)
        {
            odbijPoziomo();
            x = szerokoscOkna - promien; 
            std::cout << "HIT PRAWA SCIANA\n";
        }

        if (y - promien <= 0.f)
        {
            odbijPionowo();
            y = promien; 
            std::cout << "HIT SUFIT\n";
        }
    }
    
    bool kolizjaZPaletka(const Paletka& paletka)
    {
        float palX = paletka.getX();
        float palY = paletka.getY();
        float palW = paletka.getSzerokosc();
        float palH = paletka.getWysokosc();

        float palLewo = palX - palW / 2.f;
        float palPrawo = palX + palW / 2.f;
        float palGora = palY - palH / 2.f;

        bool wPoziomie = (x >= palLewo && x <= palPrawo);
        bool wPionie = (y + promien >= palGora) && (y - promien < palGora);

        if (wPoziomie && wPionie)
        {
            vy = -std::abs(vy); 
            y = palGora - promien; 

            return true;
        }

        return false;
    }

    bool kolizjaZBlokiem(Stone& blok)
    {
        if (blok.isDestroyed())
            return false;

        sf::FloatRect rect = blok.getGlobalBounds();
        float closestX = std::max(rect.left, std::min(x, rect.left + rect.width));
        float closestY = std::max(rect.top, std::min(y, rect.top + rect.height));

        float dx = x - closestX;
        float dy = y - closestY;

        if (dx * dx + dy * dy <= promien * promien)
        {
            vy = -vy;

            blok.trafienie();
            return true;
        }
        return false;
    }

    void rysuj(sf::RenderTarget& cel)
    {
        cel.draw(ksztalt);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getPromien() const { return promien; }
};

int main()
{
    const float SZEROKOSC = 640.f;
    const float WYSOKOSC = 480.f;
    sf::RenderWindow okno({ (unsigned)SZEROKOSC, (unsigned)WYSOKOSC }, "Arkanoid test - SFML (Delta Time)");

    okno.setFramerateLimit(60);

    const float PREDKOSC_PALETKI = 480.f; 
    const float PREDKOSC_PILKI_VX = 240.f; 
    const float PREDKOSC_PILKI_VY = 180.f; 

    Paletka pal(SZEROKOSC / 2.f, WYSOKOSC - 40.f, 100.f, 20.f, PREDKOSC_PALETKI);
    Pilka pilka(SZEROKOSC / 2.f, 200.f, PREDKOSC_PILKI_VX, PREDKOSC_PILKI_VY, 8.f);
    std::vector<Stone> bloki;

    const int KOLUMNY = 8;
    const int WIERSZE = 4;
    const float ODS = 5.f;
    sf::Vector2f rozmiarBloku(70.f, 25.f);

    for (int r = 0; r < WIERSZE; r++)
    {
        for (int c = 0; c < KOLUMNY; c++)
        {
            bloki.emplace_back(
                sf::Vector2f(40.f + c * (rozmiarBloku.x + ODS),
                    40.f + r * (rozmiarBloku.y + ODS)),
                rozmiarBloku,
                3
            );
        }
    }

    sf::Clock zegar;
    int licznikKlatek = 0;

    while (okno.isOpen())
    {
        float dt = zegar.restart().asSeconds();

        sf::Event zdarzenie;
        while (okno.pollEvent(zdarzenie))
        {
            if (zdarzenie.type == sf::Event::Closed)
                okno.close();
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        {
            pal.przesunLewo(dt);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        {
            pal.przesunPrawo(dt);
        }
        pal.trzymajWRamach(SZEROKOSC);

        pilka.przesun(dt);

        pilka.kolizjaSciany(SZEROKOSC, WYSOKOSC);

        if (pilka.kolizjaZPaletka(pal))
        {
            std::cout << "HIT PADDLE\n";
        }

        if (pilka.getY() - pilka.getPromien() > WYSOKOSC)
        {
            std::cout << "MISS! KONIEC GRY\n";
            okno.close();
        }

        if (licznikKlatek % 60 == 0)
        {
            std::cout << "DEBUG: x=" << pilka.getX() << " y=" << pilka.getY()
                << " vx=" << pilka.getVx() << " vy=" << pilka.getVy() << std::endl;
        }

        for (Stone& blok : bloki)
        {
            if (pilka.kolizjaZBlokiem(blok))
            {
                std::cout << "HIT BLOCK\n";
            }
        }

        licznikKlatek++;

        okno.clear(sf::Color(20, 20, 30));
        pal.rysuj(okno);
        pilka.rysuj(okno);
        for (const Stone& blok : bloki)
            blok.rysuj(okno);
        okno.display();
    }
    return 0;
}