#include "FaseMundoInvertido.h"
#include "Vecna.h"
#include "Demodog.h"
#include "EspinhosTentaculo.h"
#include "PlataformaEstatica.h"
#include <cstdlib>

FaseMundoInvertido::FaseMundoInvertido(bool carregando)
    : Fase("mundo_invertido.png", sf::Color(65, 20, 25)),
      maxVecna(3) {
    exigirDerrotaInimigos = true;

    inicializar();

    if (carregando) return;

    criarPlataformas();
    criarObstaculo();
    criarInimigos();
    criarBolaDeFogo();
}

void FaseMundoInvertido::criarBolaDeFogo() {
    // Ponto central para inicializar ou atualizar os projeteis da fase
}

void FaseMundoInvertido::criarObstaculo() {
    criarEspinhosTentaculo();
}

void FaseMundoInvertido::criarInimigos() {
    criarDemodog();
    criarVecna();
}

void FaseMundoInvertido::criarDemodog() {
    int qtd = 3 + (std::rand() % 2);
    sf::Vector2f posDog[4] = {
        sf::Vector2f(350.f, 480.f),
        sf::Vector2f(660.f, 480.f),
        sf::Vector2f(445.f, 390.f),
        sf::Vector2f(265.f, 300.f)
    };
    for (int i = 0; i < qtd; i++) {
        adicionarInimigo(new Demodog(posDog[i], pJog1));
    }
}

void FaseMundoInvertido::criarVecna() {
    sf::Vector2f posVecna[3] = {
        sf::Vector2f(65.f,  285.f),
        sf::Vector2f(675.f, 285.f),
        sf::Vector2f(215.f, 195.f)
    };
    for (int i = 0; i < maxVecna && i < 3; i++) {
        adicionarInimigo(new Vecna(posVecna[i], pJog1));
    }
}

void FaseMundoInvertido::criarEspinhosTentaculo() {
    int qtd = 3 + (std::rand() % 3);
    sf::Vector2f posEspinhos[5] = {
        sf::Vector2f(210.f, 513.f),
        sf::Vector2f(520.f, 513.f),
        sf::Vector2f(555.f, 423.f),
        sf::Vector2f(365.f, 333.f),
        sf::Vector2f(145.f, 243.f)
    };
    for (int i = 0; i < qtd; i++) {
        adicionarObstaculo(new EspinhosTentaculo(posEspinhos[i]));
    }
}
