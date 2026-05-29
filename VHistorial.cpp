#include "VHistorial.h"
#include "VBusqueda.h"
#include <wx/msgdlg.h>
#include "VReserva.h"

VHistorial::VHistorial(wxWindow *parent, Sistema *sistema) : DialogHistorial(parent),  m_sistema(sistema) {
	CargarTodasLasReservas();
	// Cambia el modo de selección a filas completas
	grid_Historial->SetSelectionMode(wxGrid::wxGridSelectRows);
	//Desactivp la selección de múltiples filas (opcional, para mayor control)
	grid_Historial->SetSelectionMode(wxGrid::wxGridSelectRows); 
	//Evita que el usuario pueda arrastrar celdas para seleccionar áreas
	grid_Historial->EnableDragGridSize(false);
	grid_Historial->Connect(wxEVT_GRID_LABEL_LEFT_CLICK, wxGridEventHandler(VHistorial::OnGridLabelClick), NULL, this);
	m_lastNombre = ""; 
	m_lastApellido = ""; 
	m_lastDni = ""; 
	m_lastDepto = "";
	m_lastDia = 0; m_lastMes = 0; m_lastAnio = 0;
	m_lastEstados.clear();
	
}
void VHistorial::OnGridLabelClick(wxGridEvent& event) { //Controla que solo se seleccione filas y no columnas
	// Si GetCol() devuelve un valor distinto de -1, significa que hicieron clic en una columna
	if (event.GetCol() != -1) {
		// No hacemos nada o podemos mostrar un mensaje. 
		// Veto() evita que la grilla procese la selección de la columna.
		event.Veto(); 
	} else {
		// Si es una fila (GetRow() != -1), permitimos el comportamiento normal
		event.Skip();
	}
}
wxString VHistorial::EstadoToString(EstadoReserva estado) const{
	switch (estado) {
	case EstadoReserva::PENDIENTE:   return "Pendiente";
	case EstadoReserva::EN_CURSO:    return "En curso";
	case EstadoReserva::COMPLETADO:  return "Completado";
	case EstadoReserva::CANCELADO:   return "Cancelado";
	default:                         return "Desconocido";
	}
}
void VHistorial::CargarTodasLasReservas(){
	wxGrid *grid = grid_Historial;
	if (grid->GetNumberRows() > 0)
		grid->DeleteRows(0, grid->GetNumberRows());
	const std::vector<Reserva>& reservas = m_sistema->getReservas();
	for (const auto& res : reservas) {
		int fila = grid->GetNumberRows();
		grid->AppendRows(1);
		grid->SetCellValue(fila, 0, res.getNombre());
		grid->SetCellValue(fila, 1, res.getApellido());
		grid->SetCellValue(fila, 2, res.getDni());
		grid->SetCellValue(fila, 3, res.getTelefono());
		grid->SetCellValue(fila, 4, res.getfechaIngreso().Format("%d/%m/%Y"));
		grid->SetCellValue(fila, 5, res.getfechaSalida().Format("%d/%m/%Y"));
		grid->SetCellValue(fila, 6, res.getDepartamento().getNombre());
		grid->SetCellValue(fila, 7, EstadoToString(res.getEstado()));
		grid->SetCellValue(fila, 8, res.getPrecio());
		grid->SetCellValue(fila, 9, wxString::Format("%d", res.getId()));
	}
	grid->AutoSizeRows();
}






void VHistorial::MostrarReservas(const std::vector<Reserva>& reservas){
	wxGrid *grid = grid_Historial;
	if (grid->GetNumberRows() > 0)
		grid->DeleteRows(0, grid->GetNumberRows());
	for (const auto& res : reservas) {
		int fila = grid->GetNumberRows();
		grid->AppendRows(1);
		grid->SetCellValue(fila, 0, res.getNombre());
		grid->SetCellValue(fila, 1, res.getApellido());
		grid->SetCellValue(fila, 2, res.getDni());
		grid->SetCellValue(fila, 3, res.getTelefono());
		grid->SetCellValue(fila, 4, res.getfechaIngreso().Format("%d/%m/%Y"));
		grid->SetCellValue(fila, 5, res.getfechaSalida().Format("%d/%m/%Y"));
		grid->SetCellValue(fila, 6, res.getDepartamento().getNombre());
		grid->SetCellValue(fila, 7, EstadoToString(res.getEstado()));
		grid->SetCellValue(fila, 8, res.getPrecio());
		grid->SetCellValue(fila, 9, wxString::Format("%d", res.getId()));
	}// METODO DE FILTRACION
}
VHistorial::~VHistorial() {
	
}



void VHistorial::ClickBusquedaHistorial(wxCommandEvent& event) {
	VBusqueda win(this);
	
	// 1. Cargar Departamentos del Sistema en el Combo
	win.CargarDepartamentos(m_sistema);
	
	// 2. Inyectar los valores que recordamos de la última vez
	win.SetValoresPrevios(m_lastNombre, m_lastApellido, m_lastDni, 
						  m_lastDia, m_lastMes, m_lastAnio, 
						  m_lastEstados, m_lastDepto);
	
	if (win.ShowModal() == wxID_OK) {
		
		// 3. ACTUALIZAR NUESTRA MEMORIA con lo que eligió el usuario
		m_lastNombre = win.GetNombre();
		m_lastApellido = win.GetApellido();
		m_lastDni = win.GetDni();
		m_lastDepto = win.GetDepartamento();
		m_lastEstados = win.GetEstadosSeleccionados();
		
		int d, m, a;
		win.GetFecha(d, m, a);
		
		// Lógica de "Si es HOY y no toqué nada, busco todo"
		// OJO: Guardamos en memoria los ceros para la próxima vez saber que fue "búsqueda general"
		wxDateTime hoy = wxDateTime::Now();
		if (d == hoy.GetDay() && m == (hoy.GetMonth() + 1) && a == hoy.GetYear()) {
			// Verificación extra: Si el usuario apretó limpiar, queremos 0.
			// Si el usuario realmente quería buscar hoy, es un caso borde, 
			// pero mantenemos tu lógica anterior.
			m_lastDia = 0; m_lastMes = 0; m_lastAnio = 0;
		} else {
			m_lastDia = d; m_lastMes = m; m_lastAnio = a;
		}
		
		// 4. Filtrar usando las variables de memoria
		std::vector<Reserva> resultados = m_sistema->filtrarReservas(
																	 m_lastNombre, m_lastApellido, m_lastDni, 
																	 m_lastDia, m_lastMes, m_lastAnio, 
																	 m_lastEstados, m_lastDepto);
		
		MostrarReservas(resultados);
		
		if (resultados.empty()) {
			wxMessageBox("No se encontraron reservas con esos criterios.", "Búsqueda");
		}
	}
}

void VHistorial::ClickEliminarReserva( wxCommandEvent& event )  {// 1. Obtener la fila seleccionada en el grid_Historial
	int fila = grid_Historial->GetGridCursorRow();
	if (fila == wxNOT_FOUND || grid_Historial->GetNumberRows() == 0) {
		wxMessageBox("Por favor, seleccione una reserva de la lista para cancelar.", "Atención");
		return;
	}
	wxString idStr = grid_Historial->GetCellValue(fila, 9);
	int idReserva = wxAtoi(idStr); 
	wxMessageDialog dial(this, 
						 "¿Está seguro de que desea cancelar la reserva con ID: " + idStr + "?", 
						 "Confirmar Cancelación", 
						 wxYES_NO | wxNO_DEFAULT | wxICON_WARNING);
	if (dial.ShowModal() == wxID_YES) {
		
		if (m_sistema->eliminarReserva(idReserva)) {
			
			int columnaEstado = 7; 
			grid_Historial->SetCellValue(fila, columnaEstado, "Cancelado");
			
			// Forzar a la grilla a repintar la celda con el nuevo valor
			grid_Historial->ForceRefresh();
			
			wxMessageBox("La reserva ha sido cancelada exitosamente.", "Operación Exitosa");
		} else {
			wxMessageBox("No se puede cancelar una reserva que no esté 'PENDIENTE'.", 
						 "Error al cancelar reserva", 
						 wxOK | wxICON_ERROR);
		}
	}
}

void VHistorial::ClickModificarReserva( wxCommandEvent& event )  {
	// 1. Obtener fila seleccionada
	int fila = grid_Historial->GetGridCursorRow();
	
	if (fila == wxNOT_FOUND || grid_Historial->GetNumberRows() == 0) {
		wxMessageBox("Seleccione una reserva para modificar.", "Atención");
		return;
	}
	
	// 2. Obtener el ID de la reserva (Columna 9 oculta)
	wxString idStr = grid_Historial->GetCellValue(fila, 9);
	int idReserva = wxAtoi(idStr);
	
	// 3. Buscar el objeto Reserva real en el sistema
	// Como getReservas devuelve un vector const, necesitamos hacer un const_cast o buscar una forma de obtener el puntero.
	// Sin embargo, para la ventana VReserva solo necesitamos leer datos iniciales, 
	// pero al guardar VReserva construye un objeto nuevo y llama a modificarReserva.
	// Así que podemos buscar la reserva en el vector const y pasar una COPIA o dirección const_cast.
	
	const std::vector<Reserva>& lista = m_sistema->getReservas();
	Reserva* reservaEncontrada = nullptr;
	
	// Usamos const_cast porque VReserva espera un puntero no-const, 
	// aunque VReserva no debería modificarlo directamente, sino usar Sistema.
	for (const auto& r : lista) {
		if (r.getId() == idReserva) {
			reservaEncontrada = const_cast<Reserva*>(&r); 
			break;
		}
	}
	
	if (!reservaEncontrada) {
		wxMessageBox("Error: No se encontró la reserva en el sistema.");
		return;
	}
	
	// 4. Validar estado antes de abrir ventana (opcional, pero Sistema lo validará igual)
	if (reservaEncontrada->getEstado() == EstadoReserva::CANCELADO || 
		reservaEncontrada->getEstado() == EstadoReserva::COMPLETADO) {
		wxMessageBox("No se pueden modificar reservas completadas o canceladas.", "Error", wxICON_ERROR);
		return;
	}
	
	// 5. Abrir ventana VReserva en modo edición
	VReserva win(this, m_sistema, reservaEncontrada);
	
	if (win.ShowModal() == wxID_OK) {
		// 6. ACTUALIZAR SOLO LA FILA DE LA GRILLA
		// Como el sistema ya fue actualizado por VReserva, 'reservaEncontrada' ahora apunta a datos viejos 
		// (si el vector se realocó) o datos nuevos (si es el mismo puntero).
		// Lo más seguro es volver a buscar la reserva actualizada por ID para refrescar la grilla.
		
		const std::vector<Reserva>& listaActualizada = m_sistema->getReservas();
		Reserva reservaActualizada;
		for (const auto& r : listaActualizada) {
			if (r.getId() == idReserva) {
				reservaActualizada = r;
				break;
			}
		}
		
		// Setear valores en las columnas correspondientes
		grid_Historial->SetCellValue(fila, 0, reservaActualizada.getNombre());
		grid_Historial->SetCellValue(fila, 1, reservaActualizada.getApellido());
		grid_Historial->SetCellValue(fila, 2, reservaActualizada.getDni());
		grid_Historial->SetCellValue(fila, 3, reservaActualizada.getTelefono());
		grid_Historial->SetCellValue(fila, 4, reservaActualizada.getfechaIngreso().Format("%d/%m/%Y"));
		grid_Historial->SetCellValue(fila, 5, reservaActualizada.getfechaSalida().Format("%d/%m/%Y"));
		grid_Historial->SetCellValue(fila, 6, reservaActualizada.getDepartamento().getNombre());
		grid_Historial->SetCellValue(fila, 7, EstadoToString(reservaActualizada.getEstado()));
		grid_Historial->SetCellValue(fila, 8, reservaActualizada.getPrecio());
		// La columna 9 (ID) no cambia
		
		grid_Historial->ForceRefresh();
	}
}

