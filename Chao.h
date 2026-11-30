#ifndef CHAO_H
#define CHAO_H

#include "Entidade.h"
#include "Jogador.h"

class Chao : public Entidade {
private:
    sf::Vector2f tamanhoChao;

public:
    Chao(const sf::Vector2f& posicao, const sf::Vector2f& tamanho,
         const sf::Color& cor);
    ~Chao() override = default;

    void executar() override;
    void colidir(Jogador* pJog);
    void salvar() override;
};

#endif
