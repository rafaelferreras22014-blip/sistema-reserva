#include "VDepartamento.h"
#include <wx/msgdlg.h>

VDepartamento::VDepartamento(wxWindow *parent, Sistema *sistema, Departamento *depto) 
	: DialogDepartamento(parent), m_sistema(sistema), m_deptoEdicion(depto) {
	if (m_deptoEdicion) 
	{
		m_esModificacion = true;
		this->SetTitle("Modificar Departamento");
		// Cargamos el nombre actual en el cuadro de texto
		txt_NombreDepartamento->SetValue(m_deptoEdicion->getNombre()); 
	} else {
		m_esModificacion = false;
		this->SetTitle("Añadir Departamento");
	}
}

VDepartamento::~VDepartamento() {
	
}

void VDepartamento::ClickGuardarDepartamento( wxCommandEvent& event )  {
	// 1. Obtener el nombre del control de texto (ej: m_txtNombreDepto)
	std::string nombre = txt_NombreDepartamento->GetValue().ToStdString();
	
	if (nombre=="") {wxMessageBox("Por favor, elija un nommbre a su nuevo departamento.","  Error",wxICON_WARNING); return;}
	else{
		if (m_esModificacion) {
			
			if (nombre == m_deptoEdicion->getNombre()) {
				EndModal(wxID_CANCEL);
				return;
			}
			Departamento datosActualizados(m_deptoEdicion->getId(), nombre);
			if (m_sistema->modificarDepartamento(m_deptoEdicion->getId(), datosActualizados)) {
				EndModal(wxID_OK);
			}
		} else {
			
			Departamento nuevo(0, nombre);
			m_sistema->anadirDepartamento(nuevo);
			EndModal(wxID_OK);
		}
	} 
	
	
	
}

