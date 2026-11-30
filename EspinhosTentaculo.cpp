#include "EspinhosTentaculo.h"
#include <cmath>
#include <cstdlib>

EspinhosTentaculo::EspinhosTentaculo(const sf::Vector2f& posicao)
    : Obstaculo(
        sf::Vector2f(posicao.x, posicao.y),
        sf::Vector2f(60.f, 22.f),
        sf::Color(150, 20, 40),
        true
      ),
      texturaCarregada(false),
      danosidade(2),
      tempoPulso(0.f),
      tempoVariante(0.f) {

    if (textura.loadFromFile("espinhos.png")) {
        textura.setSmooth(false);
        sprite.setTexture(textura);

        sf::Vector2u tam = textura.getSize();

        if (tam.x > 0 && tam.y > 0) {
            float escala = 68.f / static_cast<float>(tam.x);
            sprite.setScale(escala, escala);
            texturaCarregada = true;
            pFig = &sprite;
        }
    }
}

void EspinhosTentaculo::executar() {
    float deltaTime = pGG ? pGG->getDeltaTime() : 0.016f;

    Obstaculo::executar();

    // Chance de 1 em 1000 de deixar de causar dano
    if (danoso && std::rand() % 1000 == 0) {
        danoso = false;
        tempoVariante = 0.f;
    }

    tempoPulso += deltaTime * 4.f;

    sf::Uint8 brilho = static_cast<sf::Uint8>(
        215 + 40 * std::sin(tempoPulso)
    );

    float porcentagem = 0.f;

    if (!danoso) {
        tempoVariante += deltaTime;

        // Mudanca para a cor rara (1,2 segundo)
        if (tempoVariante < 1.2f) {
            porcentagem = tempoVariante / 1.2f;
        }

        // Tempo que permanece azul (5 segundos)
        else if (tempoVariante < 6.2f) {
            porcentagem = 1.f;
        }

        // Mudanca de volta para a cor normal (1,2 segundo)
        else if (tempoVariante < 7.4f) {
            porcentagem = 1.f - (tempoVariante - 6.2f) / 1.2f;
        }

        // Volta a causar dano
        else {
            danoso = true;
            tempoVariante = 0.f;
            porcentagem = 0.f;
        }
    }

    if (texturaCarregada) {
        sprite.setColor(sf::Color(
            static_cast<sf::Uint8>(255 + (80 - 255) * porcentagem),
            static_cast<sf::Uint8>(brilho + (255 - brilho) * porcentagem),
            static_cast<sf::Uint8>(brilho + (220 - brilho) * porcentagem)
        ));
    }
    else {
        corpo.setFillColor(sf::Color(
            static_cast<sf::Uint8>(brilho + (80 - brilho) * porcentagem),
            static_cast<sf::Uint8>(20 + (255 - 20) * porcentagem),
            static_cast<sf::Uint8>(40 + (220 - 40) * porcentagem)
        ));
    }
}

void EspinhosTentaculo::obstacular(Jogador* pJog) {
    if (!pJog || !danoso) return;

    if (pJog->getLimites().intersects(getLimites())) {
        pJog->receberDano(danosidade);
    }
}

void EspinhosTentaculo::desenhar() {
    if (!pGG) return;

    if (texturaCarregada && pFig == &sprite) {
        sf::FloatRect limites = getLimites();
        sf::FloatRect img = sprite.getLocalBounds();

        float largura = img.width * sprite.getScale().x;
        float altura = img.height * sprite.getScale().y;

        sprite.setPosition(
            limites.left + (limites.width - largura) / 2.f,
            limites.top + limites.height - altura + 3.f
        );
    }

    if (pFig) {
        pGG->desenharElemento(*pFig);
    }
}

void EspinhosTentaculo::salvar() {
    salvarDataBuffer();
}
