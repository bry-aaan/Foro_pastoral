#include <iostream>
#include <string>

using namespace std;

// CLASE 1: Implemento (4 atributos, 2 métodos)
class Implemento {
private:
    string codigoInv;
    string nombre;
    string categoria;
    bool estaEnBuenEstado;

public:
    // Constructor
    Implemento(string codigo, string nom, string cat, bool buenEstado) {
        codigoInv = codigo;
        nombre = nom;
        categoria = cat;
        estaEnBuenEstado = buenEstado;
    }

    // Método 1
    void mostrarInfoImplemento() {
        cout << "--- Detalle del Implemento ---" << endl;
        cout << "Articulo: " << nombre << " (Cod: " << codigoInv << ")" << endl;
        cout << "Categoria: " << categoria << endl;
        cout << "Estado fisico: " << (estaEnBuenEstado ? "Optimo" : "Requiere revision") << endl;
    }

    // Método 2
    void mandarAMantenimiento() {
        estaEnBuenEstado = false;
        cout << "[Aviso] El articulo '" << nombre << "' ha sido enviado a reparacion/limpieza." << endl;
    }
};

// CLASE 2: Prestamo (4 atributos, 2 métodos)
class Prestamo {
private:
    string numeroPrestamo;
    string fecha;
    string solicitante;
    
    // RELACION DE AGREGACION: El prestamo usa un puntero al implemento.
    // Un juego de Jenga o una guitarra existen en la oficina de Pastoral 
    // independientemente de si se prestan o si se cancela el prestamo.
    Implemento* articuloPrestado; 

public:
    // Constructor
    Prestamo(string num, string f, string persona, Implemento* articulo) {
        numeroPrestamo = num;
        fecha = f;
        solicitante = persona;
        articuloPrestado = articulo;
    }

    // Método 1
    void imprimirRecibo() {
        cout << "\n========== RECIBO DE PASTORAL ==========" << endl;
        cout << "Prestamo #" << numeroPrestamo << " | Fecha: " << fecha << endl;
        cout << "A nombre de: " << solicitante << endl;
        cout << "Articulo entregado:" << endl;
        
        // Usamos el objeto agregado
        articuloPrestado->mostrarInfoImplemento();
        cout << "========================================" << endl;
    }

    // Método 2
    void finalizarPrestamo() {
        cout << "\n[!] El prestamo " << numeroPrestamo << " ha finalizado. El articulo ha sido devuelto a Pastoral." << endl;
    }
};

int main() {
    // 1. Creamos el Implemento de forma independiente (Ya está guardado en Pastoral)
    Implemento juegoMesa("JGO-005", "Juego de mesa UNO", "Entretenimiento", true);
    
    // 2. Creamos el Prestamo pasándole la dirección de memoria del juego (AGREGACION)
    Prestamo prestamoActual("PR-104", "11/05/2026", "Bryan Cahuano", &juegoMesa);
    
    // 3. Probamos los métodos
    prestamoActual.imprimirRecibo();
    prestamoActual.finalizarPrestamo();
    
    // Simulamos que después de devolverlo, el juego se dañó un poco y Pastoral lo revisa
    cout << "\n";
    juegoMesa.mandarAMantenimiento();

    cout << "\nPrograma finalizado correctamente." << endl;
    return 0;
}
