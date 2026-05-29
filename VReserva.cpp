#include "VReserva.h"
#include <wx/msgdlg.h>

VReserva::VReserva(wxWindow *parent, Sistema *sistema, Reserva* reserva) 
	: DialogReserva(parent), m_sistema(sistema), m_reservaEditar(reserva) 
{
	// 1. Cargar el ComboBox de Departamentos
	cb_DepartamentoReserva->Clear();
	const auto& lista = m_sistema->getDepartamentos(); 
	
	for (const auto& depto : lista) {
		cb_DepartamentoReserva->Append(depto.getNombre()); 
	}
	
	// 2. Comprobar si estamos EDITANDO o AÑADIENDO
	if (m_reservaEditar != nullptr) {
		// --- MODO MODIFICAR ---
		m_esModificacion = true;
		this->SetTitle("Modificar Reserva"); // Cambiar título
		btn_AnadirReserva->SetLabel("Guardar Cambios"); 
		
		// Rellenar los campos con los datos actuales
		txt_NombreReserva->SetValue(m_reservaEditar->getNombre());
		txt_ApellidoReserva->SetValue(m_reservaEditar->getApellido());
		txt_DniReserva->SetValue(m_reservaEditar->getDni());
		txt_TelefonoReserva->SetValue(m_reservaEditar->getTelefono());
		txt_EmailReserva->SetValue(m_reservaEditar->getEmail());
		txt_PrecioReserva->SetValue(m_reservaEditar->getPrecio());
		
		dP_FechaIngreso->SetValue(m_reservaEditar->getfechaIngreso());
		dP_FechaSalida->SetValue(m_reservaEditar->getfechaSalida());
		
		// Seleccionar el departamento correcto en el combo
		int idDeptoActual = m_reservaEditar->getDepartamento().getId();
		for (size_t i = 0; i < cb_DepartamentoReserva->GetCount(); ++i) {
			if (lista[i].getId() == idDeptoActual) {
				cb_DepartamentoReserva->SetSelection(i);
				break;
			}
		}
		
	} else {
		// --- MODO AÑADIR ---
		m_esModificacion = false;
		this->SetTitle("Añadir Reserva");
		btn_AnadirReserva->SetLabel("Añadir Reserva");
		
		if (cb_DepartamentoReserva->GetCount() > 0)
			cb_DepartamentoReserva->SetSelection(cb_DepartamentoReserva->GetCount() - 1); 
	}
}

VReserva::~VReserva() {
	
}void VReserva::ClickGuardarReserva( wxCommandEvent& event )  {
	// --- RECOLECCIÓN DE DATOS ---
	std::string nombre = txt_NombreReserva->GetValue().ToStdString();
	std::string apellido = txt_ApellidoReserva->GetValue().ToStdString();
	std::string dni = txt_DniReserva->GetValue().ToStdString();
	std::string telefono = txt_TelefonoReserva->GetValue().ToStdString();
	std::string email = txt_EmailReserva->GetValue().ToStdString();
	std::string precio = txt_PrecioReserva->GetValue().ToStdString();
	int seleccion = cb_DepartamentoReserva->GetSelection();
	
	// --- VALIDACIONES BÁSICAS ---
	if (seleccion == wxNOT_FOUND) {
		wxMessageBox("Por favor, seleccione un departamento.", "Atención"); return;
	}
	if (nombre.empty() || apellido.empty()) {
		wxMessageBox("Nombre y Apellido son obligatorios.", "Datos faltantes", wxOK | wxICON_ERROR); return; 
	}
	
	auto esSoloNumeros = [](const std::string& s) {
		return !s.empty() && std::all_of(s.begin(), s.end(), ::isdigit);
	};
	if (!esSoloNumeros(dni) || !esSoloNumeros(telefono) || !esSoloNumeros(precio)) {
		wxMessageBox("DNI, Teléfono y Precio deben ser numéricos.", "Error", wxOK | wxICON_ERROR); return;
	}
	
	// --- PREPARAR OBJETOS COMUNES ---
	std::vector<Departamento> lista = m_sistema->getDepartamentos(); 
	Departamento depto = lista[seleccion];
	
	wxDateTime fechaIngreso = dP_FechaIngreso->GetValue();
	wxDateTime fechaSalida = dP_FechaSalida->GetValue();
	fechaIngreso.ResetTime(); 
	fechaSalida.ResetTime();
	// --- VALIDACIÓN: INGRESO VS SALIDA ---
	if (fechaIngreso > fechaSalida) {
		wxMessageBox("La fecha de ingreso no puede ser mayor a la fecha de salida.", 
					 "Error en Fechas", 
					 wxOK | wxICON_ERROR);
		return; // Detenemos el guardado
	}
	
	// --- LÓGICA DE DECISIÓN (AQUÍ ESTÁ LA SOLUCIÓN) ---
	
	if (m_esModificacion) {
		// >>>> MODO MODIFICAR <<<<
		// Mantenemos el estado original y usamos ID 0 temporal (modificarReserva usa el ID original después)
		Reserva nuevosDatos(0, nombre, apellido, dni, email, telefono, depto, 
							fechaIngreso, fechaSalida, precio, m_reservaEditar->getEstado());
		
		// Llamada Clave: modificarReserva ignora el conflicto consigo misma gracias al ID
		if (m_sistema->modificarReserva(m_reservaEditar->getId(), nuevosDatos)) {
			wxMessageBox("Reserva modificada con éxito.");
			EndModal(wxID_OK);
		} else {
			wxMessageBox("No se pudo modificar. Verifique conflicto de fechas con OTRAS reservas.", "Error", wxOK | wxICON_ERROR);
		}
		
	} else {
		// >>>> MODO AÑADIR <<<<
		Reserva reserva (0, nombre, apellido, dni, email, telefono, depto, 
						 fechaIngreso, fechaSalida, precio, EstadoReserva::PENDIENTE);
		
		if(m_sistema->anadirReserva(reserva)) {
			wxMessageBox("La reserva se ha añadido con éxito!", "Atención");
			EndModal(wxID_OK);
		} else {
			wxMessageBox("No ha sido posible añadir la reserva. Fechas ocupadas.", "Error", wxOK | wxICON_ERROR);
		}
	}
}

