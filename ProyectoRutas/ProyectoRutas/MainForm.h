#pragma once
#include "FormularioUsuarios.h"
#include "FormularioRedTransporte.h"
#include "FormReportes.h"  // Necesitarás crear este nuevo formulario

namespace ProyectoRutas {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class MainForm : public Form
    {
    public:
        MainForm(void)
        {
            InitializeComponent();
            CentrarControles();
        }

    protected:
        ~MainForm()
        {
            if (components)
                delete components;
        }

    private:
        Button^ btnUsuarios;
        Button^ btnRedTransporte;
        Button^ btnReportes;  // Nuevo botón
        Button^ btnSalir;
        Label^ lblTitulo;
        Label^ lblSubtitulo;
        PictureBox^ pbLogo;
        Panel^ panelSuperior;
        Panel^ panelInferior;
        Label^ lblFooter;

        System::ComponentModel::Container^ components;

        void InitializeComponent(void)
        {
            this->Text = L"Sistema de Transporte La Mancha";
            this->Size = System::Drawing::Size(1270, 720);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::FromArgb(240, 245, 249);
            this->MaximizeBox = true;

            // Panel superior
            panelSuperior = gcnew Panel();
            panelSuperior->BackColor = Color::FromArgb(44, 62, 80);
            panelSuperior->Size = Drawing::Size(1270, 80);
            panelSuperior->Location = Point(0, 0);
            panelSuperior->Anchor = static_cast<AnchorStyles>(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right);

            lblTitulo = gcnew Label();
            lblTitulo->Text = L"SISTEMA DE TRANSPORTE LA MANCHA";
            lblTitulo->Font = gcnew Drawing::Font(L"Segoe UI", 24, FontStyle::Bold);
            lblTitulo->ForeColor = Color::White;
            lblTitulo->AutoSize = true;
            lblTitulo->TextAlign = ContentAlignment::MiddleCenter;

            // Logo
            pbLogo = gcnew PictureBox();
            pbLogo->Size = Drawing::Size(120, 120);
            pbLogo->BackColor = Color::Transparent;
            pbLogo->SizeMode = PictureBoxSizeMode::StretchImage;

            // Subtítulo
            lblSubtitulo = gcnew Label();
            lblSubtitulo->Text = L"Gestión Integral del Transporte Público";
            lblSubtitulo->Font = gcnew Drawing::Font(L"Segoe UI", 14, FontStyle::Regular);
            lblSubtitulo->ForeColor = Color::FromArgb(52, 73, 94);
            lblSubtitulo->AutoSize = true;
            lblSubtitulo->TextAlign = ContentAlignment::MiddleCenter;

            // Botón Usuarios
            btnUsuarios = gcnew Button();
            btnUsuarios->Text = L"👥 GESTIÓN DE USUARIOS";
            btnUsuarios->Size = Drawing::Size(300, 60);
            btnUsuarios->Font = gcnew Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
            btnUsuarios->BackColor = Color::FromArgb(41, 128, 185);
            btnUsuarios->ForeColor = Color::White;
            btnUsuarios->FlatStyle = FlatStyle::Flat;
            btnUsuarios->FlatAppearance->BorderSize = 0;
            btnUsuarios->Cursor = Cursors::Hand;
            btnUsuarios->Click += gcnew EventHandler(this, &MainForm::btnUsuarios_Click);

            // Botón Red de Transporte
            btnRedTransporte = gcnew Button();
            btnRedTransporte->Text = L"🚌 RED DE TRANSPORTE";
            btnRedTransporte->Size = Drawing::Size(300, 60);
            btnRedTransporte->Font = gcnew Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
            btnRedTransporte->BackColor = Color::FromArgb(39, 174, 96);
            btnRedTransporte->ForeColor = Color::White;
            btnRedTransporte->FlatStyle = FlatStyle::Flat;
            btnRedTransporte->FlatAppearance->BorderSize = 0;
            btnRedTransporte->Cursor = Cursors::Hand;
            btnRedTransporte->Click += gcnew EventHandler(this, &MainForm::btnRedTransporte_Click);

            // Botón Reportes (NUEVO)
            btnReportes = gcnew Button();
            btnReportes->Text = L"📊 REPORTES DEL SISTEMA";
            btnReportes->Size = Drawing::Size(300, 60);
            btnReportes->Font = gcnew Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
            btnReportes->BackColor = Color::FromArgb(155, 89, 182);  // Color púrpura
            btnReportes->ForeColor = Color::White;
            btnReportes->FlatStyle = FlatStyle::Flat;
            btnReportes->FlatAppearance->BorderSize = 0;
            btnReportes->Cursor = Cursors::Hand;
            btnReportes->Click += gcnew EventHandler(this, &MainForm::btnReportes_Click);

            // Botón Salir
            btnSalir = gcnew Button();
            btnSalir->Text = L"❌ SALIR DEL SISTEMA";
            btnSalir->Size = Drawing::Size(300, 50);
            btnSalir->Font = gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Regular);
            btnSalir->BackColor = Color::FromArgb(231, 76, 60);
            btnSalir->ForeColor = Color::White;
            btnSalir->FlatStyle = FlatStyle::Flat;
            btnSalir->FlatAppearance->BorderSize = 0;
            btnSalir->Cursor = Cursors::Hand;
            btnSalir->Click += gcnew EventHandler(this, &MainForm::btnSalir_Click);

            // Panel inferior
            panelInferior = gcnew Panel();
            panelInferior->BackColor = Color::FromArgb(44, 62, 80);
            panelInferior->Size = Drawing::Size(1270, 40);
            panelInferior->Location = Point(0, 680);
            panelInferior->Anchor = static_cast<AnchorStyles>(AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right);

            lblFooter = gcnew Label();
            lblFooter->Text = L"© 2025 Universidad Nacional - Sede Regional Brunca | Curso: Estructura de Datos";
            lblFooter->Font = gcnew Drawing::Font(L"Segoe UI", 9, FontStyle::Regular);
            lblFooter->ForeColor = Color::White;
            lblFooter->AutoSize = true;
            lblFooter->TextAlign = ContentAlignment::MiddleCenter;

            panelSuperior->Controls->Add(lblTitulo);
            panelInferior->Controls->Add(lblFooter);

            // Agregar controles al formulario
            this->Controls->Add(panelSuperior);
            this->Controls->Add(pbLogo);
            this->Controls->Add(lblSubtitulo);
            this->Controls->Add(btnUsuarios);
            this->Controls->Add(btnRedTransporte);
            this->Controls->Add(btnReportes);  // Agregar el nuevo botón
            this->Controls->Add(btnSalir);
            this->Controls->Add(panelInferior);

            // Manejar el evento de redimensionamiento
            this->Resize += gcnew EventHandler(this, &MainForm::MainForm_Resize);
        }

        void CentrarControles()
        {
            int formWidth = this->ClientSize.Width;
            int formHeight = this->ClientSize.Height;

            // Centrar título en panel superior
            lblTitulo->Location = Point((panelSuperior->Width - lblTitulo->Width) / 2, 20);

            // Centrar logo
            pbLogo->Location = Point((formWidth - pbLogo->Width) / 2, 120);

            // Centrar subtítulo
            lblSubtitulo->Location = Point((formWidth - lblSubtitulo->Width) / 2, 260);

            // Centrar botones
            int buttonX = (formWidth - btnUsuarios->Width) / 2;
            btnUsuarios->Location = Point(buttonX, 320);
            btnRedTransporte->Location = Point(buttonX, 400);
            btnReportes->Location = Point(buttonX, 480);   // Nueva posición
            btnSalir->Location = Point(buttonX, 560);      // Ajustar posición del botón salir

            // Centrar footer en panel inferior
            lblFooter->Location = Point((panelInferior->Width - lblFooter->Width) / 2, 12);
        }

        // EVENTOS
    private:
        void btnUsuarios_Click(Object^ sender, EventArgs^ e)
        {
            FormularioUsuarios^ formulario = gcnew FormularioUsuarios();
            formulario->ShowDialog();
        }

        void btnRedTransporte_Click(Object^ sender, EventArgs^ e)
        {
            FormularioRedTransporte^ formulario = gcnew FormularioRedTransporte();
            formulario->ShowDialog();
        }

        void btnReportes_Click(Object^ sender, EventArgs^ e)
        {
            // Crear y mostrar el formulario de reportes
            FormReportes^ formularioReportes = gcnew FormReportes();
            formularioReportes->ShowDialog();
        }

        void btnSalir_Click(Object^ sender, EventArgs^ e)
        {
            Application::Exit();
        }

        void MainForm_Resize(Object^ sender, EventArgs^ e)
        {
            CentrarControles();
        }
    };
}