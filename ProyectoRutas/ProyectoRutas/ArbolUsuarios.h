#pragma once
#include "NodoUsuario.h"
#include <msclr/marshal_cppstd.h>
#include <vector>
#include <algorithm>

    using namespace System::IO;
    using namespace msclr::interop;
    using namespace System::Collections::Generic;

    namespace ProyectoRutas {

        public ref class ArbolUsuarios {
        private:
            NodoUsuario^ raiz;
            bool cargandoDesdeArchivo;

            // Métodos auxiliares privados
            NodoUsuario^ InsertarRecursivo(NodoUsuario^ nodo, Usuario^ usuario);
            NodoUsuario^ BuscarRecursivo(NodoUsuario^ nodo, int id);
            NodoUsuario^ EliminarRecursivo(NodoUsuario^ nodo, int id);
            NodoUsuario^ EncontrarMinimo(NodoUsuario^ nodo);

            void InOrdenRecursivo(NodoUsuario^ nodo, List<Usuario^>^% lista);
            void PreOrdenRecursivo(NodoUsuario^ nodo, List<Usuario^>^% lista);
            void PostOrdenRecursivo(NodoUsuario^ nodo, List<Usuario^>^% lista);

            // Métodos para cálculo de altura y conteo
            int CalcularAlturaRecursivo(NodoUsuario^ nodo);
            int ContarNodosRecursivo(NodoUsuario^ nodo);

            void RegistrarEnReporte(String^ accion, String^ detalles);
            void InsertarSinGuardar(Usuario^ usuario);
            void ReconstruirArbolBalanceado(List<Usuario^>^ usuarios);
            List<Usuario^>^ OrdenarUsuariosPorId(List<Usuario^>^ usuarios);
            NodoUsuario^ ConstruirArbolBalanceadoRecursivo(List<Usuario^>^ usuarios, int inicio, int fin);
        public:
            ArbolUsuarios();

            // Operaciones básicas
            void Insertar(Usuario^ usuario);
            Usuario^ Buscar(int id);
            bool Eliminar(int id);
            void Actualizar(Usuario^ usuario);

            // Recorridos
            List<Usuario^>^ ObtenerInOrden();
            List<Usuario^>^ ObtenerPreOrden();
            List<Usuario^>^ ObtenerPostOrden();
            List<Usuario^>^ ObtenerUsuariosOrdenadosPorNombre();

            // Manejo de archivos
            void CargarDesdeArchivo(String^ archivo);
            void GuardarEnArchivo(String^ archivo);

            // Utilidades
            int ContarUsuarios();
            bool ExisteUsuario(int id);

            // NUEVOS MÉTODOS PARA DIBUJO DEL ÁRBOL
            NodoUsuario^ ObtenerRaiz() { return raiz; }
            NodoUsuario^ ObtenerIzquierdo(NodoUsuario^ nodo) {
                return (nodo != nullptr) ? nodo->izquierdo : nullptr;
            }
            NodoUsuario^ ObtenerDerecho(NodoUsuario^ nodo) {
                return (nodo != nullptr) ? nodo->derecho : nullptr;
            }
            Usuario^ ObtenerUsuario(NodoUsuario^ nodo) {
                return (nodo != nullptr) ? nodo->usuario : nullptr;
            }
            int ObtenerAltura() { return CalcularAlturaRecursivo(raiz); }
            int ObtenerCantidadNodos() { return ContarNodosRecursivo(raiz); }
        };
    }
