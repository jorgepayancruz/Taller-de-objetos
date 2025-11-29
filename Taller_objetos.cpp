// taller_objetos.cpp
// C++17 - Taller de Objetos: Getters, Setters y Herencia
// Autor: (generado para el taller)
// Compilar: g++ -std=c++17 taller_objetos.cpp -o taller

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;


// Nivel 1 - Getters/Setters
/////////////////////////

class Vehiculo {
private:
    string marca;
    string modelo;
    int anio;
    double velocidadMaxima;

public:
    // Constructor
    Vehiculo(const string& marca, const string& modelo, int anio, double velocidadMaxima)
        : marca(marca), modelo(modelo), anio(1886), velocidadMaxima(0.0) {
        setAnio(anio);
        setVelocidadMaxima(velocidadMaxima);
    }

    // Getters
    string getMarca() const { return marca; }
    string getModelo() const { return modelo; }
    int getAnio() const { return anio; }
    double getVelocidadMaxima() const { return velocidadMaxima; }

    // Setters con validaciones
    void setMarca(const string& m) { marca = m; }
    void setModelo(const string& m) { modelo = m; }
    void setAnio(int a) {
        if (a > 1886) anio = a;
        else {
            cerr << "Año inválido. Debe ser > 1886. Se mantiene valor anterior: " << anio << endl;
        }
    }
    void setVelocidadMaxima(double v) {
        if (v > 0) velocidadMaxima = v;
        else cerr << "Velocidad máxima debe ser positiva. Se mantiene valor anterior: " << velocidadMaxima << endl;
    }

    // Métodos
    virtual void mostrarInfo() const {
        cout << "Vehiculo: " << marca << " " << modelo << " - Año: " << anio
             << " - Velocidad Max: " << velocidadMaxima << " km/h\n";
    }

    void acelerar(double incremento) {
        if (incremento <= 0) {
            cerr << "Incremento debe ser positivo.\n";
            return;
        }
        velocidadMaxima += incremento;
    }

    virtual ~Vehiculo() = default;
};

class Producto {
private:
    string codigo;
    string nombre;
    double precio;
    int cantidad;

public:
    Producto(const string& codigo, const string& nombre, double precio, int cantidad)
        : codigo(codigo), nombre(nombre), precio(0.0), cantidad(0) {
        setPrecio(precio);
        setCantidad(cantidad);
    }

    // Getters
    string getCodigo() const { return codigo; }
    string getNombre() const { return nombre; }
    double getPrecio() const { return precio; }
    int getCantidad() const { return cantidad; }

    // Setters
    void setCodigo(const string& c) { codigo = c; }
    void setNombre(const string& n) { nombre = n; }
    void setPrecio(double p) {
        if (p >= 0) precio = p;
        else cerr << "Precio no puede ser negativo. Se mantiene precio anterior: " << precio << endl;
    }
    void setCantidad(int q) {
        if (q >= 0) cantidad = q;
        else cerr << "Cantidad no puede ser negativa. Se mantiene cantidad anterior: " << cantidad << endl;
    }

    double calcularValorTotal() const { return precio * cantidad; }

    void aplicarDescuento(double porcentaje) {
        if (porcentaje < 0 || porcentaje > 100) {
            cerr << "Porcentaje de descuento inválido.\n";
            return;
        }
        precio = precio * (1.0 - porcentaje / 100.0);
    }

    void mostrarInfo() const {
        cout << fixed << setprecision(2);
        cout << "Producto [" << codigo << "] " << nombre << " - Precio: $" << precio
             << " - Cantidad: " << cantidad << " - Valor total: $" << calcularValorTotal() << "\n";
    }
};


// Nivel 2 - Herencia simple
/////////////////////////

class Auto : public Vehiculo {
private:
    int numeroPuertas;
    string tipoCombustible;

public:
    Auto(const string& marca, const string& modelo, int anio, double velocidadMaxima,
         int numeroPuertas, const string& tipoCombustible)
        : Vehiculo(marca, modelo, anio, velocidadMaxima),
          numeroPuertas(numeroPuertas >= 0 ? numeroPuertas : 0),
          tipoCombustible(tipoCombustible) {}

    int getNumeroPuertas() const { return numeroPuertas; }
    string getTipoCombustible() const { return tipoCombustible; }

    void setNumeroPuertas(int n) {
        if (n >= 0) numeroPuertas = n;
        else cerr << "Numero de puertas inválido.\n";
    }
    void setTipoCombustible(const string& t) { tipoCombustible = t; }

    void mostrarInfo() const override {
        Vehiculo::mostrarInfo();
        cout << "  Auto - Puertas: " << numeroPuertas << " - Combustible: " << tipoCombustible << "\n";
    }
};

class Motocicleta : public Vehiculo {
private:
    bool tieneAlaron;
    int cilindrada;

public:
    Motocicleta(const string& marca, const string& modelo, int anio, double velocidadMaxima,
                bool tieneAlaron, int cilindrada)
        : Vehiculo(marca, modelo, anio, velocidadMaxima),
          tieneAlaron(tieneAlaron),
          cilindrada(cilindrada >= 0 ? cilindrada : 0) {}

    bool getTieneAlaron() const { return tieneAlaron; }
    int getCilindrada() const { return cilindrada; }

    void setTieneAlaron(bool v) { tieneAlaron = v; }
    void setCilindrada(int c) {
        if (c >= 0) cilindrada = c;
        else cerr << "Cilindrada inválida.\n";
    }

    void mostrarInfo() const override {
        Vehiculo::mostrarInfo();
        cout << "  Motocicleta - Alarón: " << (tieneAlaron ? "Sí" : "No") << " - Cilindrada: " << cilindrada << " cc\n";
    }
};


// Empleados
/////////////////////////

class Empleado {
protected:
    string nombreCompleto;
    string numeroEmpleado;
    double salarioBase;
public:
    Empleado(const string& nombreCompleto, const string& numeroEmpleado, double salarioBase)
        : nombreCompleto(nombreCompleto), numeroEmpleado(numeroEmpleado), salarioBase(salarioBase) {}

    virtual ~Empleado() = default;

    string getNombreCompleto() const { return nombreCompleto; }
    string getNumeroEmpleado() const { return numeroEmpleado; }
    double getSalarioBase() const { return salarioBase; }

    void setNombreCompleto(const string& n) { nombreCompleto = n; }
    void setNumeroEmpleado(const string& num) { numeroEmpleado = num; }
    void setSalarioBase(double s) { salarioBase = s; }

    virtual void mostrarInfo() const {
        cout << "Empleado: " << nombreCompleto << " - Nro: " << numeroEmpleado
             << " - Salario base: $" << salarioBase << "\n";
    }
};

class EmpleadoTiempoCompleto : public Empleado {
private:
    string beneficios;
    double bono;
public:
    EmpleadoTiempoCompleto(const string& nombreCompleto, const string& numeroEmpleado, double salarioBase,
                           const string& beneficios, double bono)
        : Empleado(nombreCompleto, numeroEmpleado, salarioBase), beneficios(beneficios), bono(bono) {}

    double calcularSalarioTotal() const { return salarioBase + bono; }

    void mostrarInfo() const override {
        Empleado::mostrarInfo();
        cout << "  Tiempo completo - Beneficios: " << beneficios << " - Bono: $" << bono << "\n";
    }
};

class EmpleadoPorHoras : public Empleado {
private:
    int horasTrabajadas;
    double tarifaPorHora;
public:
    EmpleadoPorHoras(const string& nombreCompleto, const string& numeroEmpleado, double salarioBase,
                     int horasTrabajadas, double tarifaPorHora)
        : Empleado(nombreCompleto, numeroEmpleado, salarioBase),
          horasTrabajadas(horasTrabajadas >= 0 ? horasTrabajadas : 0),
          tarifaPorHora(tarifaPorHora >= 0 ? tarifaPorHora : 0.0) {}

    double calcularSalarioTotal() const { return horasTrabajadas * tarifaPorHora; }

    void mostrarInfo() const override {
        Empleado::mostrarInfo();
        cout << "  Por horas - Horas: " << horasTrabajadas << " - Tarifa: $" << tarifaPorHora << "\n";
    }
};


// Nivel 3 - Herencia multinivel: Animales
/////////////////////////

class Animal {
private:
    string nombre;
    int edad;
    double peso;

public:
    Animal(const string& nombre, int edad, double peso)
        : nombre(nombre), edad(edad >= 0 ? edad : 0), peso(peso >= 0.0 ? peso : 0.0) {}

    virtual ~Animal() = default;

    // Getters/Setters
    string getNombre() const { return nombre; }
    int getEdad() const { return edad; }
    double getPeso() const { return peso; }

    void setNombre(const string& n) { nombre = n; }
    void setEdad(int e) {
        if (e >= 0) edad = e; else cerr << "Edad inválida.\n";
    }
    void setPeso(double p) {
        if (p >= 0.0) peso = p; else cerr << "Peso inválido.\n";
    }

    // Virtual methods
    virtual void hacerSonido() const { cout << nombre << " hace un sonido.\n"; }
    virtual void mostrarInfo() const {
        cout << "Animal: " << nombre << " - Edad: " << edad << " - Peso: " << peso << " kg\n";
    }
};

class Mamifero : public Animal {
protected:
    bool tieneColaMamifero;
public:
    Mamifero(const string& nombre, int edad, double peso, bool tieneCola)
        : Animal(nombre, edad, peso), tieneColaMamifero(tieneCola) {}

    void setTieneCola(bool v) { tieneColaMamifero = v; }
    bool getTieneCola() const { return tieneColaMamifero; }

    void mostrarInfo() const override {
        Animal::mostrarInfo();
        cout << "  Mamifero - Tiene cola: " << (tieneColaMamifero ? "Sí" : "No") << "\n";
    }
};

class Ave : public Animal {
protected:
    double envergaduraAlas;
public:
    Ave(const string& nombre, int edad, double peso, double envergadura)
        : Animal(nombre, edad, peso), envergaduraAlas(envergadura >= 0.0 ? envergadura : 0.0) {}

    void setEnvergadura(double e) {
        if (e >= 0.0) envergaduraAlas = e; else cerr << "Envergadura inválida.\n";
    }
    double getEnvergadura() const { return envergaduraAlas; }

    void mostrarInfo() const override {
        Animal::mostrarInfo();
        cout << "  Ave - Envergadura: " << envergaduraAlas << " m\n";
    }
};

// Clases finales
class Perro : public Mamifero {
public:
    Perro(const string& nombre, int edad, double peso, bool tieneCola)
        : Mamifero(nombre, edad, peso, tieneCola) {}

    void hacerSonido() const override { cout << getNombre() << " dice: ¡Guau! \n"; }
    void mostrarInfo() const override {
        cout << "[Perro] ";
        Mamifero::mostrarInfo();
    }
};

class Gato : public Mamifero {
public:
    Gato(const string& nombre, int edad, double peso, bool tieneCola)
        : Mamifero(nombre, edad, peso, tieneCola) {}

    void hacerSonido() const override { cout << getNombre() << " dice: ¡Miau! \n"; }
    void mostrarInfo() const override {
        cout << "[Gato] ";
        Mamifero::mostrarInfo();
    }
};

class Loro : public Ave {
public:
    Loro(const string& nombre, int edad, double peso, double envergadura)
        : Ave(nombre, edad, peso, envergadura) {}

    void hacerSonido() const override { cout << getNombre() << " dice: ¡Hola! (imita sonidos)\n"; }
    void mostrarInfo() const override {
        cout << "[Loro] ";
        Ave::mostrarInfo();
    }
};

class Aguila : public Ave {
public:
    Aguila(const string& nombre, int edad, double peso, double envergadura)
        : Ave(nombre, edad, peso, envergadura) {}

    void hacerSonido() const override { cout << getNombre() << " emite un chillido agudo.\n"; }
    void mostrarInfo() const override {
        cout << "[Aguila] ";
        Ave::mostrarInfo();
    }
};


// Nivel 3 - Sistema Bancario
/////////////////////////

class Cuenta {
protected:
    string numeroCuenta;
    string propietario;
    double saldo;
public:
    Cuenta(const string& numeroCuenta, const string& propietario, double saldo)
        : numeroCuenta(numeroCuenta), propietario(propietario), saldo(saldo >= 0.0 ? saldo : 0.0) {}

    virtual ~Cuenta() = default;

    // Getters/Setters con validaciones
    string getNumeroCuenta() const { return numeroCuenta; }
    string getPropietario() const { return propietario; }
    double getSaldo() const { return saldo; }

    void setNumeroCuenta(const string& n) { numeroCuenta = n; }
    void setPropietario(const string& p) { propietario = p; }
    void setSaldo(double s) { if (s >= 0.0) saldo = s; else cerr << "Saldo no puede ser negativo.\n"; }

    virtual void depositar(double monto) {
        if (monto <= 0) { cerr << "Monto a depositar debe ser positivo.\n"; return; }
        saldo += monto;
    }

    virtual bool retirar(double monto) {
        if (monto <= 0) { cerr << "Monto a retirar debe ser positivo.\n"; return false; }
        if (monto > saldo) { cerr << "Saldo insuficiente.\n"; return false; }
        saldo -= monto;
        return true;
    }

    virtual void mostrarInfo() const {
        cout << "Cuenta [" << numeroCuenta << "] Propietario: " << propietario
             << " - Saldo: $" << saldo << "\n";
    }
};

class CuentaAhorro : public Cuenta {
private:
    double tasaInteres; // e.g., 0.02 para 2%
public:
    CuentaAhorro(const string& numeroCuenta, const string& propietario, double saldo, double tasaInteres)
        : Cuenta(numeroCuenta, propietario, saldo), tasaInteres(tasaInteres >= 0.0 ? tasaInteres : 0.0) {}

    void generarInteres() {
        double interes = saldo * tasaInteres;
        saldo += interes;
    }

    void depositar(double monto) override {
        Cuenta::depositar(monto);
        // Podríamos aplicar reglas especiales para ahorro si se desea
    }

    bool retirar(double monto) override {
        // Para ahorro, no permitimos sobregiro
        return Cuenta::retirar(monto);
    }

    void mostrarInfo() const override {
        cout << "[Cuenta Ahorro] ";
        Cuenta::mostrarInfo();
        cout << "  Tasa interés: " << tasaInteres * 100 << "%\n";
    }
};

class CuentaCorriente : public Cuenta {
private:
    double limiteDescubierto;
public:
    CuentaCorriente(const string& numeroCuenta, const string& propietario, double saldo, double limiteDescubierto)
        : Cuenta(numeroCuenta, propietario, saldo), limiteDescubierto(limiteDescubierto >= 0.0 ? limiteDescubierto : 0.0) {}

    void depositar(double monto) override { Cuenta::depositar(monto); }

    bool retirar(double monto) override {
        if (monto <= 0) { cerr << "Monto a retirar debe ser positivo.\n"; return false; }
        if (monto <= saldo + limiteDescubierto) {
            saldo -= monto;
            return true;
        } else {
            cerr << "Excede el limite de descubierto permitido.\n";
            return false;
        }
    }

    void solicitarDescubierto(double monto) {
        if (monto <= 0) { cerr << "Monto inválido.\n"; return; }
        limiteDescubierto += monto;
    }

    void mostrarInfo() const override {
        cout << "[Cuenta Corriente] ";
        Cuenta::mostrarInfo();
        cout << "  Límite descubierto: $" << limiteDescubierto << "\n";
    }
};

/////////////////////////
// Nivel 4 - Sistema de Universidades
/////////////////////////

class Persona {
protected:
    string nombre;
    int edad;
    string cedula;
public:
    Persona(const string& nombre, int edad, const string& cedula)
        : nombre(nombre), edad(edad >= 0 ? edad : 0), cedula(cedula) {}

    virtual ~Persona() = default;

    string getNombre() const { return nombre; }
    int getEdad() const { return edad; }
    string getCedula() const { return cedula; }

    void setNombre(const string& n) { nombre = n; }
    void setEdad(int e) { if (e >= 0) edad = e; else cerr << "Edad inválida.\n"; }
    void setCedula(const string& c) { cedula = c; }

    virtual void mostrarInfo() const {
        cout << "Persona: " << nombre << " - Edad: " << edad << " - Cédula: " << cedula << "\n";
    }
};

class Profesor; // forward

class Curso {
private:
    string codigo;
    string nombre;
    int creditos;
    Profesor* profesor; // asociación simple (no ownership)
public:
    Curso(const string& codigo, const string& nombre, int creditos, Profesor* profesor = nullptr)
        : codigo(codigo), nombre(nombre), creditos(creditos >= 0 ? creditos : 0), profesor(profesor) {}

    string getCodigo() const { return codigo; }
    string getNombre() const { return nombre; }
    int getCreditos() const { return creditos; }
    Profesor* getProfesor() const { return profesor; }

    void setProfesor(Profesor* p) { profesor = p; }

    void mostrarInfo() const {
        cout << "Curso: " << codigo << " - " << nombre << " - Créditos: " << creditos;
        if (profesor) cout << " - Profesor: " << profesor->getNombre();
        cout << "\n";
    }
};

class Estudiante : public Persona {
private:
    string carrera;
    double promedio;
    int semestre;
    vector<Curso*> cursosMatriculados;
    vector<double> calificaciones; // paralelo a cursosMatriculados
public:
    Estudiante(const string& nombre, int edad, const string& cedula,
               const string& carrera, double promedio, int semestre)
        : Persona(nombre, edad, cedula), carrera(carrera), promedio(promedio), semestre(semestre) {}

    void matricularCurso(Curso* curso) {
        if (!curso) { cerr << "Curso inválido.\n"; return; }
        cursosMatriculados.push_back(curso);
        calificaciones.push_back(0.0); // inicial
    }

    void asignarCalificacion(size_t idx, double cal) {
        if (idx >= calificaciones.size()) { cerr << "Índice de curso inválido.\n"; return; }
        if (cal < 0.0 || cal > 5.0) { cerr << "Calificación debe estar entre 0 y 5.\n"; return; }
        calificaciones[idx] = cal;
    }

    double calcularPromedioActual() {
        if (calificaciones.empty()) return 0.0;
        double suma = 0.0;
        for (double c : calificaciones) suma += c;
        promedio = suma / calificaciones.size();
        return promedio;
    }

    void mostrarInfo() const override {
        Persona::mostrarInfo();
        cout << "  Estudiante - Carrera: " << carrera << " - Promedio: " << promedio << " - Semestre: " << semestre << "\n";
        if (!cursosMatriculados.empty()) {
            cout << "  Cursos matriculados:\n";
            for (size_t i = 0; i < cursosMatriculados.size(); ++i) {
                cout << "    [" << i << "] ";
                cursosMatriculados[i]->mostrarInfo();
                cout << "      Calificación: " << calificaciones[i] << "\n";
            }
        }
    }
};

class Profesor : public Persona {
private:
    string especialidad;
    int anosExperiencia;
    int numeroEstudiantes;
public:
    Profesor(const string& nombre, int edad, const string& cedula, const string& especialidad, int anos, int numeroEstudiantes)
        : Persona(nombre, edad, cedula), especialidad(especialidad), anosExperiencia(anos >= 0 ? anos : 0), numeroEstudiantes(numeroEstudiantes >= 0 ? numeroEstudiantes : 0) {}

    string getEspecialidad() const { return especialidad; }

    bool estaDisponible(int horaDelDia) const {
        // ejemplo simple: disponible entre 9 y 17
        return horaDelDia >= 9 && horaDelDia <= 17;
    }

    void mostrarInfo() const override {
        Persona::mostrarInfo();
        cout << "  Profesor - Especialidad: " << especialidad << " - Años exp.: " << anosExperiencia
             << " - Nº estudiantes: " << numeroEstudiantes << "\n";
    }
};

class Personal : public Persona {
private:
    string puesto;
    string departamento;
    double salario;
public:
    Personal(const string& nombre, int edad, const string& cedula, const string& puesto, const string& departamento, double salario)
        : Persona(nombre, edad, cedula), puesto(puesto), departamento(departamento), salario(salario >= 0.0 ? salario : 0.0) {}

    double calcularSalarioMensual() const { return salario; }

    void mostrarInfo() const override {
        Persona::mostrarInfo();
        cout << "  Personal - Puesto: " << puesto << " - Departamento: " << departamento << " - Salario: $" << salario << "\n";
    }
};


// Demo en main() con ejemplos dados
/////////////////////////

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "=== Demo Nivel 1: Vehiculo y Producto ===\n";
    Vehiculo auto1("Toyota", "Corolla", 2023, 180);
    auto1.mostrarInfo();
    auto1.acelerar(20);
    auto1.mostrarInfo();

    cout << "\n";
    Producto laptop("001", "Laptop HP", 850.00, 5);
    laptop.mostrarInfo();
    cout << "Valor total: $" << fixed << setprecision(2) << laptop.calcularValorTotal() << "\n";
    laptop.aplicarDescuento(10);
    laptop.mostrarInfo();

    cout << "\n=== Demo Nivel 2: Auto y Motocicleta ===\n";
    Auto miAuto("Ford", "Mustang", 2023, 220, 4, "Gasolina");
    Motocicleta miMoto("Harley-Davidson", "Sportster", 2023, 200, true, 1200);

    miAuto.mostrarInfo();
    miMoto.mostrarInfo();

    cout << "\n=== Demo Nivel 2: Empleados ===\n";
    EmpleadoTiempoCompleto emp1("Juan López", "001", 2000, "Seguro médico", 500);
    EmpleadoPorHoras emp2("María García", "002", 0, 40, 15);

    emp1.mostrarInfo();
    cout << "Salario: $" << emp1.calcularSalarioTotal() << "\n\n";

    emp2.mostrarInfo();
    cout << "Salario: $" << emp2.calcularSalarioTotal() << "\n";

    cout << "\n=== Demo Nivel 3: Animales ===\n";
    Perro perro("Rex", 5, 25, true);
    Gato gato("Whiskers", 3, 4.5, false);
    Loro loro("Tweety", 2, 0.5, 0.3);

    perro.mostrarInfo(); perro.hacerSonido();
    gato.mostrarInfo(); gato.hacerSonido();
    loro.mostrarInfo(); loro.hacerSonido();

    cout << "\n=== Demo Nivel 3: Banco ===\n";
    CuentaAhorro ahorros("123456", "Carlos", 5000, 0.02);
    CuentaCorriente corriente("789012", "Ana", 2000, 1000);

    ahorros.depositar(1000);
    ahorros.mostrarInfo();
    ahorros.generarInteres();
    ahorros.mostrarInfo();

    corriente.retirar(2500); // Usa descubierto
    corriente.mostrarInfo();

    cout << "\n=== Demo Nivel 4: Universidad ===\n";
    Profesor prof("Dr. Pérez", 45, "1010", "Matemáticas", 20, 120);
    Curso algebra("M101", "Álgebra Lineal", 3, &prof);
    Estudiante est("Laura Gómez", 20, "2050", "Ingeniería", 0.0, 3);
    est.matricularCurso(&algebra);
    est.asignarCalificacion(0, 4.5);
    cout << "Promedio actual: " << est.calcularPromedioActual() << "\n";
    est.mostrarInfo();

    // Mostrar profesor y disponibilidad
    prof.mostrarInfo();
    cout << "Profesor disponible a las 10? " << (prof.estaDisponible(10) ? "Sí" : "No") << "\n";

    Personal staff("Andrés", 30, "3030", "Administrativo", "Admisiones", 1200);
    staff.mostrarInfo();
    cout << "Salario mensual personal: $" << staff.calcularSalarioMensual() << "\n";

    cout << "\n=== Fin del demo ===\n";
    return 0;
}
