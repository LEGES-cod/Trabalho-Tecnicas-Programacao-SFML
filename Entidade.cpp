#include "Entidade.h"

Entidade::Entidade(const sf::Vector2f& posicao, const sf::Vector2f& tamanho,
                   const sf::Color& cor)
    : velocidadeY(0.f),
      x(static_cast<int>(posicao.x)),
      y(static_cast<int>(posicao.y)) {
    corpo.setPosition(posicao);
    corpo.setSize(tamanho);
    corpo.setFillColor(cor);
    pFig = &corpo;
}

void Entidade::salvarDataBuffer() {
    buffer.str("");
    buffer.clear();
    buffer << x << " " << y;
}

sf::FloatRect Entidade::getLimites() const {
    return corpo.getGlobalBounds();
}

sf::Vector2f Entidade::getPosicao() const {
    return corpo.getPosition();
}

void Entidade::setPosicao(const sf::Vector2f& posicao) {
    corpo.setPosition(posicao);
    x = static_cast<int>(posicao.x);
    y = static_cast<int>(posicao.y);
}

void Entidade::aplicarGravidade(float deltaTime, float fator) {
    velocidadeY += GRAVIDADE * fator * deltaTime;
    corpo.move(0.f, velocidadeY * deltaTime);
    x = static_cast<int>(corpo.getPosition().x);
    y = static_cast<int>(corpo.getPosition().y);
}

void Entidade::desenhar() {
    if (pGG && pFig) pGG->desenharElemento(*pFig);
}
