#include "TroncoCaido.h"
#include <cmath>
#include <cstdlib>

TroncoCaido::TroncoCaido(const sf::Vector2f& posicao)
    : Obstaculo(
        sf::Vector2f(posicao.x, posicao.y),
        sf::Vector2f(65.f, 18.f),
        sf::Color(110, 65, 25),
        false
      ),
      largura(65.f),
      texturaCarregada(false),
      invisivel(false),
      tempoInvisivel(0.f) {

    if (textura.loadFromFile("tronco.png")) {
        textura.setSmooth(false);
        sprite.setTexture(textura);

        sf::Vector2u tam = textura.getSize();
        if (tam.x > 0 && tam.y > 0) {
            // 75.f faz o tronco visivel (~87% da imagem) bater exatamente com os 65px da hitbox
            float escala = 75.f / static_cast<float>(tam.x);
            sprite.setScale(escala, escala);
            texturaCarregada = true;
            pFig = &sprite;
        }
    }
}

void TroncoCaido::executar() {
    float deltaTime = pGG ? pGG->getDeltaTime() : 0.016f;
    Obstaculo::executar();

    if (invisivel) {
        tempoInvisivel -= deltaTime;
        if (tempoInvisivel <= 0.f) {
            invisivel = false;
            tempoInvisivel = 0.f;
        }
    }
    else {
        if (std::rand() % 1000 == 0) {
            invisivel = true;
            tempoInvisivel = 3.0f;
        }
    }
}

void TroncoCaido::obstacular(Jogador* pJog) {
    if (!pJog || invisivel) return;

    float deltaTime = pGG ? pGG->getDeltaTime() : 0.016f;

    sf::FloatRect rectJogador = pJog->getLimites();
    sf::FloatRect rectObstaculo = getLimites();

    float velocidadeY = pJog->getVelocidadeY();
    float baseJogador = rectJogador.top + rectJogador.height;
    float baseAnterior = baseJogador - velocidadeY * deltaTime;

    if (velocidadeY >= 0.f && baseAnterior <= rectObstaculo.top + 8.f) {
        pJog->aterrar(rectObstaculo.top - rectJogador.height);
        return;
    }

    sf::FloatRect intersecao;
    if (!rectJogador.intersects(rectObstaculo, intersecao)) {
        return;
    }

    if (intersecao.width < intersecao.height) {
        float centroJog = rectJogador.left + rectJogador.width / 2.f;
        float centroObs = rectObstaculo.left + rectObstaculo.width / 2.f;

        if (centroJog < centroObs) {
            pJog->setPosicao(sf::Vector2f(
                rectObstaculo.left - rectJogador.width,
                rectJogador.top
            ));
        }
        else {
            pJog->setPosicao(sf::Vector2f(
                rectObstaculo.left + rectObstaculo.width,
                rectJogador.top
            ));
        }
    }
}

void TroncoCaido::desenhar() {
    if (!pGG || invisivel) return;

    if (texturaCarregada && pFig == &sprite) {
        sf::FloatRect limites = getLimites();
        sf::FloatRect img = sprite.getLocalBounds();

        float larguraSprite = img.width * sprite.getScale().x;
        float altura = img.height * sprite.getScale().y;

        // +12.f compensa a margem transparente inferior do novo tronco.png
        sprite.setPosition(
            limites.left + (largura - larguraSprite) / 2.f,
            limites.top + limites.height - altura + 12.f
        );
    }

    if (pFig) {
        pGG->desenharElemento(*pFig);
    }
}

void TroncoCaido::salvar() {
    salvarDataBuffer();
}
