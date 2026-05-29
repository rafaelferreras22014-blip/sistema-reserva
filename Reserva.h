#ifndef RESERVA_H
#define RESERVA_H

#include <string>
#include "Departamento.h" 
#include <wx/datetime.h>
#include "Reserva.h"

// Enum para manejar los estados de forma ordenada
enum class EstadoReserva {
	PENDIENTE,
	EN_CURSO,
	COMPLETADO,
	CANCELADO
};

class Reserva {
private:
	int idReserva;
	std::string nombre;
	std::string apellido;
	std::string dni;
	std::string email;
	std::string telefono;
	
	Departamento departamento; // Objeto departamento 
	
	wxDateTime fechaIngreso; 
	wxDateTime fechaSalida;
	std::string precio;
	EstadoReserva estado;
	
public:
	// Constructor
	Reserva();
	Reserva(int id, std::string nom, std::string ape, std::string dni, 
			std::string email, std::string tel, Departamento depto, 
			wxDateTime fIngreso, wxDateTime fSalida, std::string precio, EstadoReserva estado);
	
	// Getters
	int getId() const;
	std::string getNombre() const;
	std::string getApellido() const;
	std::string getDni() const;
	std::string getEmail() const;
	std::string getTelefono() const;
	Departamento getDepartamento() const;
	wxDateTime getfechaIngreso() const;
	wxDateTime getfechaSalida() const;
	EstadoReserva getEstado() const;
	std::string getPrecio() const;
	
	// Setters
	void setId(int id);
	void setNombre(const std::string& nuevoNombre);
	void setApellido(const std::string& nuevoApellido);
	void setDni(const std::string& nuevoDni);
	void setEmail(const std::string& nuevoEmail);
	void setTelefono(const std::string& nuevoTelefono);
	void setDepartamento(const Departamento& nuevoDepto);
	void setFechaIngreso(const wxDateTime& nuevoFecha);
	void setFechaSalida(const wxDateTime& nuevoFecha);
	void setEstado(EstadoReserva nuevoEstado);
	void setPrecio(const std::string& nuevoPrecio);
	
};
#endif
