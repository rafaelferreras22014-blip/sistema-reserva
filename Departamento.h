#ifndef DEPARTAMENTO_H
#define DEPARTAMENTO_H

#include <string>
#include <iostream>

class Departamento {
private:
	std::string nombre;
	int idDepartamento;
	
public:
	// Constructor
	Departamento(); // Constructor por defecto (necesario para vectores a veces)
	Departamento(int id, std::string nombre);
	
	// Getters
	int getId() const;
	std::string getNombre() const;
	
	// Setters
	void setNombre(const std::string& nuevoNombre);
	void setId(int nuevoId); // Generalmente el ID no se cambia, pero por si acaso.
};

#endif
