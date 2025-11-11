#pragma once
#include "ArbolUsuarios.h"

namespace ProyectoRutas {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;
    using namespace System::Collections::Generic;

    // Estructura para almacenar información de posición de nodos
    ref class NodoPosicion {
    public:
        Usuario^ usuario;
        Point posicion;
        int nivel;
        Point posicionIzquierdo;
        Point posicionDerecho;
        bool visitado; // Para mostrar el recorrido
        int ordenVisita; // Orden en que fue visitado

        NodoPosicion(Usuario^ u, Point p, int n) : usuario(u), posicion(p), nivel(n) {
            posicionIzquierdo = Point::Empty;
            posicionDerecho = Point::Empty;
            visitado = false;
            ordenVisita = 0;
        }
    };

    public ref class FormularioUsuarios : public Form
    {
    public:
        FormularioUsuarios(void)
        {
            arbolUsuarios = gcnew ArbolUsuarios();
            recorridoActual = gcnew List<Usuario^>();
            zoomLevel = 1.0f;
            offsetX = 0;
            offsetY = 0;
            isPanning = false;
            lastMousePos = Point::Empty;
            InitializeComponent();
            CargarUsuarios();
            ActualizarListaUsuarios();
        }

    private:
        ArbolUsuarios^ arbolUsuarios;
        List<Usuario^>^ recorridoActual; // Para almacenar el recorrido actual
        String^ tipoRecorrido; // Tipo de recorrido seleccionado

        // Variables para zoom y panning
        float zoomLevel;
        int offsetX;
        int offsetY;
        bool isPanning;
        Point lastMousePos;

        // Controles
        TextBox^ txtId;
        TextBox^ txtNombre;
        TextBox^ txtEdad;
        TextBox^ txtSaldo;
        Button^ btnAgregar;
        Button^ btnEditar;
        Button^ btnEliminar;
        Button^ btnBuscar;
        Button^ btnLimpiar;
        Button^ btnInOrden;
        Button^ btnPreOrden;
        Button^ btnPostOrden;
        Button^ btnOrdenNombre;
        Button^ btnZoomIn;
        Button^ btnZoomOut;
        Button^ btnResetZoom;
        ListBox^ lstUsuarios;
        Label^ lblEstado;
        Panel^ panelControles;
        Panel^ panelBotones;
        PictureBox^ pictureBoxArbol;
        Label^ lblRecorrido;
        Label^ lblZoom;

        void InitializeComponent(void)
        {
            this->Text = L"Gestión de Usuarios - Sistema de Transporte La Mancha";
            this->Size = Drawing::Size(1400, 850); // Aumentado para el árbol y controles de zoom
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::FromArgb(240, 245, 249);
            this->MaximizeBox = true;

            // Panel superior
            Panel^ panelSuperior = gcnew Panel();
            panelSuperior->BackColor = Color::FromArgb(44, 62, 80);
            panelSuperior->Size = Drawing::Size(1400, 60);
            panelSuperior->Location = Point(0, 0);
            panelSuperior->Anchor = static_cast<AnchorStyles>(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right);

            Label^ lblTitulo = gcnew Label();
            lblTitulo->Text = L"GESTIÓN DE USUARIOS";
            lblTitulo->Font = gcnew Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);
            lblTitulo->ForeColor = Color::White;
            lblTitulo->AutoSize = true;
            lblTitulo->Location = Point(20, 15);

            panelSuperior->Controls->Add(lblTitulo);

            // Panel de controles
            panelControles = gcnew Panel();
            panelControles->Location = Point(30, 80);
            panelControles->Size = Drawing::Size(400, 200);
            panelControles->BackColor = Color::White;
            panelControles->BorderStyle = BorderStyle::FixedSingle;

            // Campos de entrada
            CrearCampo("ID:", 20, 20, txtId);
            CrearCampo("Nombre:", 20, 60, txtNombre);
            CrearCampo("Edad:", 20, 100, txtEdad);
            CrearCampo("Saldo:", 20, 140, txtSaldo);

            // Panel de botones principales
            panelBotones = gcnew Panel();
            panelBotones->Location = Point(450, 80);
            panelBotones->Size = Drawing::Size(300, 200);
            panelBotones->BackColor = Color::FromArgb(250, 250, 250);
            panelBotones->BorderStyle = BorderStyle::FixedSingle;

            // Botones CRUD
            btnAgregar = CrearBoton("Agregar", 20, 20, Color::FromArgb(39, 174, 96));
            btnAgregar->Click += gcnew EventHandler(this, &FormularioUsuarios::btnAgregar_Click);

            btnEditar = CrearBoton("Editar", 20, 60, Color::FromArgb(41, 128, 185));
            btnEditar->Click += gcnew EventHandler(this, &FormularioUsuarios::btnEditar_Click);

            btnEliminar = CrearBoton("Eliminar", 20, 100, Color::FromArgb(231, 76, 60));
            btnEliminar->Click += gcnew EventHandler(this, &FormularioUsuarios::btnEliminar_Click);

            btnBuscar = CrearBoton("Buscar", 160, 20, Color::FromArgb(155, 89, 182));
            btnBuscar->Click += gcnew EventHandler(this, &FormularioUsuarios::btnBuscar_Click);

            btnLimpiar = CrearBoton("Limpiar", 160, 60, Color::FromArgb(149, 165, 166));
            btnLimpiar->Click += gcnew EventHandler(this, &FormularioUsuarios::btnLimpiar_Click);

            // Panel de recorridos
            Panel^ panelRecorridos = gcnew Panel();
            panelRecorridos->Location = Point(30, 300);
            panelRecorridos->Size = Drawing::Size(700, 70);

            // Botones de recorrido con mejor distribución
            btnInOrden = CrearBotonRecorrido("In-Orden", 20, 10);
            btnInOrden->Click += gcnew EventHandler(this, &FormularioUsuarios::btnInOrden_Click);

            btnPreOrden = CrearBotonRecorrido("Pre-Orden", 160, 10);
            btnPreOrden->Click += gcnew EventHandler(this, &FormularioUsuarios::btnPreOrden_Click);

            btnPostOrden = CrearBotonRecorrido("Post-Orden", 300, 10);
            btnPostOrden->Click += gcnew EventHandler(this, &FormularioUsuarios::btnPostOrden_Click);

            btnOrdenNombre = CrearBotonRecorrido("Orden x Nombre", 440, 10);
            btnOrdenNombre->Click += gcnew EventHandler(this, &FormularioUsuarios::btnOrdenNombre_Click);

            // PictureBox para dibujar el árbol - más grande para acomodar zoom
            pictureBoxArbol = gcnew PictureBox();
            pictureBoxArbol->Location = Point(800, 80);
            pictureBoxArbol->Size = Drawing::Size(550, 400);
            pictureBoxArbol->BackColor = Color::White;
            pictureBoxArbol->BorderStyle = BorderStyle::FixedSingle;
            pictureBoxArbol->Paint += gcnew PaintEventHandler(this, &FormularioUsuarios::pictureBoxArbol_Paint);
            pictureBoxArbol->MouseDown += gcnew MouseEventHandler(this, &FormularioUsuarios::pictureBoxArbol_MouseDown);
            pictureBoxArbol->MouseMove += gcnew MouseEventHandler(this, &FormularioUsuarios::pictureBoxArbol_MouseMove);
            pictureBoxArbol->MouseUp += gcnew MouseEventHandler(this, &FormularioUsuarios::pictureBoxArbol_MouseUp);
            pictureBoxArbol->MouseWheel += gcnew MouseEventHandler(this, &FormularioUsuarios::pictureBoxArbol_MouseWheel);

            Label^ lblArbol = gcnew Label();
            lblArbol->Text = L"Visualización del Árbol BST (Use rueda del mouse para zoom, click y arrastrar para mover)";
            lblArbol->Font = gcnew Drawing::Font(L"Segoe UI", 9, FontStyle::Bold);
            lblArbol->ForeColor = Color::FromArgb(52, 73, 94);
            lblArbol->AutoSize = true;
            lblArbol->Location = Point(800, 60);

            // Panel de controles de zoom
            Panel^ panelZoom = gcnew Panel();
            panelZoom->Location = Point(800, 490);
            panelZoom->Size = Drawing::Size(550, 40);
            panelZoom->BackColor = Color::FromArgb(250, 250, 250);
            panelZoom->BorderStyle = BorderStyle::FixedSingle;

            // Botones de zoom
            btnZoomOut = CrearBotonZoom("-", 20, 5, Color::FromArgb(149, 165, 166));
            btnZoomOut->Click += gcnew EventHandler(this, &FormularioUsuarios::btnZoomOut_Click);

            btnResetZoom = CrearBotonZoom("100%", 70, 5, Color::FromArgb(52, 152, 219));
            btnResetZoom->Click += gcnew EventHandler(this, &FormularioUsuarios::btnResetZoom_Click);

            btnZoomIn = CrearBotonZoom("+", 150, 5, Color::FromArgb(149, 165, 166));
            btnZoomIn->Click += gcnew EventHandler(this, &FormularioUsuarios::btnZoomIn_Click);

            // Label para mostrar nivel de zoom
            lblZoom = gcnew Label();
            lblZoom->Location = Point(200, 10);
            lblZoom->Size = Drawing::Size(150, 20);
            lblZoom->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            lblZoom->ForeColor = Color::FromArgb(52, 73, 94);
            lblZoom->TextAlign = ContentAlignment::MiddleLeft;
            lblZoom->Text = L"Zoom: 100%";

            panelZoom->Controls->AddRange(gcnew array<Control^> {
                btnZoomOut, btnResetZoom, btnZoomIn, lblZoom
            });

            // Label para mostrar información del recorrido
            lblRecorrido = gcnew Label();
            lblRecorrido->Location = Point(800, 540);
            lblRecorrido->Size = Drawing::Size(550, 30);
            lblRecorrido->Font = gcnew Drawing::Font(L"Segoe UI", 9, FontStyle::Bold);
            lblRecorrido->ForeColor = Color::FromArgb(52, 73, 94);
            lblRecorrido->TextAlign = ContentAlignment::MiddleCenter;
            lblRecorrido->Text = L"Seleccione un tipo de recorrido";

            // Lista de usuarios
            lstUsuarios = gcnew ListBox();
            lstUsuarios->Location = Point(30, 580);
            lstUsuarios->Size = Drawing::Size(1320, 200);
            lstUsuarios->Font = gcnew Drawing::Font(L"Consolas", 9);
            lstUsuarios->Anchor = static_cast<AnchorStyles>(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right | AnchorStyles::Bottom);

            // Label de estado
            lblEstado = gcnew Label();
            lblEstado->Location = Point(30, 790);
            lblEstado->Size = Drawing::Size(1320, 30);
            lblEstado->Font = gcnew Drawing::Font(L"Segoe UI", 10);
            lblEstado->ForeColor = Color::FromArgb(52, 73, 94);
            lblEstado->Text = L"Total de usuarios: 0";
            lblEstado->TextAlign = ContentAlignment::MiddleLeft;
            lblEstado->Anchor = static_cast<AnchorStyles>(AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right);

            // Agregar controles
            panelControles->Controls->AddRange(gcnew array<Control^> {
                CrearLabel("ID:", 20, 20), txtId,
                    CrearLabel("Nombre:", 20, 60), txtNombre,
                    CrearLabel("Edad:", 20, 100), txtEdad,
                    CrearLabel("Saldo:", 20, 140), txtSaldo
            });

            panelBotones->Controls->AddRange(gcnew array<Control^> {
                btnAgregar, btnEditar, btnEliminar, btnBuscar, btnLimpiar
            });

            panelRecorridos->Controls->AddRange(gcnew array<Control^> {
                btnInOrden, btnPreOrden, btnPostOrden, btnOrdenNombre
            });

            this->Controls->AddRange(gcnew array<Control^> {
                panelSuperior, panelControles, panelBotones, panelRecorridos,
                    lblArbol, pictureBoxArbol, panelZoom, lblRecorrido, lstUsuarios, lblEstado
            });

            this->Resize += gcnew EventHandler(this, &FormularioUsuarios::FormularioUsuarios_Resize);
        }

        // Métodos auxiliares para crear controles
        Label^ CrearLabel(String^ texto, int x, int y) {
            Label^ label = gcnew Label();
            label->Text = texto;
            label->Location = Point(x, y);
            label->AutoSize = true;
            label->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            return label;
        }

        void CrearCampo(String^ texto, int x, int y, TextBox^% textBox) {
            CrearLabel(texto, x, y);
            textBox = gcnew TextBox();
            textBox->Location = Point(x + 60, y - 3);
            textBox->Size = Drawing::Size(200, 20);
            textBox->Font = gcnew Drawing::Font(L"Segoe UI", 9);
        }

        Button^ CrearBoton(String^ texto, int x, int y, Color color) {
            Button^ btn = gcnew Button();
            btn->Text = texto;
            btn->Location = Point(x, y);
            btn->Size = Drawing::Size(120, 30);
            btn->BackColor = color;
            btn->ForeColor = Color::White;
            btn->FlatStyle = FlatStyle::Flat;
            btn->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            return btn;
        }

        Button^ CrearBotonRecorrido(String^ texto, int x, int y) {
            Button^ btn = gcnew Button();
            btn->Text = texto;
            btn->Location = Point(x, y);
            btn->Size = Drawing::Size(120, 30);
            btn->BackColor = Color::FromArgb(52, 152, 219);
            btn->ForeColor = Color::White;
            btn->FlatStyle = FlatStyle::Flat;
            btn->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            return btn;
        }

        Button^ CrearBotonZoom(String^ texto, int x, int y, Color color) {
            Button^ btn = gcnew Button();
            btn->Text = texto;
            btn->Location = Point(x, y);
            btn->Size = Drawing::Size(50, 30);
            btn->BackColor = color;
            btn->ForeColor = Color::White;
            btn->FlatStyle = FlatStyle::Flat;
            btn->Font = gcnew Drawing::Font(L"Segoe UI", 9, FontStyle::Bold);
            return btn;
        }

        // MÉTODOS PARA ZOOM Y PANNING
    private:
        void btnZoomIn_Click(Object^ sender, EventArgs^ e) {
            zoomLevel *= 1.2f;
            ActualizarZoomLabel();
            pictureBoxArbol->Invalidate();
        }

        void btnZoomOut_Click(Object^ sender, EventArgs^ e) {
            zoomLevel /= 1.2f;
            if (zoomLevel < 0.1f) zoomLevel = 0.1f;
            ActualizarZoomLabel();
            pictureBoxArbol->Invalidate();
        }

        void btnResetZoom_Click(Object^ sender, EventArgs^ e) {
            zoomLevel = 1.0f;
            offsetX = 0;
            offsetY = 0;
            ActualizarZoomLabel();
            pictureBoxArbol->Invalidate();
        }

        void pictureBoxArbol_MouseWheel(Object^ sender, MouseEventArgs^ e) {
            if (e->Delta > 0) {
                zoomLevel *= 1.1f;
            }
            else {
                zoomLevel /= 1.1f;
                if (zoomLevel < 0.1f) zoomLevel = 0.1f;
            }
            ActualizarZoomLabel();
            pictureBoxArbol->Invalidate();
        }

        void pictureBoxArbol_MouseDown(Object^ sender, MouseEventArgs^ e) {
            if (e->Button == Windows::Forms::MouseButtons::Left) {
                isPanning = true;
                lastMousePos = e->Location;
                pictureBoxArbol->Cursor = Cursors::Hand;
            }
        }

        void pictureBoxArbol_MouseMove(Object^ sender, MouseEventArgs^ e) {
            if (isPanning) {
                offsetX += e->X - lastMousePos.X;
                offsetY += e->Y - lastMousePos.Y;
                lastMousePos = e->Location;
                pictureBoxArbol->Invalidate();
            }
        }

        void pictureBoxArbol_MouseUp(Object^ sender, MouseEventArgs^ e) {
            if (e->Button == Windows::Forms::MouseButtons::Left) {
                isPanning = false;
                pictureBoxArbol->Cursor = Cursors::Default;
            }
        }

        void ActualizarZoomLabel() {
            lblZoom->Text = String::Format("Zoom: {0}%", (int)(zoomLevel * 100));
        }

        Point AplicarTransformacion(Point punto) {
            int x = (int)(punto.X * zoomLevel) + offsetX;
            int y = (int)(punto.Y * zoomLevel) + offsetY;
            return Point(x, y);
        }

        // MÉTODOS PARA DIBUJAR EL ÁRBOL BST Y RECORRIDOS
    private:
        void pictureBoxArbol_Paint(Object^ sender, PaintEventArgs^ e) {
            Graphics^ g = e->Graphics;
            g->Clear(Color::White);
            g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

            // Aplicar transformación de zoom y panning
            g->ScaleTransform(zoomLevel, zoomLevel);
            g->TranslateTransform(offsetX / zoomLevel, offsetY / zoomLevel);

            // Dibujar título
            System::Drawing::Font^ fontTitulo = gcnew System::Drawing::Font("Arial", 10, FontStyle::Bold);
            g->DrawString("Árbol BST de Usuarios (por ID)", fontTitulo, Brushes::DarkBlue, 10, 10);

            // Obtener la raíz del árbol
            if (arbolUsuarios == nullptr) return;

            NodoUsuario^ raiz = arbolUsuarios->ObtenerRaiz();
            if (raiz == nullptr) {
                g->DrawString("Árbol vacío", gcnew System::Drawing::Font("Arial", 12, FontStyle::Bold),
                    Brushes::Gray, 150, 120);
                return;
            }

            // Calcular posiciones de todos los nodos
            List<NodoPosicion^>^ nodosConPosicion = gcnew List<NodoPosicion^>();
            CalcularPosiciones(nodosConPosicion, raiz, 200, 50, 0, 120);

            // Marcar nodos visitados en el recorrido actual
            MarcarNodosVisitados(nodosConPosicion);

            // Dibujar líneas primero
            DibujarLineas(g, nodosConPosicion);

            // Dibujar flechas del recorrido si hay un recorrido activo
            if (recorridoActual->Count > 0) {
                DibujarFlechasRecorrido(g, nodosConPosicion);
            }

            // Dibujar nodos después
            for each (NodoPosicion ^ nodoPos in nodosConPosicion) {
                if (nodoPos->usuario != nullptr) {
                    DibujarNodo(g, nodoPos);
                }
            }

            // Dibujar leyenda
            DibujarLeyenda(g);
        }

        void CalcularPosiciones(List<NodoPosicion^>^ lista, NodoUsuario^ nodo,
            int x, int y, int nivel, int separacion) {
            if (nodo == nullptr) return;

            try {
                Usuario^ usuario = arbolUsuarios->ObtenerUsuario(nodo);
                if (usuario == nullptr) return;

                Point posActual = Point(x, y);
                NodoPosicion^ nodoPos = gcnew NodoPosicion(usuario, posActual, nivel);
                lista->Add(nodoPos);

                int nuevaSeparacion = Math::Max(separacion / 2, 40);
                int nuevaY = y + 60;

                NodoUsuario^ izquierdo = arbolUsuarios->ObtenerIzquierdo(nodo);
                NodoUsuario^ derecho = arbolUsuarios->ObtenerDerecho(nodo);

                if (izquierdo != nullptr) {
                    Point posIzquierdo = Point(x - nuevaSeparacion, nuevaY);
                    nodoPos->posicionIzquierdo = posIzquierdo;
                    CalcularPosiciones(lista, izquierdo, x - nuevaSeparacion, nuevaY, nivel + 1, nuevaSeparacion);
                }

                if (derecho != nullptr) {
                    Point posDerecho = Point(x + nuevaSeparacion, nuevaY);
                    nodoPos->posicionDerecho = posDerecho;
                    CalcularPosiciones(lista, derecho, x + nuevaSeparacion, nuevaY, nivel + 1, nuevaSeparacion);
                }
            }
            catch (Exception^ ex) {
                System::Diagnostics::Debug::WriteLine("Error en CalcularPosiciones: " + ex->Message);
            }
        }

        void MarcarNodosVisitados(List<NodoPosicion^>^ nodos) {
            // Resetear todos los nodos
            for each (NodoPosicion ^ nodo in nodos) {
                nodo->visitado = false;
                nodo->ordenVisita = 0;
            }

            // Marcar nodos del recorrido actual
            if (recorridoActual != nullptr && recorridoActual->Count > 0) {
                for (int i = 0; i < recorridoActual->Count; i++) {
                    for each (NodoPosicion ^ nodo in nodos) {
                        if (nodo->usuario->Id == recorridoActual[i]->Id) {
                            nodo->visitado = true;
                            nodo->ordenVisita = i + 1;
                            break;
                        }
                    }
                }
            }
        }

        void DibujarLineas(Graphics^ g, List<NodoPosicion^>^ nodos) {
            Pen^ penLinea = gcnew Pen(Color::Gray, 2);
            penLinea->EndCap = System::Drawing::Drawing2D::LineCap::Round;

            for each (NodoPosicion ^ nodoPos in nodos) {
                if (nodoPos->posicionIzquierdo != Point::Empty) {
                    g->DrawLine(penLinea,
                        nodoPos->posicion.X + 15, nodoPos->posicion.Y + 15,
                        nodoPos->posicionIzquierdo.X + 15, nodoPos->posicionIzquierdo.Y + 15);
                }

                if (nodoPos->posicionDerecho != Point::Empty) {
                    g->DrawLine(penLinea,
                        nodoPos->posicion.X + 15, nodoPos->posicion.Y + 15,
                        nodoPos->posicionDerecho.X + 15, nodoPos->posicionDerecho.Y + 15);
                }
            }
        }

        void DibujarFlechasRecorrido(Graphics^ g, List<NodoPosicion^>^ nodos) {
            if (recorridoActual->Count < 2) return;

            Pen^ penFlecha = gcnew Pen(Color::Red, 3);
            penFlecha->EndCap = System::Drawing::Drawing2D::LineCap::ArrowAnchor;
            penFlecha->StartCap = System::Drawing::Drawing2D::LineCap::Round;

            // Encontrar las posiciones de los nodos en el recorrido
            List<Point>^ puntosRecorrido = gcnew List<Point>();
            for each (Usuario ^ usuario in recorridoActual) {
                for each (NodoPosicion ^ nodo in nodos) {
                    if (nodo->usuario->Id == usuario->Id) {
                        puntosRecorrido->Add(Point(nodo->posicion.X + 15, nodo->posicion.Y + 15));
                        break;
                    }
                }
            }

            // Dibujar líneas con flechas entre nodos consecutivos
            for (int i = 0; i < puntosRecorrido->Count - 1; i++) {
                g->DrawLine(penFlecha, puntosRecorrido[i], puntosRecorrido[i + 1]);
            }

            delete penFlecha;
        }

        void DibujarNodo(Graphics^ g, NodoPosicion^ nodoPos) {
            // TODOS los nodos tienen el mismo color ahora
            Brush^ brushFondo;
            if (nodoPos->visitado) {
                brushFondo = Brushes::Gold; // Nodo visitado en amarillo
            }
            else {
                brushFondo = Brushes::LightBlue; // Todos los nodos no visitados son azules
            }

            // Dibujar círculo del nodo
            System::Drawing::Rectangle rect = System::Drawing::Rectangle(nodoPos->posicion.X, nodoPos->posicion.Y, 30, 30);
            g->FillEllipse(brushFondo, rect);
            g->DrawEllipse(Pens::DarkBlue, rect);

            // Dibujar ID del usuario
            String^ textoID = nodoPos->usuario->Id.ToString();
            System::Drawing::Font^ font = gcnew System::Drawing::Font("Arial", 8, FontStyle::Bold);
            SizeF textSize = g->MeasureString(textoID, font);

            float xText = nodoPos->posicion.X + (30 - textSize.Width) / 2;
            float yText = nodoPos->posicion.Y + (30 - textSize.Height) / 2;
            g->DrawString(textoID, font, Brushes::Black, xText, yText);

            // Dibujar número de orden si el nodo fue visitado
            if (nodoPos->visitado) {
                String^ textoOrden = nodoPos->ordenVisita.ToString();
                System::Drawing::Font^ fontOrden = gcnew System::Drawing::Font("Arial", 7, FontStyle::Bold);
                g->DrawString(textoOrden, fontOrden, Brushes::DarkGreen,
                    nodoPos->posicion.X + 25, nodoPos->posicion.Y - 10);
                delete fontOrden;
            }

            delete font;
        }

        void DibujarLeyenda(Graphics^ g) {
            int leyendaY = 280; // Posición fija para la leyenda

            // Nodo normal
            g->FillEllipse(Brushes::LightBlue, 10, leyendaY, 15, 15);
            g->DrawEllipse(Pens::DarkBlue, 10, leyendaY, 15, 15);
            g->DrawString("Nodo", gcnew System::Drawing::Font("Arial", 8), Brushes::Black, 30, leyendaY);

            // Nodo visitado
            g->FillEllipse(Brushes::Gold, 10, leyendaY + 20, 15, 15);
            g->DrawEllipse(Pens::DarkBlue, 10, leyendaY + 20, 15, 15);
            g->DrawString("Visitado", gcnew System::Drawing::Font("Arial", 8), Brushes::Black, 30, leyendaY + 20);
        }

        // Resto de los métodos permanecen iguales (CargarUsuarios, ActualizarListaUsuarios, etc.)
        // ... [Los métodos existentes se mantienen igual]

        void CargarUsuarios() {
            try {
                arbolUsuarios->CargarDesdeArchivo("usuarios.txt");
            }
            catch (Exception^ ex) {
                MessageBox::Show("Error al cargar usuarios: " + ex->Message, "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }
        }

        void ActualizarListaUsuarios() {
            lstUsuarios->Items->Clear();
            auto usuarios = arbolUsuarios->ObtenerInOrden();

            for each (Usuario ^ usuario in usuarios) {
                lstUsuarios->Items->Add(usuario->ToString());
            }

            lblEstado->Text = String::Format("Total de usuarios: {0}", arbolUsuarios->ContarUsuarios());
            pictureBoxArbol->Invalidate(); // Redibujar el árbol
        }

        void MostrarUsuarios(List<Usuario^>^ usuarios) {
            lstUsuarios->Items->Clear();
            for each (Usuario ^ usuario in usuarios) {
                lstUsuarios->Items->Add(usuario->ToString());
            }
            lblEstado->Text = String::Format("Mostrando: {0} usuarios", usuarios->Count);
        }

        void LimpiarCampos() {
            txtId->Clear();
            txtNombre->Clear();
            txtEdad->Clear();
            txtSaldo->Clear();
            txtId->Focus();
        }

        bool ValidarCampos() {
            if (String::IsNullOrEmpty(txtId->Text) ||
                String::IsNullOrEmpty(txtNombre->Text) ||
                String::IsNullOrEmpty(txtEdad->Text) ||
                String::IsNullOrEmpty(txtSaldo->Text)) {
                MessageBox::Show("Todos los campos son obligatorios", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return false;
            }

            try {
                Int32::Parse(txtId->Text);
                Int32::Parse(txtEdad->Text);
                Double::Parse(txtSaldo->Text);
                return true;
            }
            catch (Exception^) {
                MessageBox::Show("ID, Edad y Saldo deben ser números válidos", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return false;
            }
        }

        // Event handlers para los botones CRUD (se mantienen igual)
        void btnAgregar_Click(Object^ sender, EventArgs^ e) {
            if (!ValidarCampos()) return;

            try {
                int id = Int32::Parse(txtId->Text);
                if (arbolUsuarios->ExisteUsuario(id)) {
                    MessageBox::Show("Ya existe un usuario con este ID", "Error",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                    return;
                }

                Usuario^ usuario = gcnew Usuario(
                    id,
                    txtNombre->Text,
                    Int32::Parse(txtEdad->Text),
                    Double::Parse(txtSaldo->Text)
                );

                arbolUsuarios->Insertar(usuario);
                ActualizarListaUsuarios();
                LimpiarCampos();

                MessageBox::Show("Usuario agregado correctamente", "Éxito",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
            catch (Exception^ ex) {
                MessageBox::Show("Error al agregar usuario: " + ex->Message, "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void btnEditar_Click(Object^ sender, EventArgs^ e) {
            if (!ValidarCampos()) return;

            try {
                int id = Int32::Parse(txtId->Text);
                Usuario^ usuarioExistente = arbolUsuarios->Buscar(id);

                if (usuarioExistente == nullptr) {
                    MessageBox::Show("No existe un usuario con este ID", "Error",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                    return;
                }

                Usuario^ usuario = gcnew Usuario(
                    id,
                    txtNombre->Text,
                    Int32::Parse(txtEdad->Text),
                    Double::Parse(txtSaldo->Text)
                );

                arbolUsuarios->Actualizar(usuario);
                ActualizarListaUsuarios();
                LimpiarCampos();

                MessageBox::Show("Usuario actualizado correctamente", "Éxito",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
            catch (Exception^ ex) {
                MessageBox::Show("Error al editar usuario: " + ex->Message, "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void btnEliminar_Click(Object^ sender, EventArgs^ e) {
            if (String::IsNullOrEmpty(txtId->Text)) {
                MessageBox::Show("Ingrese el ID del usuario a eliminar", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            try {
                int id = Int32::Parse(txtId->Text);
                Usuario^ usuario = arbolUsuarios->Buscar(id);

                if (usuario == nullptr) {
                    MessageBox::Show("No existe un usuario con este ID", "Error",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                    return;
                }

                System::Windows::Forms::DialogResult resultado = MessageBox::Show(
                    String::Format("¿Está seguro de eliminar al usuario?\n{0}", usuario->ToString()),
                    "Confirmar eliminación",
                    MessageBoxButtons::YesNo,
                    MessageBoxIcon::Warning
                );

                if (resultado == System::Windows::Forms::DialogResult::Yes) {
                    if (arbolUsuarios->Eliminar(id)) {
                        ActualizarListaUsuarios();
                        LimpiarCampos();
                        MessageBox::Show("Usuario eliminado correctamente", "Éxito",
                            MessageBoxButtons::OK, MessageBoxIcon::Information);
                    }
                }
            }
            catch (Exception^ ex) {
                MessageBox::Show("Error al eliminar usuario: " + ex->Message, "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void btnBuscar_Click(Object^ sender, EventArgs^ e) {
            if (String::IsNullOrEmpty(txtId->Text)) {
                MessageBox::Show("Ingrese el ID del usuario a buscar", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            try {
                int id = Int32::Parse(txtId->Text);
                Usuario^ usuario = arbolUsuarios->Buscar(id);

                if (usuario != nullptr) {
                    txtNombre->Text = usuario->Nombre;
                    txtEdad->Text = usuario->Edad.ToString();
                    txtSaldo->Text = usuario->Saldo.ToString();

                    MessageBox::Show("Usuario encontrado", "Búsqueda exitosa",
                        MessageBoxButtons::OK, MessageBoxIcon::Information);
                }
                else {
                    MessageBox::Show("No se encontró ningún usuario con este ID", "Búsqueda",
                        MessageBoxButtons::OK, MessageBoxIcon::Information);
                    LimpiarCampos();
                }
            }
            catch (Exception^ ex) {
                MessageBox::Show("Error al buscar usuario: " + ex->Message, "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void btnLimpiar_Click(Object^ sender, EventArgs^ e) {
            LimpiarCampos();
            ActualizarListaUsuarios();
            recorridoActual->Clear();
            tipoRecorrido = nullptr;
            lblRecorrido->Text = L"Seleccione un tipo de recorrido";
            pictureBoxArbol->Invalidate();
        }

        void btnInOrden_Click(Object^ sender, EventArgs^ e) {
            recorridoActual = arbolUsuarios->ObtenerInOrden();
            tipoRecorrido = "In-Orden";
            MostrarUsuarios(recorridoActual);
            lblRecorrido->Text = L"Recorrido: In-Orden (Izquierda - Raíz - Derecha)";
            pictureBoxArbol->Invalidate();
        }

        void btnPreOrden_Click(Object^ sender, EventArgs^ e) {
            recorridoActual = arbolUsuarios->ObtenerPreOrden();
            tipoRecorrido = "Pre-Orden";
            MostrarUsuarios(recorridoActual);
            lblRecorrido->Text = L"Recorrido: Pre-Orden (Raíz - Izquierda - Derecha)";
            pictureBoxArbol->Invalidate();
        }

        void btnPostOrden_Click(Object^ sender, EventArgs^ e) {
            recorridoActual = arbolUsuarios->ObtenerPostOrden();
            tipoRecorrido = "Post-Orden";
            MostrarUsuarios(recorridoActual);
            lblRecorrido->Text = L"Recorrido: Post-Orden (Izquierda - Derecha - Raíz)";
            pictureBoxArbol->Invalidate();
        }

        void btnOrdenNombre_Click(Object^ sender, EventArgs^ e) {
            recorridoActual = arbolUsuarios->ObtenerUsuariosOrdenadosPorNombre();
            tipoRecorrido = "Orden por Nombre";
            MostrarUsuarios(recorridoActual);
            lblRecorrido->Text = L"Recorrido: Orden Alfabético por Nombre";
            pictureBoxArbol->Invalidate();
        }

        void FormularioUsuarios_Resize(Object^ sender, EventArgs^ e) {
            if (lstUsuarios != nullptr) {
                lstUsuarios->Width = this->ClientSize.Width - 60;
            }
            if (lblEstado != nullptr) {
                lblEstado->Width = this->ClientSize.Width - 60;
            }
        }
    };
}