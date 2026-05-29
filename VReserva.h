#ifndef VRESERVA_H
#define VRESERVA_H
#include "wxfb_project.h"
#include "Sistema.h"

class VReserva : public DialogReserva {
	
private:
	Sistema *m_sistema;
	Reserva *m_reservaEditar; 
	bool m_esModificacion;    
protected:
	void ClickGuardarReserva( wxCommandEvent& event )  override;
	
public:
	VReserva(wxWindow *parent, Sistema *sistema, Reserva* reserva = nullptr);
	~VReserva();
};

#endif

