#include "VBusqueda.h"

VBusqueda::VBusqueda(wxWindow *parent) : DialogBusqueda(parent) {
	
}
void VBusqueda::CargarDepartamentos(Sistema* sistema) {
	cb_Departamento->Clear();
	const auto& deptos = sistema->getDepartamentos();
	for(const auto& d : deptos) {
		cb_Departamento->Append(d.getNombre());
	}
}

// --- NUEVO: Setear valores previos ---
void VBusqueda::SetValoresPrevios(const std::string& nom, const std::string& ape, const std::string& dni,
								  int d, int m, int a, 
								  const std::vector<EstadoReserva>& estados,
								  const std::string& depto) 
{
	// Textos
	txt_NombreBusqueda->SetValue(nom);
	txt_ApellidoBusqueda->SetValue(ape);
	txt_DniBusqueda->SetValue(dni);
	
	// Fechas
	wxDateTime hoy = wxDateTime::Now();
	if (d == 0 && m == 0 && a == 0) {
		// Si venía vacío (0), mostramos hoy por defecto visualmente
		spin_Dia->SetValue(hoy.GetDay());
		spin_Mes->SetValue(hoy.GetMonth() + 1);
		spin_Anio->SetValue(hoy.GetYear());
	} else {
		spin_Dia->SetValue(d);
		spin_Mes->SetValue(m);
		spin_Anio->SetValue(a);
	}
	
	// Estados
	for(auto e : estados) {
		if(e == EstadoReserva::PENDIENTE) chk_Pendiente->SetValue(true);
		if(e == EstadoReserva::EN_CURSO) chk_EnCurso->SetValue(true);
		if(e == EstadoReserva::COMPLETADO) chk_Completado->SetValue(true);
		if(e == EstadoReserva::CANCELADO) chk_Cancelado->SetValue(true);
	}
	
	// Departamento
	if (!depto.empty()) {
		cb_Departamento->SetStringSelection(depto);
	}
}

VBusqueda::~VBusqueda() {
	
}

void VBusqueda::ClickFiltrarBusqueda( wxCommandEvent& event ) {
	// Solo cerramos con OK. La búsqueda real la hace quien llamó a la ventana.
	EndModal(wxID_OK);
}

void VBusqueda::ClickLimpiarBusqueda( wxCommandEvent& event ) {
	// 1. Limpiar Textos
	txt_NombreBusqueda->Clear();
	txt_ApellidoBusqueda->Clear();
	txt_DniBusqueda->Clear();
	cb_Departamento->SetSelection(wxNOT_FOUND); // Limpiar combo
	// 2. Resetear fecha a HOY (para que VHistorial sepa que es la default)
	wxDateTime hoy = wxDateTime::Now();
	spin_Dia->SetValue(hoy.GetDay());
	spin_Mes->SetValue(hoy.GetMonth() + 1);
	spin_Anio->SetValue(hoy.GetYear());
	
	// 3. Desmarcar Checkboxes
	chk_Pendiente->SetValue(false);
	chk_EnCurso->SetValue(false);
	chk_Completado->SetValue(false);
	chk_Cancelado->SetValue(false);
}

// --- Implementación de Getters ---

std::string VBusqueda::GetNombre() const { return txt_NombreBusqueda->GetValue().ToStdString(); }
std::string VBusqueda::GetApellido() const { return txt_ApellidoBusqueda->GetValue().ToStdString(); }
std::string VBusqueda::GetDni() const { return txt_DniBusqueda->GetValue().ToStdString(); }
std::string VBusqueda::GetDepartamento() const { return cb_Departamento->GetValue().ToStdString(); }

void VBusqueda::GetFecha(int &dia, int &mes, int &anio) const {
	dia = spin_Dia->GetValue();
	mes = spin_Mes->GetValue();
	anio = spin_Anio->GetValue();
}

std::vector<EstadoReserva> VBusqueda::GetEstadosSeleccionados() const {
	std::vector<EstadoReserva> lista;
	if (chk_Pendiente->GetValue()) lista.push_back(EstadoReserva::PENDIENTE);
	if (chk_EnCurso->GetValue())   lista.push_back(EstadoReserva::EN_CURSO);
	if (chk_Completado->GetValue()) lista.push_back(EstadoReserva::COMPLETADO);
	if (chk_Cancelado->GetValue())  lista.push_back(EstadoReserva::CANCELADO);
	return lista;
}


