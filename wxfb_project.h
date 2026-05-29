///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#pragma once

#include <wx/artprov.h>
#include <wx/xrc/xmlres.h>
#include <wx/string.h>
#include <wx/combobox.h>
#include <wx/gdicmn.h>
#include <wx/font.h>
#include <wx/colour.h>
#include <wx/settings.h>
#include <wx/calctrl.h>
#include <wx/sizer.h>
#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/icon.h>
#include <wx/menu.h>
#include <wx/frame.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
#include <wx/tglbtn.h>
#include <wx/dialog.h>
#include <wx/datectrl.h>
#include <wx/dateevt.h>
#include <wx/button.h>
#include <wx/grid.h>
#include <wx/spinctrl.h>
#include <wx/checkbox.h>

///////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
/// Class wxfbPrincipal
///////////////////////////////////////////////////////////////////////////////
class wxfbPrincipal : public wxFrame
{
	private:

	protected:
		wxComboBox* cb_ListaDepartamentos;
		wxCalendarCtrl* m_calendario;
		wxMenuBar* m_menubar1;
		wxMenu* m_reserva;
		wxMenu* m_departamento;

		// Virtual event handlers, override them in your derived class
		virtual void ClickAnadirReserva( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickHistorialReserva( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickAnadirDepartamento( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickEliminarDepartamento( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickModificarDepartamento( wxCommandEvent& event ) { event.Skip(); }


	public:

		wxfbPrincipal( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Sistema"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 512,287 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~wxfbPrincipal();

};

///////////////////////////////////////////////////////////////////////////////
/// Class DialogDepartamento
///////////////////////////////////////////////////////////////////////////////
class DialogDepartamento : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText3;
		wxTextCtrl* txt_NombreDepartamento;
		wxToggleButton* btn_AnadirDepartamento;

		// Virtual event handlers, override them in your derived class
		virtual void ClickGuardarDepartamento( wxCommandEvent& event ) { event.Skip(); }


	public:

		DialogDepartamento( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Añadir Departamento"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 363,114 ), long style = wxDEFAULT_DIALOG_STYLE );

		~DialogDepartamento();

};

///////////////////////////////////////////////////////////////////////////////
/// Class DialogReserva
///////////////////////////////////////////////////////////////////////////////
class DialogReserva : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText3;
		wxTextCtrl* txt_NombreReserva;
		wxStaticText* m_staticText31;
		wxTextCtrl* txt_ApellidoReserva;
		wxStaticText* m_staticText32;
		wxTextCtrl* txt_DniReserva;
		wxStaticText* m_staticText33;
		wxTextCtrl* txt_TelefonoReserva;
		wxStaticText* m_staticText34;
		wxTextCtrl* txt_EmailReserva;
		wxStaticText* m_staticText35;
		wxComboBox* cb_DepartamentoReserva;
		wxStaticText* m_staticText341;
		wxDatePickerCtrl* dP_FechaIngreso;
		wxStaticText* m_staticText342;
		wxDatePickerCtrl* dP_FechaSalida;
		wxStaticText* m_staticText36;
		wxTextCtrl* txt_PrecioReserva;
		wxButton* btn_AnadirReserva;

		// Virtual event handlers, override them in your derived class
		virtual void ClickGuardarReserva( wxCommandEvent& event ) { event.Skip(); }


	public:

		DialogReserva( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Añadir Reserva"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 478,343 ), long style = wxDEFAULT_DIALOG_STYLE );

		~DialogReserva();

};

///////////////////////////////////////////////////////////////////////////////
/// Class DialogHistorial
///////////////////////////////////////////////////////////////////////////////
class DialogHistorial : public wxDialog
{
	private:

	protected:
		wxButton* btn_Busqueda;
		wxButton* btn_EliminarReserva;
		wxButton* btn_ModificarReserva;
		wxGrid* grid_Historial;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBusquedaHistorial( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickEliminarReserva( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickModificarReserva( wxCommandEvent& event ) { event.Skip(); }


	public:

		DialogHistorial( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Historial"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 953,299 ), long style = wxDEFAULT_DIALOG_STYLE );

		~DialogHistorial();

};

///////////////////////////////////////////////////////////////////////////////
/// Class DialogBusqueda
///////////////////////////////////////////////////////////////////////////////
class DialogBusqueda : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText3;
		wxTextCtrl* txt_NombreBusqueda;
		wxStaticText* m_staticText31;
		wxTextCtrl* txt_ApellidoBusqueda;
		wxStaticText* m_staticText32;
		wxTextCtrl* txt_DniBusqueda;
		wxStaticText* m_staticText18;
		wxComboBox* cb_Departamento;
		wxStaticText* m_staticText34;
		wxSpinCtrl* spin_Dia;
		wxStaticText* m_staticText15;
		wxSpinCtrl* spin_Mes;
		wxStaticText* m_staticText16;
		wxSpinCtrl* spin_Anio;
		wxStaticText* m_staticText181;
		wxCheckBox* chk_Completado;
		wxCheckBox* chk_EnCurso;
		wxCheckBox* chk_Cancelado;
		wxCheckBox* chk_Pendiente;
		wxButton* btn_Limpiar;
		wxButton* btn_Filtrar;

		// Virtual event handlers, override them in your derived class
		virtual void ClickLimpiarBusqueda( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickFiltrarBusqueda( wxCommandEvent& event ) { event.Skip(); }


	public:

		DialogBusqueda( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Busqueda"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 294,318 ), long style = wxDEFAULT_DIALOG_STYLE );

		~DialogBusqueda();

};

