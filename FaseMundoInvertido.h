#ifndef FASEMUNDOINVERTIDO_H
#define FASEMUNDOINVERTIDO_H

#include "Fase.h"

class FaseMundoInvertido : public Fase {
private:
    const int maxVecna;

protected:
    void criarBolaDeFogo();
    void criarDemodog();
    void criarVecna();
    void criarEspinhosTentaculo();
    void criarInimigos() override;
    void criarObstaculo() override;

public:
    FaseMundoInvertido(bool carregando = false);
    ~FaseMundoInvertido() override = default;
};

#endif
