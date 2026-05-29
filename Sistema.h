#ifndef SISTEMA_H
#define SISTEMA_H

#include <vector>
#include <string>
#include "Reserva.h"      
#include "Departamento.h"

class Sistema {
private:
	std::vector<Departamento> vectorDepartamentos;
	std::vector<Reserva> vectorReservas;
	
	// Contadores para generar IDs únicos automáticamente
	int contadorIdReserva;
	int contadorIdDepartamento;
	
public:
	Sistema(); 
	
	// Gestión de Archivos
	void guardarArchivo(); 
	void cargarArchivo();
	void actualizarEstadosAutomaticamente();
	
	// Gestión de Reservas
	bool anadirReserva(const Reserva& reserva); 
	bool eliminarReserva(int idReserva);
	bool modificarReserva(int idReserva, const Reserva& nuevosDatos);
	//FILTRO
	std::vector<Reserva> filtrarReservas(const std::string& nombre, 
										 const std::string& apellido, 
										 const std::string& dni, 
										 int dia, int mes, int anio,
										 const std::vector<EstadoReserva>& estados,
										 const std::string& departamento);
	
	// Gestión de Departamentos
	void anadirDepartamento(const Departamento& depto);
	bool eliminarDepartamento(int idDepto);
	bool modificarDepartamento(int idDepto, const Departamento& nuevosDatos);
	
	// Propiedades (Getters de las listas completas)
	// Devuelven referencia constante para no copiar todo el vector (eficiencia)
	const std::vector<Reserva>& getReservas() const;
	const std::vector<Departamento>& getDepartamentos() const;
	
	// Métodos auxiliares para obtener IDs únicos
	int obtenerSiguienteIdReserva();
	int obtenerSiguienteIdDepartamento();
};
#endif
