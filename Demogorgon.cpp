#include "Demogorgon.h"
#include "Jogador.h"
#include <algorithm>
#include <ostream>

Demogorgon::Demogorgon(
    const sf::Vector2f& posicao,
    Jogador* pJogador
)
    : Inimigo(posicao, sf::Color(120, 0, 0), pJogador, 2),
      tamanho(60),
      tempoDisparo(1.8f),
      disparoSolicitado(false),
      texturaCarregada(false) {

    corpo.setSize(sf::Vector2f(34.f, 48.f));
    vidas = 10;
    velocidade = 50.f;
    dano = 1;

   if (textura.loadFromFile("demogorgon.png")) {
        textura.setSmooth(false);
        sprite.setTexture(textura);
        sf::Vector2u tamTex = textura.getSize();

        if (tamTex.x > 0 && tamTex.y > 0) {
            float escala = std::min(
                static_cast<float>(tamanho) / tamTex.x,
                static_cast<float>(tamanho) / tamTex.y
            );
            sprite.setScale(escala, escala);
            texturaCarregada = true;
            pFig = &sprite;
        }
    }
}

void Demogorgon::executar() {
    if (!estaVivo() || !pGG) return;

    float deltaTime = pGG->getDeltaTime();

    if (pJog) {
        mover();

        tempoDisparo -= deltaTime;

        if (tempoDisparo <= 0.f) {
            disparoSolicitado = true;
            tempoDisparo = 1.8f;
        }
    }

    aplicarGravidade(deltaTime);
}

void Demogorgon::mover() {
    if (!pJog || !estaVivo() || !pGG) return;

    float deltaTime = pGG->getDeltaTime();

    sf::Vector2f posicaoDemogorgon = corpo.getPosition();
    sf::Vector2f posicaoJogador = pJog->getLimites().getPosition();

    if (posicaoDemogorgon.x < posicaoJogador.x) {
        posicaoDemogorgon.x += velocidade * deltaTime;
    }
    else if (posicaoDemogorgon.x > posicaoJogador.x) {
        posicaoDemogorgon.x -= velocidade * deltaTime;
    }

    float largura = corpo.getGlobalBounds().width;
    if (posicaoDemogorgon.x < 0.f) posicaoDemogorgon.x = 0.f;
    if (posicaoDemogorgon.x + largura > 800.f) posicaoDemogorgon.x = 800.f - largura;

    corpo.setPosition(posicaoDemogorgon);
}


void Demogorgon::desenhar() {
    if (!pGG || !estaVivo()) return;

    if (texturaCarregada && pFig == &sprite) {
        sf::FloatRect limites = getLimites();
        sf::FloatRect imagem = sprite.getLocalBounds();

        float largura = imagem.width * sprite.getScale().x;
        float altura = imagem.height * sprite.getScale().y;

        sprite.setPosition(
            limites.left + (limites.width - largura) / 2.f,
            limites.top + limites.height - altura + 5.f
        );
    }

    if (pFig) {
        pGG->desenharElemento(*pFig);
    }
}

bool Demogorgon::consumirDisparo() {
    if (!disparoSolicitado) return false;

    disparoSolicitado = false;
    return true;
}

void Demogorgon::salvarDataBuffer() {
    sf::Vector2f pos = getPosicao();
    x = static_cast<int>(pos.x);
    y = static_cast<int>(pos.y);

    buffer.str("");
    buffer.clear();
    buffer << "DEMOGORGON "
           << pos.x << " " << pos.y << " "
           << vidas << " "
           << velocidade << " "
           << dano << " "
           << tamanho << " "
           << tempoDisparo << " "
           << (disparoSolicitado ? 1 : 0);
}

void Demogorgon::salvar() {
    salvarDataBuffer();
}

void Demogorgon::salvar(std::ostream& out) const {
    sf::Vector2f pos = getPosicao();

    out << "DEMOGORGON "
        << pos.x << " " << pos.y << " "
        << vidas << " "
        << velocidade << " "
        << dano << " "
        << tamanho << " "
        << tempoDisparo << " "
        << (disparoSolicitado ? 1 : 0) << "\n";
}

void Demogorgon::danificar(Jogador* p) {
    if (!p || !estaVivo()) return;
    p->receberDano(getDano());
}
