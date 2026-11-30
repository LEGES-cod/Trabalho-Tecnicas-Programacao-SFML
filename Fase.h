#ifndef FASE_H
#define FASE_H

#include <string>
#include <vector>
#include <ostream>
#include <istream>
#include <SFML/Graphics.hpp>
#include "Ente.h"
#include "ListaEntidades.h"
#include "GerenciadorColisoes.h"
#include "Jogador.h"
#include "Inimigo.h"
#include "Obstaculo.h"
#include "Chao.h"
#include "BolaDeFogo.h"

class Fase : public Ente {
protected:
    ListaEntidades LEnts;
    GerenciadorColisoes gColisoes;
    Jogador* pJog1;
    Jogador* pJog2;
    bool doisJogadores;
    bool concluida;

    std::vector<Inimigo*> inimigos;
    std::vector<bool> inimigoPontuado;
    std::vector<Obstaculo*> obstaculos;
    std::vector<BolaDeFogo*> projeteis;
    bool exigirDerrotaInimigos;

    sf::Color corChao;
    sf::Texture texturaFundo;
    sf::Sprite spriteFundo;

    sf::Font fonteHUD;
    sf::Text textoHUD;
    sf::Text textoHUD2;
    bool fonteHUDCarregada;

    void adicionarInimigo(Inimigo* inimigo);
    void adicionarObstaculo(Obstaculo* obstaculo);
    void adicionarChao(Chao* chao);
    void desenharHUD();
    Jogador* getJogadorMaisProximo(sf::Vector2f origem) const;

    virtual void criarInimigosFaceis();
    virtual void criarInimigosMedios();
    virtual void criarInimigosDificeis();
    virtual void criarPlataformas();
    virtual void criarInimigos() = 0;
    virtual void criarObstaculo() = 0;
    virtual void criarCenario();
    virtual void criarProjeteis();

public:
    Fase(const std::string& caminhoFundo, const sf::Color& corChao);
    virtual ~Fase();
    void inicializar();
    void executar() override;
    void desenhar() override;
    bool terminou() const;
    bool jogadorMorreu() const;
    void setPersonagem(int indice);
    void ativarSegundoJogador(int indicePersonagem);

    Jogador* getJogador1() const { return pJog1; }
    Jogador* getJogador2() const { return pJog2; }

    int getPontosJogador() const;
    void setPontosJogador(int pontos);

    void salvar(std::ostream& out) const;
    void carregar(std::istream& in, int p1, bool coop);


};

#endif
