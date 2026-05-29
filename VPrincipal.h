#ifndef VPRINCIPAL_H
#define VPRINCIPAL_H
#include "wxfb_project.h"
#include <wx/calctrl.h>
#include "Sistema.h"
#include <wx/generic/calctrlg.h> 

class VPrincipal : public wxfbPrincipal {
	
private:

protected:
	
	
	Sistema *m_sistema;
	void ClickHistorialReserva( wxCommandEvent& event )  override;
	void ClickAnadirReserva( wxCommandEvent& event ) override;
	void ClickAnadirDepartamento( wxCommandEvent& event ) override;
	void ClickEliminarDepartamento( wxCommandEvent& event ) override;
	void ClickModificarDepartamento( wxCommandEvent& event ) override;
	
public:
	VPrincipal(Sistema *sistema);
	~VPrincipal();
};

#endif

