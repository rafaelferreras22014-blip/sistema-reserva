#ifndef VDEPARTAMENTO_H
#define VDEPARTAMENTO_H
#include "wxfb_project.h"
#include "Sistema.h"

class VDepartamento : public DialogDepartamento {
	
private:
	Sistema *m_sistema;
	Departamento *m_deptoEdicion; // Puntero al depto si estamos editando
	bool m_esModificacion;
protected:
	void ClickGuardarDepartamento( wxCommandEvent& event )  override;
	
public:
	VDepartamento(wxWindow *parent, Sistema *sistema, Departamento *depto = nullptr);
	~VDepartamento();
};

#endif

