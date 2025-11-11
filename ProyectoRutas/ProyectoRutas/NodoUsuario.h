#pragma once
#include "Usuario.h"

namespace ProyectoRutas {

    public ref class NodoUsuario {
    public:
        Usuario^ usuario;
        NodoUsuario^ izquierdo;
        NodoUsuario^ derecho;

        NodoUsuario(Usuario^ usuario) {
            this->usuario = usuario;
            this->izquierdo = nullptr;
            this->derecho = nullptr;
        }
    };
}