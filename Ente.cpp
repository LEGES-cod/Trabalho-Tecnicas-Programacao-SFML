#include "Ente.h"

int Ente::contId = 0;
GerenciadorGrafico* Ente::pGG = GerenciadorGrafico::getInstancia();

Ente::Ente() : id(++contId), pFig(nullptr) {} // Inicializa o ID unico e pFig como nulo

int Ente::getId() const { return id; }

void Ente::setGG(GerenciadorGrafico* pG) { pGG = pG; }
