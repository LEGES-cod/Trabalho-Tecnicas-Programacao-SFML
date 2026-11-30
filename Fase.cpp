#include "Fase.h"
#include "BolaDeFogo.h"
#include "PlataformaEstatica.h"
#include "TroncoCaido.h"
#include "EspinhosTentaculo.h"
#include "Demogorgon.h"
#include "Demodog.h"
#include "Vecna.h"
#include <cmath>

Fase::Fase(const std::string& caminhoFundo, const sf::Color& corChao)
    : Ente(), pJog1(nullptr), pJog2(nullptr), doisJogadores(false),
      concluida(false), exigirDerrotaInimigos(false),
      corChao(corChao), fonteHUDCarregada(false) {

    if (texturaFundo.loadFromFile(caminhoFundo)) {
        spriteFundo.setTexture(texturaFundo);
        pFig = &spriteFundo;
    }

    fonteHUDCarregada = fonteHUD.loadFromFile("arial.ttf");
    if (fonteHUDCarregada) {
        textoHUD.setFont(fonteHUD);
        textoHUD.setCharacterSize(20);
        textoHUD.setFillColor(sf::Color::White);
        textoHUD.setOutlineColor(sf::Color::Black);
        textoHUD.setOutlineThickness(2.f);
        textoHUD.setPosition(15.f, 12.f);

        textoHUD2.setFont(fonteHUD);
        textoHUD2.setCharacterSize(20);
        textoHUD2.setFillColor(sf::Color(120, 210, 255));
        textoHUD2.setOutlineColor(sf::Color::Black);
        textoHUD2.setOutlineThickness(2.f);
        textoHUD2.setPosition(615.f, 12.f);
    }
}

Fase::~Fase() {
    gColisoes.limpar();
    LEnts.limpar();
}

void Fase::inicializar() {
    pJog1 = new Jogador(1);

    LEnts.incluir(pJog1);
    gColisoes.setJogador(pJog1);

    adicionarChao(new Chao(
        sf::Vector2f(0.f, 535.f),
        sf::Vector2f(800.f, 65.f),
        corChao
    ));
}

void Fase::setPersonagem(int indice) {
    if (pJog1) {
        pJog1->setPersonagem(indice);
    }
}

void Fase::ativarSegundoJogador(int indicePersonagem) {
    if (pJog2) return;

    doisJogadores = true;
    pJog2 = new Jogador(2);
    pJog2->setPersonagem(indicePersonagem);

    LEnts.incluir(pJog2);
    gColisoes.setJogador2(pJog2);
}

Jogador* Fase::getJogadorMaisProximo(sf::Vector2f origem) const {
    bool j1Vivo = pJog1 && pJog1->estaVivo();
    bool j2Vivo = pJog2 && pJog2->estaVivo();

    if (j1Vivo && !j2Vivo) return pJog1;
    if (j2Vivo && !j1Vivo) return pJog2;
    if (!j1Vivo && !j2Vivo) return nullptr;

    float d1 = std::hypot(
        pJog1->getPosicao().x - origem.x,
        pJog1->getPosicao().y - origem.y
    );
    float d2 = std::hypot(
        pJog2->getPosicao().x - origem.x,
        pJog2->getPosicao().y - origem.y
    );

    return (d1 <= d2) ? pJog1 : pJog2;
}

void Fase::adicionarInimigo(Inimigo* inimigo) {
    if (inimigo) {
        inimigo->setJogador(pJog1);

        inimigos.push_back(inimigo);
        inimigoPontuado.push_back(false);
        LEnts.incluir(inimigo);
        gColisoes.incluirInimigo(inimigo);
    }
}

void Fase::adicionarChao(Chao* chao) {
    if (chao) {
        LEnts.incluir(chao);
        gColisoes.incluirChao(chao);
    }
}

void Fase::adicionarObstaculo(Obstaculo* obstaculo) {
    if (obstaculo) {
        obstaculos.push_back(obstaculo);
        LEnts.incluir(obstaculo);
        gColisoes.incluirObstaculo(obstaculo);
    }
}

void Fase::executar() {
    desenhar();

    LEnts.percorrer();

    for (Inimigo* inimigo : inimigos) {
        if (!inimigo || !inimigo->estaVivo()) continue;

        Jogador* alvo = getJogadorMaisProximo(inimigo->getPosicao());
        inimigo->setJogador(alvo);

        if (!alvo) continue;

        Demogorgon* demogorgon = dynamic_cast<Demogorgon*>(inimigo);

        if (demogorgon && demogorgon->consumirDisparo()) {
            sf::Vector2f origem = demogorgon->getPosicao();
            sf::Vector2f destino = alvo->getPosicao();

            origem.x += 17.f;
            origem.y += 24.f;
            destino.x += 20.f;
            destino.y += 18.f;

            float dx = destino.x - origem.x;
            float dy = destino.y - origem.y;
            float distancia = std::sqrt(dx * dx + dy * dy);

            if (distancia > 0.f) {
                const float velocidadeProjetil = 280.f;
                float vx = (dx / distancia) * velocidadeProjetil;
                float vy = (dy / distancia) * velocidadeProjetil;

                BolaDeFogo* projetilInimigo = new BolaDeFogo(
                    origem, vx, demogorgon->getDano(), sf::Color(180, 0, 180), vy
                );

                LEnts.incluir(projetilInimigo);
                gColisoes.incluirProjetil(projetilInimigo);
            }
        }

        Vecna* vecna = dynamic_cast<Vecna*>(inimigo);

        if (vecna && vecna->consumirAtaque()) {
            sf::Vector2f origem = vecna->getPosicao();
            float dir = (alvo->getPosicao().x >= origem.x) ? 1.f : -1.f;

            BolaDeFogo* projVecna = new BolaDeFogo(
                sf::Vector2f(origem.x + 18.f, origem.y + 26.f),
                320.f * dir,
                vecna->getDano(),
                sf::Color::Red,
                0.f
            );

            LEnts.incluir(projVecna);
            gColisoes.incluirProjetil(projVecna);
        }
    }

    if (pJog1 && pJog1->estaVivo() && pJog1->consumirDisparo()) {
        sf::Vector2f posicao = pJog1->getPosicao();
        float direcao = pJog1->getDirecao();

        BolaDeFogo* bolaFogo = new BolaDeFogo(
            sf::Vector2f(
                direcao > 0 ? posicao.x + 40.f : posicao.x - 16.f,
                posicao.y + 12.f
            ),
            550.f * direcao,
            1,
            sf::Color(255, 100, 0),
            -25.f
        );

        LEnts.incluir(bolaFogo);
        gColisoes.incluirProjetilJogador(bolaFogo);
    }

    if (pJog2 && pJog2->estaVivo() && pJog2->consumirDisparo()) {
        sf::Vector2f posicao = pJog2->getPosicao();
        float direcao = pJog2->getDirecao();

        BolaDeFogo* bolaFogo2 = new BolaDeFogo(
            sf::Vector2f(
                direcao > 0 ? posicao.x + 40.f : posicao.x - 16.f,
                posicao.y + 12.f
            ),
            550.f * direcao,
            1,
            sf::Color(0, 180, 255),
            -25.f
        );

        LEnts.incluir(bolaFogo2);
        gColisoes.incluirProjetilJogador(bolaFogo2);
    }

    gColisoes.executar();
    criarProjeteis();

    if (pJog1) {
        for (size_t i = 0; i < inimigos.size(); i++) {
            if (inimigos[i] && !inimigos[i]->estaVivo() && !inimigoPontuado[i]) {
                inimigoPontuado[i] = true;

                if (dynamic_cast<Vecna*>(inimigos[i])) {
                    pJog1->adicionarPontos(300);
                }
                else if (dynamic_cast<Demogorgon*>(inimigos[i])) {
                    pJog1->adicionarPontos(200);
                }
                else {
                    pJog1->adicionarPontos(100);
                }
            }
        }
    }

    desenharHUD();

    bool j1Chegou = pJog1 && pJog1->estaVivo() && pJog1->getPosicao().x > 735.f;
    bool j2Chegou = pJog2 && pJog2->estaVivo() && pJog2->getPosicao().x > 735.f;

    if (j1Chegou || j2Chegou) {
        bool todosInimigosDerrotados = true;

        if (exigirDerrotaInimigos) {
            for (Inimigo* inimigo : inimigos) {
                if (inimigo && inimigo->estaVivo()) {
                    todosInimigosDerrotados = false;
                    break;
                }
            }
        }

        if (todosInimigosDerrotados) {
            concluida = true;
        }
    }
}

void Fase::desenhar() {
    if (!pGG) return;

    if (texturaFundo.getSize().x > 0 &&
        texturaFundo.getSize().y > 0) {

        float escalaX =
            static_cast<float>(pGG->getJanela().getSize().x) /
            texturaFundo.getSize().x;

        float escalaY =
            static_cast<float>(pGG->getJanela().getSize().y) /
            texturaFundo.getSize().y;

        spriteFundo.setScale(escalaX, escalaY);
    }

    if (pFig) {
        pGG->desenharElemento(*pFig);
    }
    for (size_t i = 0; i < projeteis.size(); ++i) {
        if (projeteis[i] && projeteis[i]->getAtivo()) {
            projeteis[i]->desenhar();
        }
    }
}

void Fase::desenharHUD() {
    if (!pGG || !fonteHUDCarregada || !pJog1) return;

    std::string prefixoJ1 = doisJogadores ? "J1 Vidas: " : "Vidas: ";
    textoHUD.setString(
        prefixoJ1 + std::to_string(pJog1->getVidas()) +
        "   |   Pontos: " + std::to_string(pJog1->getPontos())
    );
    pGG->desenharElemento(textoHUD);

    if (doisJogadores && pJog2) {
        textoHUD2.setString("J2 Vidas: " + std::to_string(pJog2->getVidas()));
        pGG->desenharElemento(textoHUD2);
    }
}

bool Fase::terminou() const {
    return concluida;
}

bool Fase::jogadorMorreu() const {
    bool j1Morto = !pJog1 || !pJog1->estaVivo();
    if (!doisJogadores) {
        return j1Morto;
    }

    bool j2Morto = !pJog2 || !pJog2->estaVivo();
    return j1Morto && j2Morto;
}

int Fase::getPontosJogador() const {
    return pJog1 ? pJog1->getPontos() : 0;
}

void Fase::setPontosJogador(int pontos) {
    if (pJog1 && pontos > 0) {
        pJog1->adicionarPontos(pontos);
    }
}

void Fase::salvar(std::ostream& out) const {
    if (pJog1) {
        out << pJog1->getPosicao().x << " " << pJog1->getPosicao().y << " "
            << pJog1->getVidas() << " " << pJog1->getPontos() << "\n";
    }
    else {
        out << "50 400 0 0\n";
    }

    if (doisJogadores && pJog2) {
        out << "1 " << pJog2->getPosicao().x << " " << pJog2->getPosicao().y << " "
            << pJog2->getVidas() << "\n";
    }
    else {
        out << "0 0 0 0\n";
    }

    out << obstaculos.size() << "\n";
    for (Obstaculo* obs : obstaculos) {
        if (!obs) continue;

        if (PlataformaEstatica* plat = dynamic_cast<PlataformaEstatica*>(obs)) {
            out << "PLAT " << plat->getPosicao().x << " " << plat->getPosicao().y << " "
                << plat->getLargura() << " " << plat->getAltura() << "\n";
        }
        else if (dynamic_cast<TroncoCaido*>(obs)) {
            out << "TRONCO " << obs->getPosicao().x << " " << obs->getPosicao().y << " 0 0\n";
        }
        else if (dynamic_cast<EspinhosTentaculo*>(obs)) {
            out << "ESPINHO " << obs->getPosicao().x << " " << obs->getPosicao().y << " 0 0\n";
        }
    }

    int vivos = 0;
    for (Inimigo* ini : inimigos) {
        if (ini && ini->estaVivo()) vivos++;
    }

    out << vivos << "\n";
    for (Inimigo* ini : inimigos) {
        if (!ini || !ini->estaVivo()) continue;

        if (Demodog* dog = dynamic_cast<Demodog*>(ini)) {
            dog->salvar(out);
        }
        else if (Demogorgon* demo = dynamic_cast<Demogorgon*>(ini)) {
            demo->salvar(out);
        }
        else if (Vecna* vec = dynamic_cast<Vecna*>(ini)) {
            out << "VECNA " << vec->getPosicao().x << " " << vec->getPosicao().y << " "
                << vec->getVidas() << "\n";
        }
    }
}

void Fase::carregar(std::istream& in, int p1, bool coop) {
    float x1 = 50.f, y1 = 400.f;
    int vidas1 = 10, pontos1 = 0;
    if (in >> x1 >> y1 >> vidas1 >> pontos1) {
        setPersonagem(p1);
        if (pJog1) {
            pJog1->setPosicao(sf::Vector2f(x1, y1));
            pJog1->setVidas(vidas1);
            pJog1->adicionarPontos(pontos1);
        }
    }

    int temJ2 = 0, vidas2 = 10;
    float x2 = 80.f, y2 = 400.f;
    if (in >> temJ2 >> x2 >> y2 >> vidas2) {
        if (coop || temJ2 == 1) {
            ativarSegundoJogador(1 - p1);
            if (pJog2) {
                pJog2->setPosicao(sf::Vector2f(x2, y2));
                pJog2->setVidas(vidas2);
            }
        }
    }

    int qtdObs = 0;
    if (in >> qtdObs) {
        for (int i = 0; i < qtdObs; i++) {
            std::string tipo;
            float ox = 0.f, oy = 0.f, w = 0.f, h = 0.f;
            if (!(in >> tipo >> ox >> oy >> w >> h)) break;

            if (tipo == "PLAT") {
                adicionarObstaculo(new PlataformaEstatica(sf::Vector2f(ox, oy), sf::Vector2f(w, h)));
            }
            else if (tipo == "TRONCO") {
                adicionarObstaculo(new TroncoCaido(sf::Vector2f(ox, oy)));
            }
            else if (tipo == "ESPINHO") {
                adicionarObstaculo(new EspinhosTentaculo(sf::Vector2f(ox, oy)));
            }
        }
    }

    int qtdIni = 0;
    if (in >> qtdIni) {
        for (int i = 0; i < qtdIni; i++) {
            std::string tipo;
            float ix = 0.f, iy = 0.f;
            int vidasIni = 5;
            if (!(in >> tipo >> ix >> iy >> vidasIni)) break;

            Inimigo* novoIni = nullptr;
            if (tipo == "VECNA") {
                novoIni = new Vecna(sf::Vector2f(ix, iy), pJog1);
            }
            else if (tipo == "DEMOGORGON") {
                float vel = 50.f, tDisp = 1.8f;
                int danoIni = 1, tam = 60, dispSol = 0;
                if (in >> vel >> danoIni >> tam >> tDisp >> dispSol) {
                    novoIni = new Demogorgon(sf::Vector2f(ix, iy), pJog1);
                }
                else {
                    novoIni = new Demogorgon(sf::Vector2f(ix, iy), pJog1);
                }
            }
            else {
                float limEsq = ix - 100.f, limDir = ix + 100.f, raio = 180.f, velAtq = 200.f;
                int danoIni = 1, dir = 1;
                if (in >> danoIni >> limEsq >> limDir >> dir >> raio >> velAtq) {
                    auto* dog = new Demodog(sf::Vector2f(ix, iy), pJog1);
                    if (dir == 0) {
                        dog->inverterDirecao();
                    }
                    novoIni = dog;
                }
                else {
                    novoIni = new Demodog(sf::Vector2f(ix, iy), pJog1);
                }
            }

            if (novoIni) {
                novoIni->setVidas(vidasIni);
                adicionarInimigo(novoIni);
            }
        }
    }
}

void Fase::criarCenario() {
    adicionarChao(new Chao(
        sf::Vector2f(0.f, 535.f),
        sf::Vector2f(800.f, 65.f),
        corChao
    ));
}

void Fase::criarPlataformas() {
    int qtdPlataformas = 7 + (std::rand() % 3);
    sf::Vector2f posPlat[8] = {
        sf::Vector2f(95.f,  445.f),
        sf::Vector2f(430.f, 445.f),
        sf::Vector2f(25.f,  355.f),
        sf::Vector2f(255.f, 355.f),
        sf::Vector2f(620.f, 355.f),
        sf::Vector2f(135.f, 265.f),
        sf::Vector2f(455.f, 265.f),
        sf::Vector2f(275.f, 165.f)
    };
    sf::Vector2f tamPlat[8] = {
        sf::Vector2f(155.f, 16.f),
        sf::Vector2f(195.f, 16.f),
        sf::Vector2f(145.f, 16.f),
        sf::Vector2f(180.f, 16.f),
        sf::Vector2f(155.f, 16.f),
        sf::Vector2f(160.f, 16.f),
        sf::Vector2f(185.f, 16.f),
        sf::Vector2f(170.f, 16.f)
    };

    for (int i = 0; i < qtdPlataformas; i++) {
        adicionarObstaculo(new PlataformaEstatica(posPlat[i], tamPlat[i]));
    }
}

void Fase::criarInimigosFaceis() {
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

void Fase::criarInimigosMedios() {
    sf::Vector2f posDemo[3] = {
        sf::Vector2f(65.f,  295.f),
        sf::Vector2f(675.f, 295.f),
        sf::Vector2f(190.f, 205.f)
    };
    for (int i = 0; i < 3; i++) {
        adicionarInimigo(new Demogorgon(posDemo[i], pJog1));
    }
}

void Fase::criarInimigosDificeis() {
    sf::Vector2f posVecna[3] = {
        sf::Vector2f(65.f,  285.f),
        sf::Vector2f(675.f, 285.f),
        sf::Vector2f(215.f, 195.f)
    };
    for (int i = 0; i < 3; i++) {
        adicionarInimigo(new Vecna(posVecna[i], pJog1));
    }
}
void Fase::criarProjeteis() {
    for (size_t i = 0; i < inimigos.size(); ++i) {
        Inimigo* inimigo = inimigos[i];
        if (!inimigo || !inimigo->estaVivo()) continue;

        Demogorgon* demo = dynamic_cast<Demogorgon*>(inimigo);
        if (demo && demo->consumirDisparo()) {
            sf::Vector2f pos = demo->getPosicao();
            float direcaoX = 1.f;

            Jogador* alvo = getJogadorMaisProximo(pos);
            if (alvo && alvo->getPosicao().x < pos.x) {
                direcaoX = -1.f;
            }

            BolaDeFogo* bola = new BolaDeFogo(
                sf::Vector2f(pos.x + (direcaoX > 0.f ? 42.f : -18.f), pos.y + 18.f),
                direcaoX * 320.f,
                demo->getDano(),
                sf::Color::Magenta
            );
            static_cast<Ente*>(bola)->setGG(pGG);
            projeteis.push_back(bola);
        }
    }

    for (size_t i = 0; i < projeteis.size(); ) {
        BolaDeFogo* bola = projeteis[i];
        if (!bola) {
            projeteis.erase(projeteis.begin() + i);
            continue;
        }

        bola->executar();

        if (!bola->getAtivo()) {
            delete bola;
            projeteis.erase(projeteis.begin() + i);
        } else {
            ++i;
        }
    }
}
