///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "wxfb_project.h"

///////////////////////////////////////////////////////////////////////////

wxfbPrincipal::wxfbPrincipal( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );
	this->SetBackgroundColour( wxSystemSettings::GetColour( wxSYS_COLOUR_BTNFACE ) );

	wxBoxSizer* bSizer1;
	bSizer1 = new wxBoxSizer( wxVERTICAL );

	cb_ListaDepartamentos = new wxComboBox( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, NULL, 0 );
	cb_ListaDepartamentos->SetSelection( 1 );
	bSizer1->Add( cb_ListaDepartamentos, 0, wxALL|wxEXPAND, 5 );

	wxBoxSizer* bSizer6;
	bSizer6 = new wxBoxSizer( wxVERTICAL );

	m_calendario = new wxCalendarCtrl( this, wxID_ANY, wxDefaultDateTime, wxDefaultPosition, wxDefaultSize, wxCAL_SHOW_HOLIDAYS );
	bSizer6->Add( m_calendario, 1, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );


	bSizer1->Add( bSizer6, 1, wxEXPAND, 5 );


	this->SetSizer( bSizer1 );
	this->Layout();
	m_menubar1 = new wxMenuBar( 0 );
	m_reserva = new wxMenu();
	wxMenuItem* item_AnadirReserva;
	item_AnadirReserva = new wxMenuItem( m_reserva, wxID_ANY, wxString( wxT("Añadir") ) , wxEmptyString, wxITEM_NORMAL );
	m_reserva->Append( item_AnadirReserva );

	wxMenuItem* item_HistorialReserva;
	item_HistorialReserva = new wxMenuItem( m_reserva, wxID_ANY, wxString( wxT("Historial") ) , wxEmptyString, wxITEM_NORMAL );
	m_reserva->Append( item_HistorialReserva );

	m_menubar1->Append( m_reserva, wxT("Reserva") );

	m_departamento = new wxMenu();
	wxMenuItem* item_AnadirDepartamento;
	item_AnadirDepartamento = new wxMenuItem( m_departamento, wxID_ANY, wxString( wxT("Añadir") ) , wxEmptyString, wxITEM_NORMAL );
	m_departamento->Append( item_AnadirDepartamento );

	wxMenuItem* item_EliminarDepartamento;
	item_EliminarDepartamento = new wxMenuItem( m_departamento, wxID_ANY, wxString( wxT("Eliminar") ) , wxEmptyString, wxITEM_NORMAL );
	m_departamento->Append( item_EliminarDepartamento );

	wxMenuItem* item_ModificarDepartamento;
	item_ModificarDepartamento = new wxMenuItem( m_departamento, wxID_ANY, wxString( wxT("Modificar") ) , wxEmptyString, wxITEM_NORMAL );
	m_departamento->Append( item_ModificarDepartamento );

	m_menubar1->Append( m_departamento, wxT("Departamento") );

	this->SetMenuBar( m_menubar1 );


	this->Centre( wxBOTH );

	// Connect Events
	m_reserva->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( wxfbPrincipal::ClickAnadirReserva ), this, item_AnadirReserva->GetId());
	m_reserva->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( wxfbPrincipal::ClickHistorialReserva ), this, item_HistorialReserva->GetId());
	m_departamento->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( wxfbPrincipal::ClickAnadirDepartamento ), this, item_AnadirDepartamento->GetId());
	m_departamento->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( wxfbPrincipal::ClickEliminarDepartamento ), this, item_EliminarDepartamento->GetId());
	m_departamento->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( wxfbPrincipal::ClickModificarDepartamento ), this, item_ModificarDepartamento->GetId());
}

wxfbPrincipal::~wxfbPrincipal()
{
	// Disconnect Events

}

DialogDepartamento::DialogDepartamento( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer53;
	bSizer53 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer7;
	bSizer7 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText3 = new wxStaticText( this, wxID_ANY, wxT("Departamento :"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText3->Wrap( -1 );
	bSizer7->Add( m_staticText3, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	txt_NombreDepartamento = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer7->Add( txt_NombreDepartamento, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer53->Add( bSizer7, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer77;
	bSizer77 = new wxBoxSizer( wxHORIZONTAL );

	btn_AnadirDepartamento = new wxToggleButton( this, wxID_ANY, wxT("Añadir"), wxDefaultPosition, wxDefaultSize, 0 );
	btn_AnadirDepartamento->SetValue( true );
	bSizer77->Add( btn_AnadirDepartamento, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer53->Add( bSizer77, 1, wxALIGN_CENTER_HORIZONTAL, 5 );


	this->SetSizer( bSizer53 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	btn_AnadirDepartamento->Connect( wxEVT_COMMAND_TOGGLEBUTTON_CLICKED, wxCommandEventHandler( DialogDepartamento::ClickGuardarDepartamento ), NULL, this );
}

DialogDepartamento::~DialogDepartamento()
{
	// Disconnect Events
	btn_AnadirDepartamento->Disconnect( wxEVT_COMMAND_TOGGLEBUTTON_CLICKED, wxCommandEventHandler( DialogDepartamento::ClickGuardarDepartamento ), NULL, this );

}

DialogReserva::DialogReserva( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer13;
	bSizer13 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer7;
	bSizer7 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText3 = new wxStaticText( this, wxID_ANY, wxT("Nombre :"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText3->Wrap( -1 );
	bSizer7->Add( m_staticText3, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	txt_NombreReserva = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer7->Add( txt_NombreReserva, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer13->Add( bSizer7, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer71;
	bSizer71 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText31 = new wxStaticText( this, wxID_ANY, wxT("Apellido : "), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText31->Wrap( -1 );
	bSizer71->Add( m_staticText31, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	txt_ApellidoReserva = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer71->Add( txt_ApellidoReserva, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer13->Add( bSizer71, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer72;
	bSizer72 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText32 = new wxStaticText( this, wxID_ANY, wxT("Dni :"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText32->Wrap( -1 );
	bSizer72->Add( m_staticText32, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	txt_DniReserva = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	#ifdef __WXGTK__
	if ( !txt_DniReserva->HasFlag( wxTE_MULTILINE ) )
	{
	txt_DniReserva->SetMaxLength( 8 );
	}
	#else
	txt_DniReserva->SetMaxLength( 8 );
	#endif
	bSizer72->Add( txt_DniReserva, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer13->Add( bSizer72, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer73;
	bSizer73 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText33 = new wxStaticText( this, wxID_ANY, wxT("Telefono : "), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText33->Wrap( -1 );
	bSizer73->Add( m_staticText33, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	txt_TelefonoReserva = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	#ifdef __WXGTK__
	if ( !txt_TelefonoReserva->HasFlag( wxTE_MULTILINE ) )
	{
	txt_TelefonoReserva->SetMaxLength( 14 );
	}
	#else
	txt_TelefonoReserva->SetMaxLength( 14 );
	#endif
	bSizer73->Add( txt_TelefonoReserva, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer13->Add( bSizer73, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer74;
	bSizer74 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText34 = new wxStaticText( this, wxID_ANY, wxT("Email : "), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText34->Wrap( -1 );
	bSizer74->Add( m_staticText34, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	txt_EmailReserva = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer74->Add( txt_EmailReserva, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer13->Add( bSizer74, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer75;
	bSizer75 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText35 = new wxStaticText( this, wxID_ANY, wxT("Departamento : "), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText35->Wrap( -1 );
	bSizer75->Add( m_staticText35, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	cb_DepartamentoReserva = new wxComboBox( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, NULL, 0 );
	bSizer75->Add( cb_DepartamentoReserva, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer13->Add( bSizer75, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer741;
	bSizer741 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText341 = new wxStaticText( this, wxID_ANY, wxT("Ingreso :"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText341->Wrap( -1 );
	bSizer741->Add( m_staticText341, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	dP_FechaIngreso = new wxDatePickerCtrl( this, wxID_ANY, wxDefaultDateTime, wxDefaultPosition, wxDefaultSize, wxDP_DEFAULT );
	bSizer741->Add( dP_FechaIngreso, 1, wxALL, 5 );

	wxBoxSizer* bSizer742;
	bSizer742 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText342 = new wxStaticText( this, wxID_ANY, wxT("Salida :"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText342->Wrap( -1 );
	bSizer742->Add( m_staticText342, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	dP_FechaSalida = new wxDatePickerCtrl( this, wxID_ANY, wxDefaultDateTime, wxDefaultPosition, wxDefaultSize, wxDP_DEFAULT );
	bSizer742->Add( dP_FechaSalida, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer741->Add( bSizer742, 1, wxEXPAND, 5 );


	bSizer13->Add( bSizer741, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer76;
	bSizer76 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText36 = new wxStaticText( this, wxID_ANY, wxT("Precio :"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText36->Wrap( -1 );
	bSizer76->Add( m_staticText36, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	txt_PrecioReserva = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer76->Add( txt_PrecioReserva, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer13->Add( bSizer76, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer77;
	bSizer77 = new wxBoxSizer( wxHORIZONTAL );

	btn_AnadirReserva = new wxButton( this, wxID_ANY, wxT("Añadir"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer77->Add( btn_AnadirReserva, 0, wxALL|wxEXPAND, 5 );


	bSizer13->Add( bSizer77, 1, wxALIGN_CENTER_HORIZONTAL, 5 );


	this->SetSizer( bSizer13 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	btn_AnadirReserva->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( DialogReserva::ClickGuardarReserva ), NULL, this );
}

DialogReserva::~DialogReserva()
{
	// Disconnect Events
	btn_AnadirReserva->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( DialogReserva::ClickGuardarReserva ), NULL, this );

}

DialogHistorial::DialogHistorial( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer27;
	bSizer27 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer31;
	bSizer31 = new wxBoxSizer( wxHORIZONTAL );

	btn_Busqueda = new wxButton( this, wxID_ANY, wxT("Búsqueda"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer31->Add( btn_Busqueda, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	btn_EliminarReserva = new wxButton( this, wxID_ANY, wxT("Eliminar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer31->Add( btn_EliminarReserva, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	btn_ModificarReserva = new wxButton( this, wxID_ANY, wxT("Modificar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer31->Add( btn_ModificarReserva, 0, wxALL, 5 );


	bSizer27->Add( bSizer31, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer35;
	bSizer35 = new wxBoxSizer( wxVERTICAL );

	grid_Historial = new wxGrid( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	grid_Historial->CreateGrid( 5, 10 );
	grid_Historial->EnableEditing( false );
	grid_Historial->EnableGridLines( true );
	grid_Historial->SetGridLineColour( wxSystemSettings::GetColour( wxSYS_COLOUR_BTNTEXT ) );
	grid_Historial->EnableDragGridSize( false );
	grid_Historial->SetMargins( 0, 0 );

	// Columns
	grid_Historial->SetColSize( 0, 99 );
	grid_Historial->SetColSize( 1, 101 );
	grid_Historial->SetColSize( 2, 107 );
	grid_Historial->SetColSize( 3, 101 );
	grid_Historial->SetColSize( 4, 80 );
	grid_Historial->SetColSize( 5, 80 );
	grid_Historial->SetColSize( 6, 100 );
	grid_Historial->SetColSize( 7, 80 );
	grid_Historial->SetColSize( 8, 89 );
	grid_Historial->EnableDragColMove( false );
	grid_Historial->EnableDragColSize( true );
	grid_Historial->SetColLabelValue( 0, wxT("Nombre") );
	grid_Historial->SetColLabelValue( 1, wxT("Apellido") );
	grid_Historial->SetColLabelValue( 2, wxT("Dni") );
	grid_Historial->SetColLabelValue( 3, wxT("Teléfono") );
	grid_Historial->SetColLabelValue( 4, wxT("Ingreso") );
	grid_Historial->SetColLabelValue( 5, wxT("Salida") );
	grid_Historial->SetColLabelValue( 6, wxT("Departamento") );
	grid_Historial->SetColLabelValue( 7, wxT("Estado") );
	grid_Historial->SetColLabelValue( 8, wxT("Precio") );
	grid_Historial->SetColLabelValue( 9, wxT("ID Reserva") );
	grid_Historial->SetColLabelValue( 10, wxEmptyString );
	grid_Historial->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	grid_Historial->SetRowSize( 0, 21 );
	grid_Historial->SetRowSize( 1, 22 );
	grid_Historial->SetRowSize( 2, 21 );
	grid_Historial->SetRowSize( 3, 21 );
	grid_Historial->SetRowSize( 4, 21 );
	grid_Historial->AutoSizeRows();
	grid_Historial->EnableDragRowSize( true );
	grid_Historial->SetRowLabelSize( wxGRID_AUTOSIZE );
	grid_Historial->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	grid_Historial->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	bSizer35->Add( grid_Historial, 1, wxALL|wxEXPAND, 5 );


	bSizer27->Add( bSizer35, 1, wxEXPAND, 5 );


	this->SetSizer( bSizer27 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	btn_Busqueda->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( DialogHistorial::ClickBusquedaHistorial ), NULL, this );
	btn_EliminarReserva->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( DialogHistorial::ClickEliminarReserva ), NULL, this );
	btn_ModificarReserva->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( DialogHistorial::ClickModificarReserva ), NULL, this );
}

DialogHistorial::~DialogHistorial()
{
	// Disconnect Events
	btn_Busqueda->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( DialogHistorial::ClickBusquedaHistorial ), NULL, this );
	btn_EliminarReserva->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( DialogHistorial::ClickEliminarReserva ), NULL, this );
	btn_ModificarReserva->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( DialogHistorial::ClickModificarReserva ), NULL, this );

}

DialogBusqueda::DialogBusqueda( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer6;
	bSizer6 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer7;
	bSizer7 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText3 = new wxStaticText( this, wxID_ANY, wxT("Nombre :"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText3->Wrap( -1 );
	bSizer7->Add( m_staticText3, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	txt_NombreBusqueda = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer7->Add( txt_NombreBusqueda, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer6->Add( bSizer7, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer71;
	bSizer71 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText31 = new wxStaticText( this, wxID_ANY, wxT("Apellido : "), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText31->Wrap( -1 );
	bSizer71->Add( m_staticText31, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	txt_ApellidoBusqueda = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer71->Add( txt_ApellidoBusqueda, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer6->Add( bSizer71, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer72;
	bSizer72 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText32 = new wxStaticText( this, wxID_ANY, wxT("Dni :"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText32->Wrap( -1 );
	bSizer72->Add( m_staticText32, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	txt_DniBusqueda = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	#ifdef __WXGTK__
	if ( !txt_DniBusqueda->HasFlag( wxTE_MULTILINE ) )
	{
	txt_DniBusqueda->SetMaxLength( 8 );
	}
	#else
	txt_DniBusqueda->SetMaxLength( 8 );
	#endif
	bSizer72->Add( txt_DniBusqueda, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer6->Add( bSizer72, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer29;
	bSizer29 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText18 = new wxStaticText( this, wxID_ANY, wxT("Departamento : "), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText18->Wrap( -1 );
	bSizer29->Add( m_staticText18, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	cb_Departamento = new wxComboBox( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, NULL, 0 );
	bSizer29->Add( cb_Departamento, 1, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer6->Add( bSizer29, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer74;
	bSizer74 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText34 = new wxStaticText( this, wxID_ANY, wxT("Dia :"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText34->Wrap( -1 );
	bSizer74->Add( m_staticText34, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	spin_Dia = new wxSpinCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize( 40,22 ), wxSP_ARROW_KEYS, 1, 31, 1 );
	bSizer74->Add( spin_Dia, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_staticText15 = new wxStaticText( this, wxID_ANY, wxT("Mes :"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText15->Wrap( -1 );
	bSizer74->Add( m_staticText15, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	spin_Mes = new wxSpinCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize( 40,22 ), wxSP_ARROW_KEYS, 1, 12, 1 );
	bSizer74->Add( spin_Mes, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_staticText16 = new wxStaticText( this, wxID_ANY, wxT("Año :"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText16->Wrap( -1 );
	bSizer74->Add( m_staticText16, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	spin_Anio = new wxSpinCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize( 60,22 ), wxSP_ARROW_KEYS, 2026, 3100, 2026 );
	bSizer74->Add( spin_Anio, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer6->Add( bSizer74, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer75;
	bSizer75 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText181 = new wxStaticText( this, wxID_ANY, wxT("Estado : "), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText181->Wrap( -1 );
	bSizer75->Add( m_staticText181, 0, wxALL, 5 );

	chk_Completado = new wxCheckBox( this, wxID_ANY, wxT("Completado"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer75->Add( chk_Completado, 0, wxALL, 5 );

	chk_EnCurso = new wxCheckBox( this, wxID_ANY, wxT("En Curso"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer75->Add( chk_EnCurso, 0, wxALL, 5 );


	bSizer6->Add( bSizer75, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer281;
	bSizer281 = new wxBoxSizer( wxHORIZONTAL );

	chk_Cancelado = new wxCheckBox( this, wxID_ANY, wxT("Cancelado"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer281->Add( chk_Cancelado, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	chk_Pendiente = new wxCheckBox( this, wxID_ANY, wxT("Pendiente"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer281->Add( chk_Pendiente, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	btn_Limpiar = new wxButton( this, wxID_ANY, wxT("Limpiar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer281->Add( btn_Limpiar, 0, wxALL, 5 );


	bSizer6->Add( bSizer281, 0, wxALIGN_CENTER_HORIZONTAL, 5 );

	wxBoxSizer* bSizer27;
	bSizer27 = new wxBoxSizer( wxHORIZONTAL );

	btn_Filtrar = new wxButton( this, wxID_ANY, wxT("Aceptar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer27->Add( btn_Filtrar, 0, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer6->Add( bSizer27, 1, wxALIGN_CENTER_HORIZONTAL, 5 );


	this->SetSizer( bSizer6 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	btn_Limpiar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( DialogBusqueda::ClickLimpiarBusqueda ), NULL, this );
	btn_Filtrar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( DialogBusqueda::ClickFiltrarBusqueda ), NULL, this );
}

DialogBusqueda::~DialogBusqueda()
{
	// Disconnect Events
	btn_Limpiar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( DialogBusqueda::ClickLimpiarBusqueda ), NULL, this );
	btn_Filtrar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( DialogBusqueda::ClickFiltrarBusqueda ), NULL, this );

}
