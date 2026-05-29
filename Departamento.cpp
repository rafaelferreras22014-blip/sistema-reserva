#include "Departamento.h"

//Constructores

Departamento::Departamento() {
	this->idDepartamento = 0;
	this->nombre = "";
}

Departamento::Departamento(int id, std::string nombre) {
	this->idDepartamento = id;
	this->nombre = nombre;
}

//Getters

int Departamento::getId() const {
	return this->idDepartamento;
}

std::string Departamento::getNombre() const {
	return this->nombre;
}

//Setters

void Departamento::setNombre(const std::string& nuevoNombre) {
	this->nombre = nuevoNombre;
}

void Departamento::setId(int nuevoId) {
	this->idDepartamento = nuevoId;
}
