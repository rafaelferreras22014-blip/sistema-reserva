#include "Sistema.h"
#include <fstream>
#include <sstream>
#include <algorithm> // Para std::remove_if y std::max
#include <wx/string.h> // Necesario para manejo de strings de wx

// Nombres de los archivos de base de datos (texto plano)
const std::string ARCHIVO_RESERVAS = "reservas_db.txt";
const std::string ARCHIVO_DEPTOS = "departamentos_db.txt";

// --- Constructor ---
Sistema::Sistema() {
	this->contadorIdReserva = 1;
	this->contadorIdDepartamento = 1;
	
	// Cargar datos apenas se crea el sistema
	cargarArchivo();
	actualizarEstadosAutomaticamente();
}
void Sistema::actualizarEstadosAutomaticamente() {
	wxDateTime hoy = wxDateTime::Now();
	hoy.ResetTime(); // Importante: Ponemos la hora a 00:00:00 para comparar solo fechas
	
	bool huboCambios = false;
	
	for (auto& r : vectorReservas) {
		// REGLA DE SEGURIDAD:
		// Si una reserva está CANCELADA, no la tocamos automáticamente.
		// Solo actualizamos las que estén activas (Pendiente, En Curso o Completado que quizás quedaron mal).
		if (r.getEstado() == EstadoReserva::CANCELADO) {
			continue;
		}
		
		// Obtenemos fechas normalizadas (sin hora)
		wxDateTime inicio = r.getfechaIngreso(); 
		inicio.ResetTime();
		
		wxDateTime fin = r.getfechaSalida();     
		fin.ResetTime();
		
		EstadoReserva nuevoEstado = r.getEstado();
		
		// --- LÓGICA DE ESTADOS SEGÚN FECHA ---
		
		if (hoy > fin) {
			// Si la fecha actual YA PASÓ la fecha de salida -> COMPLETADO
			nuevoEstado = EstadoReserva::COMPLETADO;
			
		} else if (hoy >= inicio && hoy <= fin) {
			// Si la fecha actual está DENTRO del rango (inclusive) -> EN CURSO
			nuevoEstado = EstadoReserva::EN_CURSO;
			
		} else if (hoy < inicio) {
			// Si la fecha actual es ANTERIOR al ingreso -> PENDIENTE
			nuevoEstado = EstadoReserva::PENDIENTE;
		}
		
		// Aplicar cambio solo si es diferente (para optimizar)
		if (r.getEstado() != nuevoEstado) {
			r.setEstado(nuevoEstado);
			huboCambios = true;
		}
	}
	
	// Si hubo alguna modificación automática, guardamos en el archivo para persistir el cambio
	if (huboCambios) {
		guardarArchivo();
	}
}
// --- Gestión de Archivos ---

void Sistema::guardarArchivo() {
	// 1. GUARDAR DEPARTAMENTOS
	std::ofstream archivoDeptos(ARCHIVO_DEPTOS);
	if (archivoDeptos.is_open()) {
		for (const auto& d : vectorDepartamentos) {
			archivoDeptos << d.getId() << "," << d.getNombre() << "\n";
		}
		archivoDeptos.close();
	}
	
	// 2. GUARDAR RESERVAS (Tu código existente para reservas)
	std::ofstream archivoReservas(ARCHIVO_RESERVAS);
	if (archivoReservas.is_open()) {
		for (const auto& r : vectorReservas) {
			std::string fIngreso = r.getfechaIngreso().FormatISODate().ToStdString();
			std::string fSalida = r.getfechaSalida().FormatISODate().ToStdString();
			int estadoInt = static_cast<int>(r.getEstado());
			
			archivoReservas << r.getId() << ","
				<< r.getNombre() << ","
				<< r.getApellido() << ","
				<< r.getDni() << ","
				<< r.getEmail() << ","
				<< r.getTelefono() << ","
				<< r.getDepartamento().getId() << ","
				<< r.getDepartamento().getNombre() << ","
				<< fIngreso << ","
				<< fSalida << ","
				<< r.getPrecio() << ","
				<< estadoInt << "\n";
		}
		archivoReservas.close();
	}
}
void Sistema::cargarArchivo() {
	vectorDepartamentos.clear();
	vectorReservas.clear();
	
	// 1. CARGAR DEPARTAMENTOS
	std::ifstream archivoDeptos(ARCHIVO_DEPTOS);
	std::string linea;
	int maxIdDepto = 0;
	
	if (archivoDeptos.is_open()) {
		while (std::getline(archivoDeptos, linea)) {
			std::stringstream ss(linea);
			std::string segmento;
			std::vector<std::string> datos;
			while (std::getline(ss, segmento, ',')) datos.push_back(segmento);
			
			if (datos.size() >= 2) {
				int id = std::stoi(datos[0]);
				std::string nombre = datos[1];
				vectorDepartamentos.push_back(Departamento(id, nombre));
				if(id > maxIdDepto) maxIdDepto = id;
			}
		}
		archivoDeptos.close();
	}
	contadorIdDepartamento = maxIdDepto + 1;
	
	// 2. CARGAR RESERVAS (Tu código existente para cargar reservas)
	std::ifstream archivoReservas(ARCHIVO_RESERVAS);
	int maxIdReserva = 0;
	
	if (archivoReservas.is_open()) {
		while (std::getline(archivoReservas, linea)) {
			std::stringstream ss(linea);
			std::string segmento;
			std::vector<std::string> datos;
			while (std::getline(ss, segmento, ',')) datos.push_back(segmento);
			
			if (datos.size() >= 12) {
				// ... (Tu lógica de parsing de reservas se mantiene igual) ...
				// Por brevedad copio lo esencial para que compile si lo pegas completo
				int id = std::stoi(datos[0]);
				Departamento depto(std::stoi(datos[6]), datos[7]);
				wxDateTime fIngreso, fSalida;
				fIngreso.ParseISODate(datos[8]);
				fSalida.ParseISODate(datos[9]);
				EstadoReserva estado = static_cast<EstadoReserva>(std::stoi(datos[11]));
				
				Reserva r(id, datos[1], datos[2], datos[3], datos[4], datos[5], 
						  depto, fIngreso, fSalida, "0.0", estado);
				r.setPrecio(datos[10]);
				
				vectorReservas.push_back(r);
				if(id > maxIdReserva) maxIdReserva = id;
			}
		}
		archivoReservas.close();
	}
	contadorIdReserva = maxIdReserva + 1;
}

std::vector<Reserva> Sistema::filtrarReservas(const std::string& nombre, 
											 const std::string& apellido, 
											 const std::string& dni, 
											 int dia, int mes, int anio,
											 const std::vector<EstadoReserva>& estados,
											const std::string& departamento) {
	std::vector<Reserva> resultado;
	
	for (const auto& r : vectorReservas) {
		bool coincide = true;
		
		// 1. Filtros de Texto (Busqueda simple de subcadena)
		if (!nombre.empty()) {
			if (r.getNombre().find(nombre) == std::string::npos) coincide = false;
		}
		if (coincide && !apellido.empty()) {
			if (r.getApellido().find(apellido) == std::string::npos) coincide = false;
		}
		if (coincide && !dni.empty()) {
			// Buscamos si el DNI empieza con lo escrito (más intuitivo)
			if (r.getDni().find(dni) != 0) coincide = false;
		}
		if (coincide && !departamento.empty()) {
			// Si el nombre del depto no coincide, fuera.
			if (r.getDepartamento().getNombre() != departamento) {
				coincide = false;
			}
		}
		// 2. Filtro de Fecha (Lógica de Intervalo y Parcial)
		if (coincide) {
			// Normalizamos las fechas de la reserva (sin horas)
			wxDateTime ing = r.getfechaIngreso(); ing.ResetTime();
			wxDateTime sal = r.getfechaSalida();  sal.ResetTime();
			
			// CASO A: Fecha Completa (Día, Mes, Año) -> LÓGICA DE INTERVALO
			if (dia > 0 && mes > 0 && anio > 0) {
				wxDateTime fechaBuscada(dia, static_cast<wxDateTime::Month>(mes - 1), anio);
				fechaBuscada.ResetTime();
				
				// ¿La fecha buscada está DENTRO de la reserva?
				// Ingreso <= FechaBuscada <= Salida
				if (fechaBuscada < ing || fechaBuscada > sal) {
					coincide = false;
				}
			}
			// CASO B: Solo Mes y Año (Ignoramos el día)
			else if (mes > 0 && anio > 0) {
				// Coincide si el ingreso o la salida ocurren en ese mes/año
				bool enIngreso = (ing.GetYear() == anio && (ing.GetMonth() + 1) == mes);
				bool enSalida  = (sal.GetYear() == anio && (sal.GetMonth() + 1) == mes);
				
				// O si la reserva abarca todo el mes (empieza antes y termina después)
				wxDateTime inicioMes(1, static_cast<wxDateTime::Month>(mes - 1), anio);
				wxDateTime finMes = inicioMes; 
				finMes.SetToLastMonthDay();
				bool abarca = (ing < inicioMes && sal > finMes);
				
				if (!enIngreso && !enSalida && !abarca) coincide = false;
			}
			// CASO C: Solo Año
			else if (anio > 0) {
				if (ing.GetYear() != anio && sal.GetYear() != anio) {
					// Si ni empieza ni termina en ese año (y no lo abarca completo), fuera.
					if (!(ing.GetYear() < anio && sal.GetYear() > anio)) coincide = false;
				}
			}
		}
		
		// 3. Filtro de Estados (Checkbox)
		if (coincide && !estados.empty()) {
			bool estadoEncontrado = false;
			for (const auto& est : estados) {
				if (r.getEstado() == est) {
					estadoEncontrado = true;
					break;
				}
			}
			if (!estadoEncontrado) coincide = false;
		}
		
		if (coincide) {
			resultado.push_back(r);
		}
	}
	return resultado;
}

// --- Métodos Auxiliares para IDs ---

int Sistema::obtenerSiguienteIdReserva() {
	return contadorIdReserva++;
}

int Sistema::obtenerSiguienteIdDepartamento() {
	return contadorIdDepartamento++;
}

// --- Gestión de Reservas ---

bool Sistema::anadirReserva(const Reserva& nuevaReserva) {
	
	// 1. Validamos Disponibilidad
	// Recorremos las reservas existentes para buscar conflictos
	for (const auto& rExistente : vectorReservas) {
		
		// CRITERIO 1: Optimización de Estados
		// Solo nos importan las reservas que están activas ("Pendiente" o "En Curso").
		// Si está cancelada o completada, la ignoramos.
		if (rExistente.getEstado() != EstadoReserva::PENDIENTE && 
			rExistente.getEstado() != EstadoReserva::EN_CURSO) {
			continue; // Pasamos a la siguiente iteración
		}
		
		// CRITERIO 2: Mismo Departamento
		// Solo hay conflicto si es el MISMO departamento.
		// Si la reserva es para el depto 1 y la existente es para el 2, no importa la fecha.
		if (rExistente.getDepartamento().getId() != nuevaReserva.getDepartamento().getId()) {
			continue;
		}
		
		// CRITERIO 3: Superposición de Fechas
		// Usamos ResetTime() para comparar solo fechas puras sin horas, evitando errores.
		wxDateTime nuevaInicio = nuevaReserva.getfechaIngreso(); nuevaInicio.ResetTime();
		wxDateTime nuevaFin = nuevaReserva.getfechaSalida();     nuevaFin.ResetTime();
		
		wxDateTime existenteInicio = rExistente.getfechaIngreso(); existenteInicio.ResetTime();
		wxDateTime existenteFin = rExistente.getfechaSalida();     existenteFin.ResetTime();
		
		// Lógica de Solapamiento:
		// Si la nueva empieza ANTES de que la vieja termine
		// Y la nueva termina DESPUÉS de que la vieja empiece...
		// ...entonces se están cruzando en algún punto.
		if (nuevaInicio < existenteFin && nuevaFin > existenteInicio) {
			return false; // ¡CONFLICTO DETECTADO! No añadimos nada y devolvemos falso.
		}
	}
	
	// 2. Si llegamos aquí, es que no hubo conflictos. Procedemos a guardar.
	Reserva r = nuevaReserva;
	r.setId(obtenerSiguienteIdReserva());
	vectorReservas.push_back(r);
	guardarArchivo(); 
	
	return true; 
}

bool Sistema::eliminarReserva(int idReserva) {
	// Buscamos la reserva por su ID dentro del vector
	for (auto& r : vectorReservas) {
		if (r.getId() == idReserva) {
			
			// Obtenemos el estado actual de la reserva
			EstadoReserva estadoActual = r.getEstado();
			
			// REGLA 1: Si el estado ya es CANCELADO, COMPLETADO o EN_CURSO, devolvemos false
			if (estadoActual == EstadoReserva::CANCELADO || 
				estadoActual == EstadoReserva::COMPLETADO || 
				estadoActual == EstadoReserva::EN_CURSO) {
				return false; 
			}
			
			// REGLA 2: Si el estado es PENDIENTE, cambiamos a CANCELADO sin eliminar del vector
			if (estadoActual == EstadoReserva::PENDIENTE) {
				r.setEstado(EstadoReserva::CANCELADO); //
				
				// Guardamos los cambios en el archivo para que la cancelaciÃ³n persista
				guardarArchivo(); 
				return true;
			}
		}
	}
	
	// Si no se encuentra el ID o no cumple las condiciones
	return false;
}

bool Sistema::modificarReserva(int idReserva, const Reserva& nuevosDatos) {
	
	// PASO 1: Verificar que la reserva original exista y sea modificable
	bool encontrada = false;
	Reserva* reservaOriginal = nullptr; // Puntero para apuntar a la reserva en el vector
	
	// Buscamos la reserva original en el vector
	for (auto& r : vectorReservas) {
		if (r.getId() == idReserva) {
			reservaOriginal = &r; // Guardamos la referencia para modificarla luego
			encontrada = true;
			break;
		}
	}
	
	if (!encontrada) return false; // El ID no existe
	
	for (const auto& rExistente : vectorReservas) {
		
		// CRITERIO 0: IGNORARSE A SÍ MISMA (SOLUCIÓN AL BUG)
		// Si la reserva que estamos mirando es la misma que queremos modificar, la saltamos.
		// Si no hacemos esto, siempre dará error porque chocará con sus propias fechas viejas.
		if (rExistente.getId() == idReserva) {
			continue; // [cite: 5, 6]
		}
		
		// CRITERIO 1: Solo comparar con reservas activas (Pendientes o En Curso)
		if (rExistente.getEstado() != EstadoReserva::PENDIENTE && 
			rExistente.getEstado() != EstadoReserva::EN_CURSO) {
			continue; // [cite: 7]
		}
		
		// CRITERIO 2: Mismo Departamento (Usamos el departamento de los NUEVOS datos)
		// Si cambiamos el depto en la modificación, hay que verificar disponibilidad en el NUEVO depto.
		if (rExistente.getDepartamento().getId() != nuevosDatos.getDepartamento().getId()) {
			continue; // [cite: 8]
		}
		
		// CRITERIO 3: Superposición de Fechas
		// Usamos ResetTime para ignorar horas y minutos, comparando solo fechas.
		wxDateTime nuevaInicio = nuevosDatos.getfechaIngreso(); nuevaInicio.ResetTime();
		wxDateTime nuevaFin = nuevosDatos.getfechaSalida();     nuevaFin.ResetTime();
		
		wxDateTime existenteInicio = rExistente.getfechaIngreso(); existenteInicio.ResetTime();
		wxDateTime existenteFin = rExistente.getfechaSalida();     existenteFin.ResetTime(); // [cite: 9]
		
		// Lógica de colisión: (InicioA < FinB) y (FinA > InicioB)
		if (nuevaInicio < existenteFin && nuevaFin > existenteInicio) {
			return false; // Conflicto de fechas detectado [cite: 10]
		}
	}
	
	// Nota: Mantenemos el ID original, ignoramos el ID que venga en 'nuevosDatos'
	
	reservaOriginal->setNombre(nuevosDatos.getNombre());
	reservaOriginal->setApellido(nuevosDatos.getApellido());
	reservaOriginal->setDni(nuevosDatos.getDni());
	reservaOriginal->setEmail(nuevosDatos.getEmail());
	reservaOriginal->setTelefono(nuevosDatos.getTelefono());
	reservaOriginal->setDepartamento(nuevosDatos.getDepartamento());
	reservaOriginal->setFechaIngreso(nuevosDatos.getfechaIngreso());
	reservaOriginal->setFechaSalida(nuevosDatos.getfechaSalida());
	reservaOriginal->setPrecio(nuevosDatos.getPrecio());
	reservaOriginal->setEstado(nuevosDatos.getEstado());
	
	guardarArchivo(); // Guardado automático
	return true; // Éxito
}

//Gestión de Departamentos

void Sistema::anadirDepartamento(const Departamento& depto) {
	Departamento d = depto;
    d.setId(obtenerSiguienteIdDepartamento());
	vectorDepartamentos.push_back(d);
	guardarArchivo(); 
}

bool Sistema::eliminarDepartamento(int idDepto) {
	for (auto it = vectorDepartamentos.begin(); it != vectorDepartamentos.end(); ++it) {
		if (it->getId() == idDepto) {
			vectorDepartamentos.erase(it);
			guardarArchivo(); 
			return true;
		}
	}
	return false	;
}

bool Sistema::modificarDepartamento(int idDepto, const Departamento& nuevosDatos) {
	for (auto& d : vectorDepartamentos) {
		if (d.getId() == idDepto) {
			d.setNombre(nuevosDatos.getNombre());
			
			guardarArchivo(); 
			return true;
		}
	}
	return false;
}


const std::vector<Reserva>& Sistema::getReservas() const {
	return vectorReservas;
}

const std::vector<Departamento>& Sistema::getDepartamentos() const {
	return vectorDepartamentos;
}
