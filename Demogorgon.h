#ifndef DEMOGORGON_H
#define DEMOGORGON_H

#include "Inimigo.h"
#include <SFML/Graphics.hpp>
#include <ostream>

class Demogorgon : public Inimigo {
private:
    int tamanho;
    float tempoDisparo;
    bool disparoSolicitado;

    sf::Texture textura;
    sf::Sprite sprite;
    bool texturaCarregada;

    void salvarDataBuffer() override;

public:
    explicit Demogorgon(
        const sf::Vector2f& posicao,
        Jogador* pJogador = nullptr
    );
    ~Demogorgon() override = default;

    void executar() override;
    void desenhar() override;
    bool consumirDisparo();
    void salvar() override;
    void salvar(std::ostream& out) const;

    void mover();
    void danificar(Jogador* p) override;
};

#endif
