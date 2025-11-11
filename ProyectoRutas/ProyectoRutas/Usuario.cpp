#include "Usuario.h"

Usuario::Usuario(int id, String^ nombre, int edad, double saldo) {
    this->id = id;
    this->nombre = nombre;
    this->edad = edad;
    this->saldo = saldo;
}

int Usuario::getId() { return id; }
void Usuario::setId(int id) { this->id = id; }

String^ Usuario::getNombre() { return nombre; }
void Usuario::setNombre(String^ nombre) { this->nombre = nombre; }

int Usuario::getEdad() { return edad; }
void Usuario::setEdad(int edad) { this->edad = edad; }

double Usuario::getSaldo() { return saldo; }
void Usuario::setSaldo(double saldo) { this->saldo = saldo; }