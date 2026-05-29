#ifndef VBUSQUEDA_H
#define VBUSQUEDA_H
#include "wxfb_project.h"
#include <vector>
#include "Sistema.h"


class VBusqueda : public DialogBusqueda {
	
private:
	
protected:
	void ClickFiltrarBusqueda( wxCommandEvent& event )  override;
	void ClickLimpiarBusqueda( wxCommandEvent& event )  override;
	
public:
	VBusqueda(wxWindow *parent=NULL);
	
	// Método para cargar los departamentos en el combo
	void CargarDepartamentos(Sistema* sistema);
	
	// Método para "recordar" los valores anteriores
	void SetValoresPrevios(const std::string& nom, const std::string& ape, const std::string& dni,
						   int d, int m, int a, 
						   const std::vector<EstadoReserva>& estados,
						   const std::string& depto);
	
	// Getters (Agregamos el de Departamento)
	std::string GetNombre() const;
	std::string GetApellido() const;
	std::string GetDni() const;
	void GetFecha(int &dia, int &mes, int &anio) const;
	std::vector<EstadoReserva> GetEstadosSeleccionados() const;
	std::string GetDepartamento() const; // NUEVO
	
	~VBusqueda();
};

#endif

