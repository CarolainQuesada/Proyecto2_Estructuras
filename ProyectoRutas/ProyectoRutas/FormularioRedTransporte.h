#pragma once
#include "Graph.h"
#include <msclr/marshal_cppstd.h>

namespace ProyectoRutas {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;
    using namespace System::Collections::Generic;

    public ref class FormularioRedTransporte : public Form
    {
    private:
        Graph* graph;
        std::vector<int>* shortestPath;
        std::vector<int>* currentTraversal;
        std::vector<std::pair<int, int>>* mst;

        // Modos de interacción
        bool modoAgregarEstacion;
        bool modoAgregarCamino;
        bool modoSeleccionRutaCorta;
        bool modoSeleccionBFS;
        bool modoSeleccionDFS;
        bool modoSeleccionExpansion;
        int primerNodoCamino;
        int nodoInicioRuta;
        int nodoFinRuta;
        int nodoInicioRecorrido;

        // Controles
        TextBox^ txtNombreEstacion;
        TextBox^ txtPesoCamino;
        Button^ btnAgregarEstacion;
        Button^ btnAgregarCamino;
        Button^ btnMostrarMatriz;
        Button^ btnRutaMasCorta;
        Button^ btnRecorridoAnchura;
        Button^ btnRecorridoProfundidad;
        Button^ btnExpansionMinima;
        Button^ btnRegresar;
        Button^ btnLimpiarSeleccion;
        Button^ btnCargarGrafo;
        Button^ btnGuardarGrafo;
        DataGridView^ dgvMatriz;
        PictureBox^ pbMapa;
        Label^ lblEstado;
        Label^ lblInstrucciones;
        Label^ lblPesoCamino;
        Panel^ panelControles;

    public:
        FormularioRedTransporte(void)
        {
            graph = new Graph();
            shortestPath = new std::vector<int>();
            currentTraversal = new std::vector<int>();
            mst = new std::vector<std::pair<int, int>>();
            modoAgregarEstacion = false;
            modoAgregarCamino = false;
            modoSeleccionRutaCorta = false;
            modoSeleccionBFS = false;
            modoSeleccionDFS = false;
            modoSeleccionExpansion = false;
            primerNodoCamino = -1;
            nodoInicioRuta = -1;
            nodoFinRuta = -1;
            nodoInicioRecorrido = -1;

            InitializeComponent();

            // Cargar grafo al iniciar
            if (graph->cargarDesdeArchivo("caminos.txt")) {
                lblEstado->Text = "Grafo cargado exitosamente";
            }

            ActualizarEstado();
        }

    protected:
        ~FormularioRedTransporte()
        {
            // Guardar grafo al cerrar
            graph->guardarEnArchivo("caminos.txt");

            if (components)
                delete components;
            delete graph;
            delete shortestPath;
            delete currentTraversal;
            delete mst;
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void)
        {
            this->Text = L"Red de Transporte - Sistema de Transporte La Mancha";
            this->Size = Drawing::Size(1270, 720);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::FromArgb(240, 245, 249);
            this->MaximizeBox = true;

            // === Panel de controles ===
            panelControles = gcnew Panel();
            panelControles->Location = Point(30, 20);
            panelControles->Size = Drawing::Size(500, 280);
            panelControles->BackColor = Color::White;
            panelControles->BorderStyle = BorderStyle::FixedSingle;

            // Campos para agregar estación
            Label^ lblNombreEstacion = gcnew Label();
            lblNombreEstacion->Text = L"Nombre de la Estación:";
            lblNombreEstacion->Location = Point(20, 20);
            lblNombreEstacion->AutoSize = true;
            lblNombreEstacion->Font = gcnew Drawing::Font(L"Segoe UI", 9);

            txtNombreEstacion = gcnew TextBox();
            txtNombreEstacion->Location = Point(150, 18);
            txtNombreEstacion->Size = Drawing::Size(180, 20);
            txtNombreEstacion->Font = gcnew Drawing::Font(L"Segoe UI", 9);

            btnAgregarEstacion = gcnew Button();
            btnAgregarEstacion->Text = L"➕ Agregar Estación";
            btnAgregarEstacion->Location = Point(340, 15);
            btnAgregarEstacion->Size = Drawing::Size(150, 30); 
            btnAgregarEstacion->BackColor = Color::FromArgb(39, 174, 96);
            btnAgregarEstacion->ForeColor = Color::White;
            btnAgregarEstacion->FlatStyle = FlatStyle::Flat;
            btnAgregarEstacion->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            btnAgregarEstacion->Click += gcnew EventHandler(this, &FormularioRedTransporte::btnAgregarEstacion_Click);

            // Campo para peso del camino
            lblPesoCamino = gcnew Label();
            lblPesoCamino->Text = L"Peso del Camino:";
            lblPesoCamino->Location = Point(20, 60);
            lblPesoCamino->AutoSize = true;
            lblPesoCamino->Font = gcnew Drawing::Font(L"Segoe UI", 9);

            txtPesoCamino = gcnew TextBox();
            txtPesoCamino->Location = Point(120, 58);
            txtPesoCamino->Size = Drawing::Size(60, 20);
            txtPesoCamino->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            txtPesoCamino->Text = "10";

            // Botones de operaciones básicas
            btnAgregarCamino = gcnew Button();
            btnAgregarCamino->Text = L"🛣️ Agregar Camino";
            btnAgregarCamino->Location = Point(190, 55);
            btnAgregarCamino->Size = Drawing::Size(150, 30);
            btnAgregarCamino->BackColor = Color::FromArgb(41, 128, 185);
            btnAgregarCamino->ForeColor = Color::White;
            btnAgregarCamino->FlatStyle = FlatStyle::Flat;
            btnAgregarCamino->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            btnAgregarCamino->Click += gcnew EventHandler(this, &FormularioRedTransporte::btnAgregarCamino_Click);

            btnLimpiarSeleccion = gcnew Button();
            btnLimpiarSeleccion->Text = L"🧹 Limpiar Selección";
            btnLimpiarSeleccion->Location = Point(350, 55);
            btnLimpiarSeleccion->Size = Drawing::Size(140, 30);
            btnLimpiarSeleccion->BackColor = Color::FromArgb(149, 165, 166);
            btnLimpiarSeleccion->ForeColor = Color::White;
            btnLimpiarSeleccion->FlatStyle = FlatStyle::Flat;
            btnLimpiarSeleccion->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            btnLimpiarSeleccion->Click += gcnew EventHandler(this, &FormularioRedTransporte::btnLimpiarSeleccion_Click);

            // Botones de archivo
            btnCargarGrafo = gcnew Button();
            btnCargarGrafo->Text = L"📂 Cargar Grafo";
            btnCargarGrafo->Location = Point(20, 100);
            btnCargarGrafo->Size = Drawing::Size(150, 30);
            btnCargarGrafo->BackColor = Color::FromArgb(155, 89, 182);
            btnCargarGrafo->ForeColor = Color::White;
            btnCargarGrafo->FlatStyle = FlatStyle::Flat;
            btnCargarGrafo->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            btnCargarGrafo->Click += gcnew EventHandler(this, &FormularioRedTransporte::btnCargarGrafo_Click);

            btnGuardarGrafo = gcnew Button();
            btnGuardarGrafo->Text = L"💾 Guardar Grafo";
            btnGuardarGrafo->Location = Point(180, 100);
            btnGuardarGrafo->Size = Drawing::Size(150, 30);
            btnGuardarGrafo->BackColor = Color::FromArgb(155, 89, 182);
            btnGuardarGrafo->ForeColor = Color::White;
            btnGuardarGrafo->FlatStyle = FlatStyle::Flat;
            btnGuardarGrafo->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            btnGuardarGrafo->Click += gcnew EventHandler(this, &FormularioRedTransporte::btnGuardarGrafo_Click);

            btnMostrarMatriz = gcnew Button();
            btnMostrarMatriz->Text = L"📊 Mostrar Matriz";
            btnMostrarMatriz->Location = Point(340, 100);
            btnMostrarMatriz->Size = Drawing::Size(150, 30);
            btnMostrarMatriz->BackColor = Color::FromArgb(155, 89, 182);
            btnMostrarMatriz->ForeColor = Color::White;
            btnMostrarMatriz->FlatStyle = FlatStyle::Flat;
            btnMostrarMatriz->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            btnMostrarMatriz->Click += gcnew EventHandler(this, &FormularioRedTransporte::btnMostrarMatriz_Click);

            btnRegresar = gcnew Button();
            btnRegresar->Text = L"🔙 Regresar";
            btnRegresar->Location = Point(20, 140);
            btnRegresar->Size = Drawing::Size(150, 30);
            btnRegresar->BackColor = Color::FromArgb(231, 76, 60);
            btnRegresar->ForeColor = Color::White;
            btnRegresar->FlatStyle = FlatStyle::Flat;
            btnRegresar->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            btnRegresar->Click += gcnew EventHandler(this, &FormularioRedTransporte::btnRegresar_Click);

            // === Panel de algoritmos ===
            Panel^ panelAlgoritmos = gcnew Panel();
            panelAlgoritmos->Location = Point(30, 320);
            panelAlgoritmos->Size = Drawing::Size(500, 150);
            panelAlgoritmos->BackColor = Color::FromArgb(250, 250, 250);
            panelAlgoritmos->BorderStyle = BorderStyle::FixedSingle;

            Label^ lblAlgoritmos = gcnew Label();
            lblAlgoritmos->Text = L"ALGORITMOS DE GRAFOS";
            lblAlgoritmos->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            lblAlgoritmos->ForeColor = Color::FromArgb(52, 73, 94);
            lblAlgoritmos->AutoSize = true;
            lblAlgoritmos->Location = Point(10, 10);

            // Botones de algoritmos
            btnRutaMasCorta = gcnew Button();
            btnRutaMasCorta->Text = L"📍 Ruta Más Corta";
            btnRutaMasCorta->Location = Point(20, 40);
            btnRutaMasCorta->Size = Drawing::Size(220, 30);
            btnRutaMasCorta->BackColor = Color::FromArgb(52, 152, 219);
            btnRutaMasCorta->ForeColor = Color::White;
            btnRutaMasCorta->FlatStyle = FlatStyle::Flat;
            btnRutaMasCorta->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            btnRutaMasCorta->Click += gcnew EventHandler(this, &FormularioRedTransporte::btnRutaMasCorta_Click);

            btnRecorridoAnchura = gcnew Button();
            btnRecorridoAnchura->Text = L"↔️ Recorrido Anchura";
            btnRecorridoAnchura->Location = Point(260, 40);
            btnRecorridoAnchura->Size = Drawing::Size(220, 30);
            btnRecorridoAnchura->BackColor = Color::FromArgb(52, 152, 219);
            btnRecorridoAnchura->ForeColor = Color::White;
            btnRecorridoAnchura->FlatStyle = FlatStyle::Flat;
            btnRecorridoAnchura->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            btnRecorridoAnchura->Click += gcnew EventHandler(this, &FormularioRedTransporte::btnRecorridoAnchura_Click);

            btnRecorridoProfundidad = gcnew Button();
            btnRecorridoProfundidad->Text = L"↕️ Recorrido Profundidad";
            btnRecorridoProfundidad->Location = Point(20, 80);
            btnRecorridoProfundidad->Size = Drawing::Size(220, 30);
            btnRecorridoProfundidad->BackColor = Color::FromArgb(52, 152, 219);
            btnRecorridoProfundidad->ForeColor = Color::White;
            btnRecorridoProfundidad->FlatStyle = FlatStyle::Flat;
            btnRecorridoProfundidad->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            btnRecorridoProfundidad->Click += gcnew EventHandler(this, &FormularioRedTransporte::btnRecorridoProfundidad_Click);

            btnExpansionMinima = gcnew Button();
            btnExpansionMinima->Text = L"🌳 Expansión Mínima";
            btnExpansionMinima->Location = Point(260, 80);
            btnExpansionMinima->Size = Drawing::Size(220, 30);
            btnExpansionMinima->BackColor = Color::FromArgb(52, 152, 219);
            btnExpansionMinima->ForeColor = Color::White;
            btnExpansionMinima->FlatStyle = FlatStyle::Flat;
            btnExpansionMinima->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            btnExpansionMinima->Click += gcnew EventHandler(this, &FormularioRedTransporte::btnExpansionMinima_Click);

            panelAlgoritmos->Controls->AddRange(gcnew array<Control^> {
                lblAlgoritmos, btnRutaMasCorta, btnRecorridoAnchura,
                    btnRecorridoProfundidad, btnExpansionMinima
            });

            // === DataGridView para matriz ===
            dgvMatriz = gcnew DataGridView();
            dgvMatriz->Location = Point(550, 20);
            dgvMatriz->Size = Drawing::Size(400, 250);
            dgvMatriz->BackgroundColor = Color::White;
            dgvMatriz->BorderStyle = BorderStyle::FixedSingle;
            dgvMatriz->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::AllCells;
            dgvMatriz->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(44, 62, 80);
            dgvMatriz->ColumnHeadersDefaultCellStyle->ForeColor = Color::White;
            dgvMatriz->EnableHeadersVisualStyles = false;

            // === PictureBox para el mapa ===
            pbMapa = gcnew PictureBox();
            pbMapa->Location = Point(550, 280);
            pbMapa->Size = Drawing::Size(700, 400);
            pbMapa->BackColor = Color::White;
            pbMapa->BorderStyle = BorderStyle::FixedSingle;
            pbMapa->SizeMode = PictureBoxSizeMode::StretchImage;
            pbMapa->Cursor = Cursors::Hand;
            pbMapa->Click += gcnew EventHandler(this, &FormularioRedTransporte::pbMapa_Click);
            pbMapa->Paint += gcnew PaintEventHandler(this, &FormularioRedTransporte::pbMapa_Paint);

            // Cargar imagen de fondo del mapa
            try {
                pbMapa->Image = Image::FromFile("Data\\mapa_fondo.png");
            }
            catch (Exception^) {
                // Si no existe, crear un fondo simple
                Bitmap^ bmp = gcnew Bitmap(pbMapa->Width, pbMapa->Height);
                Graphics^ g = Graphics::FromImage(bmp);
                g->Clear(Color::FromArgb(240, 248, 255));
                g->DrawString("Mapa de Transporte La Mancha",
                    gcnew Drawing::Font("Arial", 16, FontStyle::Bold),
                    Brushes::DarkBlue, 200, 180);
                pbMapa->Image = bmp;
            }

            // === Label de estado ===
            lblEstado = gcnew Label();
            lblEstado->Location = Point(30, 490);
            lblEstado->Size = Drawing::Size(500, 40);
            lblEstado->Font = gcnew Drawing::Font(L"Segoe UI", 10);
            lblEstado->ForeColor = Color::FromArgb(52, 73, 94);
            lblEstado->Text = L"Listo para interactuar con el mapa";

            // === Label de instrucciones ===
            lblInstrucciones = gcnew Label();
            lblInstrucciones->Location = Point(30, 530);
            lblInstrucciones->Size = Drawing::Size(500, 60);
            lblInstrucciones->Font = gcnew Drawing::Font(L"Segoe UI", 9);
            lblInstrucciones->ForeColor = Color::FromArgb(127, 140, 141);
            lblInstrucciones->Text = L"Instrucciones:\n- Click en 'Agregar Estación' y luego en el mapa\n- Click en 'Agregar Camino' y seleccione dos estaciones\n- Para algoritmos, seleccione los nodos requeridos";

            // === Agregar controles a los paneles ===
            panelControles->Controls->AddRange(gcnew array<Control^> {
                lblNombreEstacion, txtNombreEstacion, btnAgregarEstacion,
                    lblPesoCamino, txtPesoCamino, btnAgregarCamino, btnLimpiarSeleccion,
                    btnCargarGrafo, btnGuardarGrafo, btnMostrarMatriz, btnRegresar
            });

            // === Agregar todos los controles al formulario ===
            this->Controls->AddRange(gcnew array<Control^> {
                panelControles, panelAlgoritmos,
                    dgvMatriz, pbMapa, lblEstado, lblInstrucciones
            });
        }

        // === MÉTODOS DE FUNCIONALIDAD ===

        void ActualizarEstado() {
            if (modoAgregarEstacion) {
                lblEstado->Text = "Modo: Agregar Estación - Haga click en el mapa";
                lblEstado->ForeColor = Color::FromArgb(39, 174, 96);
            }
            else if (modoAgregarCamino) {
                if (primerNodoCamino == -1) {
                    lblEstado->Text = "Modo: Agregar Camino - Seleccione primer nodo";
                }
                else {
                    auto nodos = graph->getNodes();
                    lblEstado->Text = String::Format("Seleccione segundo nodo para conectar con: {0}",
                        gcnew String(nodos[primerNodoCamino].c_str()));
                }
                lblEstado->ForeColor = Color::FromArgb(41, 128, 185);
            }
            else if (modoSeleccionRutaCorta) {
                if (nodoInicioRuta == -1) {
                    lblEstado->Text = "Seleccione nodo de INICIO para ruta más corta";
                }
                else if (nodoFinRuta == -1) {
                    auto nodos = graph->getNodes();
                    lblEstado->Text = String::Format("Seleccione nodo de DESTINO para ruta desde: {0}",
                        gcnew String(nodos[nodoInicioRuta].c_str()));
                }
                lblEstado->ForeColor = Color::FromArgb(231, 76, 60);
            }
            else if (modoSeleccionBFS) {
                if (nodoInicioRecorrido == -1) {
                    lblEstado->Text = "Seleccione nodo de INICIO para Recorrido en Anchura (BFS)";
                }
                lblEstado->ForeColor = Color::FromArgb(52, 152, 219);
            }
            else if (modoSeleccionDFS) {
                if (nodoInicioRecorrido == -1) {
                    lblEstado->Text = "Seleccione nodo de INICIO para Recorrido en Profundidad (DFS)";
                }
                lblEstado->ForeColor = Color::FromArgb(52, 152, 219);
            }
            else if (modoSeleccionExpansion) {
                lblEstado->Text = "Calculando expansión mínima para todo el grafo...";
                lblEstado->ForeColor = Color::FromArgb(155, 89, 182);
            }
            else {
                lblEstado->Text = "Listo para interactuar con el mapa";
                lblEstado->ForeColor = Color::FromArgb(52, 73, 94);
            }

            pbMapa->Invalidate();
        }

        void LimpiarSeleccion() {
            modoAgregarEstacion = false;
            modoAgregarCamino = false;
            modoSeleccionRutaCorta = false;
            modoSeleccionBFS = false;
            modoSeleccionDFS = false;
            modoSeleccionExpansion = false;
            primerNodoCamino = -1;
            nodoInicioRuta = -1;
            nodoFinRuta = -1;
            nodoInicioRecorrido = -1;
            shortestPath->clear();
            currentTraversal->clear();
            mst->clear();
            txtPesoCamino->Text = "10";
            ActualizarEstado();
        }

        int EncontrarNodoCercano(int x, int y) {
            auto posiciones = graph->getNodePositions();
            int radio = 30;

            for (auto& pair : posiciones) {
                int nodeX = pair.second.first;
                int nodeY = pair.second.second;

                double distancia = Math::Sqrt(Math::Pow(x - nodeX, 2) + Math::Pow(y - nodeY, 2));
                if (distancia <= radio) {
                    return pair.first;
                }
            }
            return -1;
        }

        // === MÉTODOS PARA PERSISTENCIA ===

        void btnCargarGrafo_Click(Object^ sender, EventArgs^ e) {
            if (graph->cargarDesdeArchivo("caminos.txt")) {
                MessageBox::Show("Grafo cargado exitosamente desde caminos.txt", "Éxito",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
                LimpiarSeleccion();
                pbMapa->Invalidate();
            }
            else {
                MessageBox::Show("Error al cargar el grafo. El archivo puede no existir.", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void btnGuardarGrafo_Click(Object^ sender, EventArgs^ e) {
            if (graph->guardarEnArchivo("caminos.txt")) {
                MessageBox::Show("Grafo guardado exitosamente en caminos.txt", "Éxito",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
            else {
                MessageBox::Show("Error al guardar el grafo", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        // === EVENTOS ACTUALIZADOS ===

        void btnRegresar_Click(Object^ sender, EventArgs^ e) {
            // Guardar antes de cerrar
            graph->guardarEnArchivo("caminos.txt");
            this->Close();
        }

        void btnAgregarEstacion_Click(Object^ sender, EventArgs^ e) {
            if (String::IsNullOrEmpty(txtNombreEstacion->Text)) {
                MessageBox::Show("Ingrese un nombre para la estación", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            modoAgregarEstacion = true;
            modoAgregarCamino = false;
            modoSeleccionRutaCorta = false;
            modoSeleccionBFS = false;
            modoSeleccionDFS = false;
            primerNodoCamino = -1;
            ActualizarEstado();
        }

        void btnAgregarCamino_Click(Object^ sender, EventArgs^ e) {
            if (graph->getSize() < 2) {
                MessageBox::Show("Se necesitan al menos 2 estaciones para crear un camino", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            if (String::IsNullOrEmpty(txtPesoCamino->Text)) {
                MessageBox::Show("Ingrese un peso para el camino", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            try {
                Convert::ToInt32(txtPesoCamino->Text);
            }
            catch (Exception^) {
                MessageBox::Show("El peso debe ser un número válido", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            modoAgregarCamino = true;
            modoAgregarEstacion = false;
            modoSeleccionRutaCorta = false;
            modoSeleccionBFS = false;
            modoSeleccionDFS = false;
            primerNodoCamino = -1;
            ActualizarEstado();
        }

        void btnLimpiarSeleccion_Click(Object^ sender, EventArgs^ e) {
            LimpiarSeleccion();
        }

        void btnMostrarMatriz_Click(Object^ sender, EventArgs^ e) {
            dgvMatriz->Rows->Clear();
            dgvMatriz->Columns->Clear();

            auto matriz = graph->getMatrix();
            auto nodos = graph->getNodes();
            int n = matriz.size();

            if (n == 0) {
                MessageBox::Show("No hay estaciones en el grafo", "Información",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
                return;
            }

            // 🔴 PROBLEMA: Estás agregando una columna extra vacía
            // dgvMatriz->Columns->Add("", ""); // ⚠️ ESTA LÍNEA SOBRA

            // ✅ SOLUCIÓN: Agregar solo los encabezados de columna con los nombres de nodos
            for (int i = 0; i < n; i++) {
                String^ nombreColumna = gcnew String(nodos[i].c_str());
                dgvMatriz->Columns->Add("col" + i.ToString(), nombreColumna);
            }

            // ✅ Agregar filas con los valores de la matriz
            for (int i = 0; i < n; i++) {
                array<String^>^ fila = gcnew array<String^>(n); // Solo n columnas, no n+1

                for (int j = 0; j < n; j++) {
                    fila[j] = (matriz[i][j] == 0) ? "-" : matriz[i][j].ToString();
                }
                dgvMatriz->Rows->Add(fila);
            }

            // ✅ Configurar encabezados de fila con los nombres de nodos
            dgvMatriz->RowHeadersVisible = true;
            for (int i = 0; i < n; i++) {
                dgvMatriz->Rows[i]->HeaderCell->Value = gcnew String(nodos[i].c_str());
            }

            dgvMatriz->AutoResizeColumns();
            dgvMatriz->AutoResizeRowHeadersWidth(DataGridViewRowHeadersWidthSizeMode::AutoSizeToAllHeaders);

            // ✅ Opcional: Mejorar el formato visual
            dgvMatriz->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
            dgvMatriz->ColumnHeadersDefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
        }

        void btnRutaMasCorta_Click(Object^ sender, EventArgs^ e) {
            if (graph->getSize() < 2) {
                MessageBox::Show("Se necesitan al menos 2 estaciones", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            // Activar modo de selección para ruta más corta
            modoSeleccionRutaCorta = true;
            modoAgregarEstacion = false;
            modoAgregarCamino = false;
            modoSeleccionBFS = false;
            modoSeleccionDFS = false;
            nodoInicioRuta = -1;
            nodoFinRuta = -1;
            shortestPath->clear();

            ActualizarEstado();
        }

        void btnRecorridoAnchura_Click(Object^ sender, EventArgs^ e) {
            if (graph->getSize() == 0) {
                MessageBox::Show("No hay estaciones en el grafo", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            // Activar modo de selección para BFS
            modoSeleccionBFS = true;
            modoAgregarEstacion = false;
            modoAgregarCamino = false;
            modoSeleccionRutaCorta = false;
            modoSeleccionDFS = false;
            nodoInicioRecorrido = -1;
            currentTraversal->clear();

            ActualizarEstado();
        }

        void btnRecorridoProfundidad_Click(Object^ sender, EventArgs^ e) {
            if (graph->getSize() == 0) {
                MessageBox::Show("No hay estaciones en el grafo", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            // Activar modo de selección para DFS
            modoSeleccionDFS = true;
            modoAgregarEstacion = false;
            modoAgregarCamino = false;
            modoSeleccionRutaCorta = false;
            modoSeleccionBFS = false;
            nodoInicioRecorrido = -1;
            currentTraversal->clear();

            ActualizarEstado();
        }

        void btnExpansionMinima_Click(Object^ sender, EventArgs^ e) {
            if (graph->getSize() < 2) {
                MessageBox::Show("Se necesitan al menos 2 estaciones", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            std::vector<std::pair<int, int>> expansion;
            graph->primMST(expansion);
            *mst = expansion;

            auto nodos = graph->getNodes();
            System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
            sb->Append("Expansión Mínima (Prim):\n");
            int pesoTotal = 0;
            for (size_t i = 0; i < expansion.size(); i++) {
                int u = expansion[i].first;
                int v = expansion[i].second;
                int peso = graph->getMatrix()[u][v];
                pesoTotal += peso;
                sb->Append(gcnew String(nodos[u].c_str()));
                sb->Append(" ↔ ");
                sb->Append(gcnew String(nodos[v].c_str()));
                sb->Append(" (peso: ");
                sb->Append(peso.ToString());
                sb->Append(")\n");
            }
            sb->Append("\nPeso total del MST: ");
            sb->Append(pesoTotal.ToString());

            MessageBox::Show(sb->ToString(), "Expansión Mínima",
                MessageBoxButtons::OK, MessageBoxIcon::Information);

            ActualizarEstado();
        }

        void pbMapa_Click(Object^ sender, EventArgs^ e) {
            MouseEventArgs^ mouseArgs = dynamic_cast<MouseEventArgs^>(e);
            if (mouseArgs == nullptr) return;

            int x = mouseArgs->X;
            int y = mouseArgs->Y;

            if (modoAgregarEstacion) {
                // Agregar nueva estación
                std::string nombre = msclr::interop::marshal_as<std::string>(txtNombreEstacion->Text);
                graph->addNodeWithPosition(nombre, x, y);

                MessageBox::Show("Estación agregada correctamente", "Éxito",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);

                modoAgregarEstacion = false;
                txtNombreEstacion->Clear();
                ActualizarEstado();
            }
            else if (modoAgregarCamino) {
                int nodoIndex = EncontrarNodoCercano(x, y);
                if (nodoIndex != -1) {
                    if (primerNodoCamino == -1) {
                        primerNodoCamino = nodoIndex;
                        ActualizarEstado();
                    }
                    else {
                        try {
                            int peso = Convert::ToInt32(txtPesoCamino->Text);
                            graph->addEdge(primerNodoCamino, nodoIndex, peso);

                            MessageBox::Show("Camino agregado correctamente", "Éxito",
                                MessageBoxButtons::OK, MessageBoxIcon::Information);
                        }
                        catch (Exception^) {
                            MessageBox::Show("El peso debe ser un número válido", "Error",
                                MessageBoxButtons::OK, MessageBoxIcon::Error);
                        }

                        modoAgregarCamino = false;
                        primerNodoCamino = -1;
                        ActualizarEstado();
                    }
                }
            }
            else if (modoSeleccionRutaCorta) {
                int nodoIndex = EncontrarNodoCercano(x, y);
                if (nodoIndex != -1) {
                    if (nodoInicioRuta == -1) {
                        nodoInicioRuta = nodoIndex;
                        ActualizarEstado();
                    }
                    else if (nodoFinRuta == -1) {
                        nodoFinRuta = nodoIndex;

                        // Ejecutar Dijkstra entre los nodos seleccionados
                        std::vector<int> ruta;
                        graph->dijkstraPath(nodoInicioRuta, nodoFinRuta, ruta);
                        *shortestPath = ruta;

                        auto nodos = graph->getNodes();
                        if (ruta.size() > 1) {
                            System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
                            sb->Append("Ruta más corta encontrada:\n");
                            int pesoTotal = 0;
                            for (size_t i = 0; i < ruta.size() - 1; i++) {
                                pesoTotal += graph->getMatrix()[ruta[i]][ruta[i + 1]];
                            }

                            for (size_t i = 0; i < ruta.size(); i++) {
                                sb->Append(gcnew String(nodos[ruta[i]].c_str()));
                                if (i < ruta.size() - 1) sb->Append(" → ");
                            }
                            sb->Append("\n\nPeso total: ");
                            sb->Append(pesoTotal.ToString());

                            MessageBox::Show(sb->ToString(), "Ruta Más Corta",
                                MessageBoxButtons::OK, MessageBoxIcon::Information);
                        }
                        else {
                            MessageBox::Show("No hay ruta entre las estaciones seleccionadas", "Información",
                                MessageBoxButtons::OK, MessageBoxIcon::Information);
                        }

                        modoSeleccionRutaCorta = false;
                        nodoInicioRuta = -1;
                        nodoFinRuta = -1;
                        ActualizarEstado();
                    }
                }
            }
            else if (modoSeleccionBFS) {
                int nodoIndex = EncontrarNodoCercano(x, y);
                if (nodoIndex != -1) {
                    nodoInicioRecorrido = nodoIndex;

                    // Ejecutar BFS desde el nodo seleccionado
                    std::vector<int> recorrido;
                    graph->bfs(nodoInicioRecorrido, recorrido);
                    *currentTraversal = recorrido;

                    auto nodos = graph->getNodes();
                    System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
                    sb->Append("Recorrido en Anchura (BFS) desde ");
                    sb->Append(gcnew String(nodos[nodoInicioRecorrido].c_str()));
                    sb->Append(":\n");

                    for (size_t i = 0; i < recorrido.size(); i++) {
                        sb->Append(gcnew String(nodos[recorrido[i]].c_str()));
                        if (i < recorrido.size() - 1) sb->Append(" → ");
                    }

                    MessageBox::Show(sb->ToString(), "Recorrido en Anchura",
                        MessageBoxButtons::OK, MessageBoxIcon::Information);

                    modoSeleccionBFS = false;
                    nodoInicioRecorrido = -1;
                    ActualizarEstado();
                }
            }
            else if (modoSeleccionDFS) {
                int nodoIndex = EncontrarNodoCercano(x, y);
                if (nodoIndex != -1) {
                    nodoInicioRecorrido = nodoIndex;

                    // Ejecutar DFS desde el nodo seleccionado
                    std::vector<int> recorrido;
                    graph->dfs(nodoInicioRecorrido, recorrido);
                    *currentTraversal = recorrido;

                    auto nodos = graph->getNodes();
                    System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
                    sb->Append("Recorrido en Profundidad (DFS) desde ");
                    sb->Append(gcnew String(nodos[nodoInicioRecorrido].c_str()));
                    sb->Append(":\n");

                    for (size_t i = 0; i < recorrido.size(); i++) {
                        sb->Append(gcnew String(nodos[recorrido[i]].c_str()));
                        if (i < recorrido.size() - 1) sb->Append(" → ");
                    }

                    MessageBox::Show(sb->ToString(), "Recorrido en Profundidad",
                        MessageBoxButtons::OK, MessageBoxIcon::Information);

                    modoSeleccionDFS = false;
                    nodoInicioRecorrido = -1;
                    ActualizarEstado();
                }
            }
        }

        void pbMapa_Paint(Object^ sender, PaintEventArgs^ e) {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

            auto nodos = graph->getNodes();
            auto matriz = graph->getMatrix();
            auto posiciones = graph->getNodePositions();

            // Dibujar aristas
            for (auto& pos1 : posiciones) {
                for (auto& pos2 : posiciones) {
                    int i = pos1.first;
                    int j = pos2.first;

                    if (i < j && matriz[i][j] > 0) {
                        Point p1(pos1.second.first, pos1.second.second);
                        Point p2(pos2.second.first, pos2.second.second);

                        // Verificar si es parte de la ruta más corta
                        bool esRutaCorta = false;
                        for (int k = 0; k < (int)shortestPath->size() - 1; k++) {
                            if ((i == (*shortestPath)[k] && j == (*shortestPath)[k + 1]) ||
                                (j == (*shortestPath)[k] && i == (*shortestPath)[k + 1])) {
                                esRutaCorta = true;
                                break;
                            }
                        }

                        // Verificar si es parte del MST
                        bool esMST = false;
                        for (auto& arista : *mst) {
                            if ((i == arista.first && j == arista.second) ||
                                (j == arista.first && i == arista.second)) {
                                esMST = true;
                                break;
                            }
                        }

                        Pen^ pen;
                        if (esRutaCorta) {
                            pen = gcnew Pen(Color::Red, 4);
                        }
                        else if (esMST) {
                            pen = gcnew Pen(Color::Green, 3);
                        }
                        else {
                            pen = gcnew Pen(Color::Gray, 2);
                        }

                        g->DrawLine(pen, p1, p2);

                        // Dibujar peso
                        if (matriz[i][j] > 0) {
                            Point medio((p1.X + p2.X) / 2, (p1.Y + p2.Y) / 2);
                            String^ peso = matriz[i][j].ToString();
                            SizeF size = g->MeasureString(peso, gcnew Drawing::Font("Arial", 8));

                            g->FillRectangle(Brushes::White,
                                medio.X - size.Width / 2 - 2, medio.Y - size.Height / 2 - 2,
                                size.Width + 4, size.Height + 4);
                            g->DrawRectangle(Pens::Black,
                                medio.X - size.Width / 2 - 2, medio.Y - size.Height / 2 - 2,
                                size.Width + 4, size.Height + 4);
                            g->DrawString(peso, gcnew Drawing::Font("Arial", 8), Brushes::Black,
                                medio.X - size.Width / 2, medio.Y - size.Height / 2);
                        }
                    }
                }
            }

            // Dibujar nodos
            for (auto& pos : posiciones) {
                int i = pos.first;
                Point centro(pos.second.first, pos.second.second);
                int radio = 20;

                // Verificar si el nodo está seleccionado o en recorrido
                bool enRecorrido = false;
                bool seleccionado = (i == primerNodoCamino || i == nodoInicioRuta ||
                    i == nodoFinRuta || i == nodoInicioRecorrido);

                for (int nodo : *currentTraversal) {
                    if (nodo == i) {
                        enRecorrido = true;
                        break;
                    }
                }

                Brush^ brushFondo;
                if (seleccionado) {
                    brushFondo = Brushes::Yellow;
                }
                else if (enRecorrido) {
                    brushFondo = Brushes::Orange;
                }
                else {
                    brushFondo = Brushes::LightBlue;
                }

                // Dibujar círculo del nodo
                g->FillEllipse(brushFondo, centro.X - radio, centro.Y - radio, radio * 2, radio * 2);
                g->DrawEllipse(Pens::DarkBlue, centro.X - radio, centro.Y - radio, radio * 2, radio * 2);

                // Dibujar número del nodo
                String^ texto = i.ToString();
                SizeF size = g->MeasureString(texto, gcnew Drawing::Font("Arial", 8, FontStyle::Bold));
                g->DrawString(texto, gcnew Drawing::Font("Arial", 8, FontStyle::Bold), Brushes::Black,
                    centro.X - size.Width / 2, centro.Y - size.Height / 2);

                // Dibujar nombre de la estación
                String^ nombre = gcnew String(nodos[i].c_str());
                SizeF nombreSize = g->MeasureString(nombre, gcnew Drawing::Font("Arial", 8));
                g->DrawString(nombre, gcnew Drawing::Font("Arial", 8), Brushes::DarkBlue,
                    centro.X - nombreSize.Width / 2, centro.Y + radio + 5);
            }

            // Dibujar instrucciones temporales
            if (modoAgregarEstacion || modoAgregarCamino || modoSeleccionRutaCorta ||
                modoSeleccionBFS || modoSeleccionDFS) {
                String^ instruccion = "";
                if (modoAgregarEstacion) {
                    instruccion = "Haga click en el mapa para agregar la estación";
                }
                else if (modoAgregarCamino) {
                    instruccion = "Seleccione " + (primerNodoCamino == -1 ? "primer" : "segundo") + " nodo";
                }
                else if (modoSeleccionRutaCorta) {
                    instruccion = "Seleccione " + (nodoInicioRuta == -1 ? "inicio" : "destino") + " para ruta más corta";
                }
                else if (modoSeleccionBFS) {
                    instruccion = "Seleccione nodo de INICIO para Recorrido en Anchura (BFS)";
                }
                else if (modoSeleccionDFS) {
                    instruccion = "Seleccione nodo de INICIO para Recorrido en Profundidad (DFS)";
                }

                g->DrawString(instruccion, gcnew Drawing::Font("Arial", 10, FontStyle::Bold),
                    Brushes::Red, 10, 10);
            }
        }
    };
}