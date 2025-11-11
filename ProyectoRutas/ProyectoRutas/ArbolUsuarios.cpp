#include "ArbolUsuarios.h"
#include <fstream>
#include <string>

using namespace System::IO;
using namespace msclr::interop;
using namespace ProyectoRutas;

ArbolUsuarios::ArbolUsuarios() {
    raiz = nullptr;
    cargandoDesdeArchivo = false;
}

// Métodos privados
NodoUsuario^ ArbolUsuarios::InsertarRecursivo(NodoUsuario^ nodo, Usuario^ usuario) {
    if (nodo == nullptr) {
        return gcnew NodoUsuario(usuario);
    }

    if (usuario->Id < nodo->usuario->Id) {
        nodo->izquierdo = InsertarRecursivo(nodo->izquierdo, usuario);
    }
    else if (usuario->Id > nodo->usuario->Id) {
        nodo->derecho = InsertarRecursivo(nodo->derecho, usuario);
    }

    return nodo;
}

NodoUsuario^ ArbolUsuarios::BuscarRecursivo(NodoUsuario^ nodo, int id) {
    if (nodo == nullptr || nodo->usuario->Id == id) {
        return nodo;
    }

    if (id < nodo->usuario->Id) {
        return BuscarRecursivo(nodo->izquierdo, id);
    }
    else {
        return BuscarRecursivo(nodo->derecho, id);
    }
}

NodoUsuario^ ArbolUsuarios::EliminarRecursivo(NodoUsuario^ nodo, int id) {
    if (nodo == nullptr) return nodo;

    if (id < nodo->usuario->Id) {
        nodo->izquierdo = EliminarRecursivo(nodo->izquierdo, id);
    }
    else if (id > nodo->usuario->Id) {
        nodo->derecho = EliminarRecursivo(nodo->derecho, id);
    }
    else {
        if (nodo->izquierdo == nullptr) {
            return nodo->derecho;
        }
        else if (nodo->derecho == nullptr) {
            return nodo->izquierdo;
        }

        NodoUsuario^ temp = EncontrarMinimo(nodo->derecho);
        nodo->usuario = temp->usuario;
        nodo->derecho = EliminarRecursivo(nodo->derecho, temp->usuario->Id);
    }
    return nodo;
}

NodoUsuario^ ArbolUsuarios::EncontrarMinimo(NodoUsuario^ nodo) {
    while (nodo->izquierdo != nullptr) {
        nodo = nodo->izquierdo;
    }
    return nodo;
}

void ArbolUsuarios::InOrdenRecursivo(NodoUsuario^ nodo, List<Usuario^>^% lista) {
    if (nodo != nullptr) {
        InOrdenRecursivo(nodo->izquierdo, lista);
        lista->Add(nodo->usuario);
        InOrdenRecursivo(nodo->derecho, lista);
    }
}

void ArbolUsuarios::PreOrdenRecursivo(NodoUsuario^ nodo, List<Usuario^>^% lista) {
    if (nodo != nullptr) {
        lista->Add(nodo->usuario);
        PreOrdenRecursivo(nodo->izquierdo, lista);
        PreOrdenRecursivo(nodo->derecho, lista);
    }
}

void ArbolUsuarios::PostOrdenRecursivo(NodoUsuario^ nodo, List<Usuario^>^% lista) {
    if (nodo != nullptr) {
        PostOrdenRecursivo(nodo->izquierdo, lista);
        PostOrdenRecursivo(nodo->derecho, lista);
        lista->Add(nodo->usuario);
    }
}

// NUEVO: Método para calcular altura recursivamente
int ArbolUsuarios::CalcularAlturaRecursivo(NodoUsuario^ nodo) {
    if (nodo == nullptr) {
        return 0;
    }
    int alturaIzquierda = CalcularAlturaRecursivo(nodo->izquierdo);
    int alturaDerecha = CalcularAlturaRecursivo(nodo->derecho);
    return 1 + (alturaIzquierda > alturaDerecha ? alturaIzquierda : alturaDerecha);
}

// NUEVO: Método para contar nodos recursivamente
int ArbolUsuarios::ContarNodosRecursivo(NodoUsuario^ nodo) {
    if (nodo == nullptr) {
        return 0;
    }
    return 1 + ContarNodosRecursivo(nodo->izquierdo) + ContarNodosRecursivo(nodo->derecho);
}

// Método para insertar sin guardar (usado durante carga)
void ArbolUsuarios::InsertarSinGuardar(Usuario^ usuario) {
    raiz = InsertarRecursivo(raiz, usuario);
}

// Métodos públicos
void ArbolUsuarios::Insertar(Usuario^ usuario) {
    raiz = InsertarRecursivo(raiz, usuario);

    if (!cargandoDesdeArchivo) {
        GuardarEnArchivo("usuarios.txt");
        RegistrarEnReporte("Inserción de usuario",
            String::Format("Se insertó el usuario: {0}", usuario->ToString()));
    }
}

Usuario^ ArbolUsuarios::Buscar(int id) {
    NodoUsuario^ resultado = BuscarRecursivo(raiz, id);
    return (resultado != nullptr) ? resultado->usuario : nullptr;
}

bool ArbolUsuarios::Eliminar(int id) {
    Usuario^ usuario = Buscar(id);
    if (usuario != nullptr) {
        raiz = EliminarRecursivo(raiz, id);

        if (!cargandoDesdeArchivo) {
            GuardarEnArchivo("usuarios.txt");
            RegistrarEnReporte("Eliminación de usuario",
                String::Format("Se eliminó el usuario: {0}", usuario->ToString()));
        }
        return true;
    }
    return false;
}

void ArbolUsuarios::Actualizar(Usuario^ usuario) {
    if (Eliminar(usuario->Id)) {
        Insertar(usuario);
        if (!cargandoDesdeArchivo) {
            RegistrarEnReporte("Actualización de usuario",
                String::Format("Se actualizó el usuario: {0}", usuario->ToString()));
        }
    }
}

List<Usuario^>^ ArbolUsuarios::ObtenerInOrden() {
    auto lista = gcnew List<Usuario^>();
    InOrdenRecursivo(raiz, lista);
    return lista;
}

List<Usuario^>^ ArbolUsuarios::ObtenerPreOrden() {
    auto lista = gcnew List<Usuario^>();
    PreOrdenRecursivo(raiz, lista);
    return lista;
}

List<Usuario^>^ ArbolUsuarios::ObtenerPostOrden() {
    auto lista = gcnew List<Usuario^>();
    PostOrdenRecursivo(raiz, lista);
    return lista;
}

List<Usuario^>^ ArbolUsuarios::ObtenerUsuariosOrdenadosPorNombre() {
    auto lista = ObtenerInOrden();

    // Ordenar por nombre usando bubble sort
    for (int i = 0; i < lista->Count - 1; i++) {
        for (int j = 0; j < lista->Count - i - 1; j++) {
            if (String::Compare(lista[j]->Nombre, lista[j + 1]->Nombre) > 0) {
                Usuario^ temp = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temp;
            }
        }
    }

    if (!cargandoDesdeArchivo) {
        RegistrarEnReporte("Listado alfabético de usuarios",
            "Se generó listado ordenado alfabéticamente por nombre");
    }
    return lista;
}

void ArbolUsuarios::CargarDesdeArchivo(String^ archivo) {
    try {
        if (File::Exists(archivo)) {
            cargandoDesdeArchivo = true;

            // PRIMERO: Leer todos los usuarios a una lista
            List<Usuario^>^ usuarios = gcnew List<Usuario^>();
            StreamReader^ sr = File::OpenText(archivo);
            String^ linea;

            while ((linea = sr->ReadLine()) != nullptr) {
                array<String^>^ datos = linea->Split(',');
                if (datos->Length == 4) {
                    int id = Int32::Parse(datos[0]);
                    String^ nombre = datos[1];
                    int edad = Int32::Parse(datos[2]);
                    double saldo = Double::Parse(datos[3]);

                    Usuario^ usuario = gcnew Usuario(id, nombre, edad, saldo);
                    usuarios->Add(usuario);
                }
            }
            sr->Close();

            // SEGUNDO: Reconstruir el árbol de forma balanceada
            ReconstruirArbolBalanceado(usuarios);

            cargandoDesdeArchivo = false;
        }
    }
    catch (Exception^ ex) {
        cargandoDesdeArchivo = false;
        throw gcnew Exception("Error al cargar archivo: " + ex->Message);
    }
}

void ArbolUsuarios::ReconstruirArbolBalanceado(List<Usuario^>^ usuarios) {
    // Limpiar el árbol actual
    raiz = nullptr;

    // Ordenar los usuarios por ID para construir un árbol balanceado
    List<Usuario^>^ usuariosOrdenados = OrdenarUsuariosPorId(usuarios);

    // Construir el árbol balanceado recursivamente
    raiz = ConstruirArbolBalanceadoRecursivo(usuariosOrdenados, 0, usuariosOrdenados->Count - 1);
}

List<Usuario^>^ ArbolUsuarios::OrdenarUsuariosPorId(List<Usuario^>^ usuarios) {
    List<Usuario^>^ ordenados = gcnew List<Usuario^>(usuarios);

    // Usar bubble sort simple
    for (int i = 0; i < ordenados->Count - 1; i++) {
        for (int j = 0; j < ordenados->Count - i - 1; j++) {
            if (ordenados[j]->Id > ordenados[j + 1]->Id) {
                Usuario^ temp = ordenados[j];
                ordenados[j] = ordenados[j + 1];
                ordenados[j + 1] = temp;
            }
        }
    }

    return ordenados;
}

NodoUsuario^ ArbolUsuarios::ConstruirArbolBalanceadoRecursivo(List<Usuario^>^ usuarios, int inicio, int fin) {
    if (inicio > fin) {
        return nullptr;
    }

    // El elemento del medio será la raíz del subárbol
    int medio = (inicio + fin) / 2;
    Usuario^ usuarioMedio = usuarios[medio];
    NodoUsuario^ nuevoNodo = gcnew NodoUsuario(usuarioMedio);

    // Construir recursivamente los subárboles izquierdo y derecho
    nuevoNodo->izquierdo = ConstruirArbolBalanceadoRecursivo(usuarios, inicio, medio - 1);
    nuevoNodo->derecho = ConstruirArbolBalanceadoRecursivo(usuarios, medio + 1, fin);

    return nuevoNodo;
}

void ArbolUsuarios::GuardarEnArchivo(String^ archivo) {
    try {
        StreamWriter^ sw = gcnew StreamWriter(archivo, false);
        auto usuarios = ObtenerInOrden();

        for each (Usuario ^ usuario in usuarios) {
            sw->WriteLine(usuario->ToFileString());
        }
        sw->Close();

        if (!cargandoDesdeArchivo) {
            RegistrarEnReporte("Guardado de datos",
                "Se guardaron todos los usuarios en archivo");
        }
    }
    catch (Exception^ ex) {
        throw gcnew Exception("Error al guardar archivo: " + ex->Message);
    }
}

int ArbolUsuarios::ContarUsuarios() {
    return ObtenerInOrden()->Count;
}

bool ArbolUsuarios::ExisteUsuario(int id) {
    return Buscar(id) != nullptr;
}

void ArbolUsuarios::RegistrarEnReporte(String^ accion, String^ detalles) {
    try {
        StreamWriter^ sw = File::AppendText("reportes.txt");
        sw->WriteLine("[Fecha y hora]: " + DateTime::Now.ToString("yyyy-MM-dd HH:mm:ss"));
        sw->WriteLine("[Generado por]: Módulo de Usuarios");
        sw->WriteLine("[Tipo de reporte]: " + accion);
        sw->WriteLine("");
        sw->WriteLine(detalles);
        sw->WriteLine("----------------------------------------------------------");
        sw->WriteLine("");
        sw->Close();
    }
    catch (Exception^) {
        // Silencioso - no interrumpir el flujo principal por errores de reporte
    }
}