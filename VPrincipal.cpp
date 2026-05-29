#include "VPrincipal.h"
#include "VReserva.h"
#include "VDepartamento.h"

#include "VHistorial.h"
#include <wx/datetime.h>
#include <wx/calctrl.h>
#include <wx/msgdlg.h>
#include "Sistema.h"
#include <wx/calctrl.h>          
#include <wx/generic/calctrlg.h> 

VPrincipal::VPrincipal(Sistema *sistema) : wxfbPrincipal(nullptr), m_sistema(sistema) 
{
	const std::vector<Departamento>& listaDeptos = m_sistema->getDepartamentos();
	cb_ListaDepartamentos->Clear();
	for (const auto& depto : listaDeptos) {
		cb_ListaDepartamentos->Append(depto.getNombre());
	}
	if (!listaDeptos.empty()) {
		cb_ListaDepartamentos->SetSelection(0);
	}
}


VPrincipal::~VPrincipal() {
	
}

void VPrincipal::ClickAnadirReserva(wxCommandEvent& event) {
	// Pasamos 'this' como padre y 'm_sistema' para que la ventana pueda operar
	VReserva win(this, m_sistema); 
	
	if (win.ShowModal() == wxID_OK) {
		// Aquí podrías refrescar alguna lista en la pantalla principal si fuera necesario
		wxMessageBox("Reserva añadida con éxito y guardada en el archivo.");
		
	}
}



void VPrincipal::ClickAnadirDepartamento(wxCommandEvent& event) {
	VDepartamento win(this, m_sistema); // Pasar el sistema
	
	if (win.ShowModal() == wxID_OK) {
		
		cb_ListaDepartamentos->Clear(); // Limpiar actual
		const auto& lista = m_sistema->getDepartamentos(); // Obtener datos
		
		for (const auto& depto : lista) {
			cb_ListaDepartamentos->Append(depto.getNombre()); // Cargar nombres
		}
		cb_ListaDepartamentos->SetSelection(cb_ListaDepartamentos->GetCount() - 1); 
		wxMessageBox("Departamento añadido con exito!", "  Añadir");
	}
	
}
void VPrincipal::ClickEliminarDepartamento(wxCommandEvent& event) {
	// 1. Obtener el índice seleccionado en el ComboBox
	int seleccion = cb_ListaDepartamentos->GetSelection();
	
	// Verificamos que haya algo seleccionado
	if (seleccion == wxNOT_FOUND) {
		wxMessageBox("Por favor, seleccione un departamento de la lista para eliminar.", "  Atención");
		return;
	}
	
	// 2. Obtener el objeto departamento correspondiente
	// Usamos el índice para buscarlo en el vector del sistema
	const std::vector<Departamento>& lista = m_sistema->getDepartamentos();
	Departamento deptoAEliminar = lista[seleccion];
	
	// 3. Mostrar mensaje de advertencia y confirmación
	wxMessageDialog dial(this, 
						 "¿Está seguro de que desea eliminar el departamento '" + deptoAEliminar.getNombre() + "'?\n"
						 "Esta acción no se puede deshacer.", 
						 "  Confirmar eliminación", 
						 wxYES_NO | wxNO_DEFAULT | wxICON_WARNING);
	
	if (dial.ShowModal() == wxID_YES) {
		// 4. Eliminar del sistema (esto actualiza el vector y el archivo .txt)
		if (m_sistema->eliminarDepartamento(deptoAEliminar.getId())) {
			cb_ListaDepartamentos->Clear(); // Limpiar actual
			const auto& lista = m_sistema->getDepartamentos(); // Obtener datos
			
			for (const auto& depto : lista) {
				cb_ListaDepartamentos->Append(depto.getNombre()); // Cargar nombres
			}
			cb_ListaDepartamentos->SetSelection(cb_ListaDepartamentos->GetCount() - 1); 
			wxMessageBox("Departamento eliminado con éxito.", "  Eliminar");
		} else {
			wxMessageBox("Error al intentar eliminar el departamento.", "  Error",wxICON_ERROR);
		}
	}
}
void VPrincipal::ClickModificarDepartamento(wxCommandEvent& event) {
	int seleccion = cb_ListaDepartamentos->GetSelection();
	
	if (seleccion == wxNOT_FOUND) {
		wxMessageBox("Por favor, seleccione un departamento para modificar.", "Atención");
		return;
	}
	
	// Obtenemos una referencia al departamento original
	// Necesitamos un puntero no-const para poder pasarlo (o trabajar con una copia)
	std::vector<Departamento> lista = m_sistema->getDepartamentos(); 
	Departamento depto = lista[seleccion];
	
	// Abrimos la ventana pasando el departamento seleccionado
	VDepartamento win(this, m_sistema, &depto);
	
	if (win.ShowModal() == wxID_OK) {
		cb_ListaDepartamentos->Clear();
		const auto& lista = m_sistema->getDepartamentos(); // Obtener datos
		
		for (const auto& depto : lista) {
			cb_ListaDepartamentos->Append(depto.getNombre()); // Cargar nombres
		}
		cb_ListaDepartamentos->SetSelection(cb_ListaDepartamentos->GetCount() - 1); 
		wxMessageBox("Departamento modificado correctamente."," Modificar");
	}
}


void VPrincipal::ClickHistorialReserva( wxCommandEvent& event )  {
	VHistorial win(this,m_sistema);
	win.ShowModal();
}

