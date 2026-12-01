#ifndef DEMODOG_H
#define DEMODOG_H

#include "Inimigo.h"

class Jogador;

class Demodog : public Inimigo {
private:
    float limiteEsquerdo;
    float limiteDireito;
    bool indoDireita;
    float raioVisao;
    float velocidadeAtaque;

    sf::Texture textura;
    sf::Sprite sprite;

    void salvarDataBuffer() override;

public:
    explicit Demodog(const sf::Vector2f& posicao, Jogador* pJogador = nullptr);
    ~Demodog() override = default;

    void executar() override;
    void desenhar() override;
    void inverterDirecao() override;
    void danificar(Jogador* pJog) override;
    void salvar() override;
};

#endif
