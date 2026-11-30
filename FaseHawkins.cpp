#include "FaseHawkins.h"
#include "Demogorgon.h"
#include "Demodog.h"
#include "TroncoCaido.h"
#include "PlataformaEstatica.h"
#include <cstdlib>

FaseHawkins::FaseHawkins(bool carregando)
    : Fase("hawkins.png", sf::Color(40, 50, 35)),
      maxDemogorgon(4) {
    exigirDerrotaInimigos = true;

    inicializar();

    if (carregando) return;

    criarPlataformas();
    criarObstaculo();
    criarInimigos();
    criarBolaDeFogo();
}

void FaseHawkins::criarBolaDeFogo() {
    // Ponto central para inicializar ou atualizar os projeteis de Hawkins
}

void FaseHawkins::criarObstaculo() {
    criarTroncosCaidos();
}

void FaseHawkins::criarInimigos() {
    criarDemodog();

    int qtdDemogorgons = (obstaculos.size() >= 7) ? maxDemogorgon : (maxDemogorgon - 1);
    sf::Vector2f posDemo[4] = {
        sf::Vector2f(65.f,  295.f),
        sf::Vector2f(675.f, 295.f),
        sf::Vector2f(190.f, 205.f),
        sf::Vector2f(520.f, 205.f)
    };
    for (int i = 0; i < qtdDemogorgons && i < maxDemogorgon; i++) {
        adicionarInimigo(new Demogorgon(posDemo[i], pJog1));
    }
}

void FaseHawkins::criarDemodog() {
    int qtd = 3 + (std::rand() % 2);
    sf::Vector2f posDog[4] = {
        sf::Vector2f(350.f, 480.f),
        sf::Vector2f(660.f, 480.f),
        sf::Vector2f(450.f, 390.f),
        sf::Vector2f(270.f, 300.f)
    };
    for (int i = 0; i < qtd; i++) {
        adicionarInimigo(new Demodog(posDog[i], pJog1));
    }
}

void FaseHawkins::criarTroncosCaidos() {
    int qtd = 3 + (std::rand() % 3);
    sf::Vector2f posTronco[5] = {
        sf::Vector2f(210.f, 517.f),
        sf::Vector2f(520.f, 517.f),
        sf::Vector2f(550.f, 427.f),
        sf::Vector2f(360.f, 337.f),
        sf::Vector2f(155.f, 247.f)
    };
    for (int i = 0; i < qtd; i++) {
        adicionarObstaculo(new TroncoCaido(posTronco[i]));
    }
}
