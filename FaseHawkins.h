#ifndef FASEHAWKINS_H
#define FASEHAWKINS_H
#include "Fase.h"

class FaseHawkins : public Fase {
private:
    const int maxDemogorgon;

protected:
    void criarBolaDeFogo();
    void criarDemodog();
    void criarTroncosCaidos();
    void criarInimigos() override;
    void criarObstaculo() override;

public:
    FaseHawkins(bool carregando = false);
    ~FaseHawkins() override = default;
};
#endif
