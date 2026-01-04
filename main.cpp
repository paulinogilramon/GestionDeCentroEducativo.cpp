#include "sistema.h"
#include "comandos.h"
#include <iostream>

int main() {
    TSistema* sistema = inicializarSistema();
    cargarDatos(sistema);
    
    sistemaComandos(sistema);
    
    finalizarSistema(sistema);
    return 0;
}