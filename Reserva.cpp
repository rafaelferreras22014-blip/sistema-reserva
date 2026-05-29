
#include "Reserva.h"
#include <string> 

//  Constructor por Defecto 
Reserva::Reserva() {
	this->idReserva = 0;
	this->nombre = "";
	this->apellido = "";
	this->dni = "";
	this->email = "";
	this->telefono = "";

	this->fechaIngreso = wxDateTime::Now(); 
	this->fechaSalida = wxDateTime::Now();
	
	this->precio = "0.00"; 
	this->estado = EstadoReserva::PENDIENTE;
}

// Constructor
Reserva::Reserva(int id, std::string nom, std::string ape, std::string dni, 
				 std::string email, std::string tel, Departamento depto, 
				 wxDateTime fIngreso, wxDateTime fSalida, std::string precio, EstadoReserva estado) {
	
	this->idReserva = id;
	this->nombre = nom;
	this->apellido = ape;
	this->dni = dni;
	this->email = email;
	this->telefono = tel;
	this->departamento = depto;
	
	this->fechaIngreso = fIngreso;
	this->fechaSalida = fSalida;
	
	this->precio = precio;
	this->estado = estado;
}
// --- Getters ---

int Reserva::getId() const {
	return this->idReserva;
}

std::string Reserva::getNombre() const {
	return this->nombre;
}

std::string Reserva::getApellido() const {
	return this->apellido;
}

std::string Reserva::getDni() const {
	return this->dni;
}

std::string Reserva::getEmail() const {
	return this->email;
}

std::string Reserva::getTelefono() const {
	return this->telefono;
}

Departamento Reserva::getDepartamento() const {
	return this->departamento;
}

wxDateTime Reserva::getfechaIngreso() const {
	return this->fechaIngreso;
}

wxDateTime Reserva::getfechaSalida() const {
	return this->fechaSalida;
}

EstadoReserva Reserva::getEstado() const {
	return this->estado;
}

std::string Reserva::getPrecio() const {
	return this->precio;
}

// --- Setters ---

void Reserva::setId(int id) {
	this->idReserva = id;
}

void Reserva::setNombre(const std::string& nuevoNombre) {
	this->nombre = nuevoNombre;
}

void Reserva::setApellido(const std::string& nuevoApellido) {
	this->apellido = nuevoApellido;
}

void Reserva::setDni(const std::string& nuevoDni) {
	this->dni = nuevoDni;
}

void Reserva::setEmail(const std::string& nuevoEmail) {
	this->email = nuevoEmail;
}

void Reserva::setTelefono(const std::string& nuevoTelefono) {
	this->telefono = nuevoTelefono;
}

void Reserva::setDepartamento(const Departamento& nuevoDepto) {
	this->departamento = nuevoDepto;
}

void Reserva::setFechaIngreso(const wxDateTime& nuevoFecha) {
	this->fechaIngreso = nuevoFecha;
}

void Reserva::setFechaSalida(const wxDateTime& nuevoFecha) {
	this->fechaSalida = nuevoFecha;
}

void Reserva::setEstado(EstadoReserva nuevoEstado) {
	this->estado = nuevoEstado;
}

void Reserva::setPrecio(const std::string& nuevoPrecio) {
	this->precio = nuevoPrecio;
}
