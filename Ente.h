#ifndef ENTE_H
#define ENTE_H

#include <SFML/Graphics.hpp>
#include "GerenciadorGrafico.h"

class Ente {
protected:
    int id;                            // Identificador unico do ente
    static int contId;                 // Contador estatico para gerar IDs
    static GerenciadorGrafico* pGG;    // Ponteiro estatico para o gerenciador grafico
    sf::Drawable* pFig;                // Ponteiro para a representacao grafica do ente

public:
    Ente();                            // Construtor padrao
    virtual ~Ente() = default;         // Destrutor virtual padrao
    virtual void executar() = 0;       // Virtual pura, atualiza a logica do ente a cada frame
    virtual void desenhar() = 0;       // Funcao virtual pura que desenha o ente na janela do jogo

    int getId() const;
    static void setGG(GerenciadorGrafico* pG); // Define o gerenciador grafico compartilhado
};

#endif
