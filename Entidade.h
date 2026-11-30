#ifndef ENTIDADE_H
#define ENTIDADE_H

#include <sstream>
#include "Ente.h"

class Entidade : public Ente {
protected:
    sf::RectangleShape corpo;
    float velocidadeY;
    const float GRAVIDADE = 980.f;

    int x;
    int y;
    std::ostringstream buffer;

    virtual void salvarDataBuffer();

public:
    Entidade(const sf::Vector2f& posicao, const sf::Vector2f& tamanho,
             const sf::Color& cor);
    virtual ~Entidade() = default;

    sf::FloatRect getLimites() const;
    sf::Vector2f getPosicao() const;
    void setPosicao(const sf::Vector2f& posicao);
    virtual void aplicarGravidade(float deltaTime, float fator = 1.f);
    void desenhar() override;

    void executar() override = 0;
    virtual void salvar() = 0;
};

#endif
