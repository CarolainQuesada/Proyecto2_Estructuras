#pragma once

#include <fstream>
#include <string>

namespace ProyectoRutas {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;
    using namespace System::IO;

    public ref class FormReportes : public Form
    {
    public:
        FormReportes(void)
        {
            InitializeComponent();
            CargarReportes();
        }

    protected:
        ~FormReportes()
        {
            if (components)
                delete components;
        }

    private:
        TextBox^ txtReportes;
        Button^ btnCerrar;
        System::ComponentModel::Container^ components;

        void InitializeComponent(void)
        {
            this->Text = L"Reportes del Sistema";
            this->Size = System::Drawing::Size(800, 600);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::FromArgb(240, 245, 249);
            this->MaximizeBox = false;

            // TextBox para mostrar los reportes
            txtReportes = gcnew TextBox();
            txtReportes->Multiline = true;
            txtReportes->ScrollBars = ScrollBars::Vertical;
            txtReportes->Size = Drawing::Size(750, 450);
            txtReportes->Location = Point(20, 20);
            txtReportes->Font = gcnew Drawing::Font(L"Segoe UI", 10);
            txtReportes->ReadOnly = true;
            txtReportes->BackColor = Color::White;

            // Botón Cerrar
            btnCerrar = gcnew Button();
            btnCerrar->Text = L"Cerrar";
            btnCerrar->Size = Drawing::Size(100, 35);
            btnCerrar->Location = Point(350, 490);
            btnCerrar->Font = gcnew Drawing::Font(L"Segoe UI", 10);
            btnCerrar->BackColor = Color::FromArgb(44, 62, 80);
            btnCerrar->ForeColor = Color::White;
            btnCerrar->FlatStyle = FlatStyle::Flat;
            btnCerrar->Cursor = Cursors::Hand;
            btnCerrar->Click += gcnew EventHandler(this, &FormReportes::btnCerrar_Click);

            this->Controls->Add(txtReportes);
            this->Controls->Add(btnCerrar);
        }

        void CargarReportes()
        {
            String^ archivoReportes = "reportes.txt";

            try
            {
                if (File::Exists(archivoReportes))
                {
                    // Especificar la codificación correcta (UTF-8)
                    StreamReader^ reader = gcnew StreamReader(archivoReportes,
                        System::Text::Encoding::UTF8);
                    String^ contenido = reader->ReadToEnd();
                    reader->Close();

                    txtReportes->Text = contenido;
                }
                else
                {
                    txtReportes->Text = "No se encontró el archivo de reportes: " + archivoReportes;
                }
            }
            catch (Exception^ ex)
            {
                txtReportes->Text = "Error al leer el archivo de reportes: " + ex->Message;
            }
        }

        void btnCerrar_Click(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}