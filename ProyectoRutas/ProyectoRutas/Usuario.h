#pragma once

namespace ProyectoRutas {

    using namespace System;

    public ref class Usuario {
    private:
        int id;
        String^ nombre;
        int edad;
        double saldo;

    public:
        Usuario(int id, String^ nombre, int edad, double saldo) {
            this->id = id;
            this->nombre = nombre;
            this->edad = edad;
            this->saldo = saldo;
        }

        // Propiedades
        property int Id {
            int get() { return id; }
            void set(int value) { id = value; }
        }

        property String^ Nombre {
            String^ get() { return nombre; }
            void set(String^ value) { nombre = value; }
        }

        property int Edad {
            int get() { return edad; }
            void set(int value) { edad = value; }
        }

        property double Saldo {
            double get() { return saldo; }
            void set(double value) { saldo = value; }
        }

        // Método para representación en string
        virtual String^ ToString() override {
            return String::Format("ID: {0} | Nombre: {1} | Edad: {2} | Saldo: {3:C}", id, nombre, edad, saldo);
        }

        // Método para archivo
        String^ ToFileString() {
            return String::Format("{0},{1},{2},{3}", id, nombre, edad, saldo);
        }
    };
}