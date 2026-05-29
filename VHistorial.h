#ifndef VHISTORIAL_H
#define VHISTORIAL_H
#include "wxfb_project.h"
#include "Sistema.h"

class VHistorial : public DialogHistorial {
	
private:
	Sistema *m_sistema;
	wxString EstadoToString(EstadoReserva estado) const;
	// --- VARIABLES PARA RECORDAR FILTROS ---
	std::string m_lastNombre;
	std::string m_lastApellido;
	std::string m_lastDni;
	std::string m_lastDepto;
	int m_lastDia, m_lastMes, m_lastAnio;
	std::vector<EstadoReserva> m_lastEstados;
protected:
	void OnGridLabelClick(wxGridEvent& event);
	void ClickEliminarReserva( wxCommandEvent& event )  override;
	void ClickModificarReserva( wxCommandEvent& event )  override;
	void ClickBusquedaHistorial( wxCommandEvent& event ) override;
public:
	VHistorial(wxWindow *parent, Sistema *sistema);
	
	void CargarTodasLasReservas();
	void MostrarReservas(const std::vector<Reserva>& reservas);
	~VHistorial();
};

#endif

