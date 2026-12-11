#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

using namespace std;

template <typename T>
class ArregloDinamico {
private:
    T* datos;
    int capacidad;
    int cantidad;

    void copiar(const ArregloDinamico& otro) {
        cantidad = otro.cantidad;
        capacidad = otro.cantidad;
        datos = capacidad > 0 ? new T[capacidad] : nullptr;
        for (int i = 0; i < cantidad; i++) {
            datos[i] = otro.datos[i];
        }
    }

public:
    ArregloDinamico() : datos(nullptr), capacidad(0), cantidad(0) {}

    ~ArregloDinamico() {
        delete[] datos;
    }

    ArregloDinamico(const ArregloDinamico& otro) : datos(nullptr), capacidad(0), cantidad(0) {
        copiar(otro);
    }

    ArregloDinamico& operator=(const ArregloDinamico& otro) {
        if (this != &otro) {
            delete[] datos;
            datos = nullptr;
            capacidad = 0;
            cantidad = 0;
            copiar(otro);
        }
        return *this;
    }

    void agregar(const T& valor) {
        if (cantidad == capacidad) {
            int nuevaCapacidad = capacidad == 0 ? 4 : capacidad * 2;
            T* nuevo = new T[nuevaCapacidad];
            for (int i = 0; i < cantidad; i++) {
                nuevo[i] = datos[i];
            }
            delete[] datos;
            datos = nuevo;
            capacidad = nuevaCapacidad;
        }
        datos[cantidad] = valor;
        cantidad++;
    }

    T& operator[](int posicion) { return datos[posicion]; }
    const T& operator[](int posicion) const { return datos[posicion]; }
    int size() const { return cantidad; }
    bool empty() const { return cantidad == 0; }
};

struct Usuario {
    int id;
    string nombre;
    string correo;
    string contraseña;
    string rol;
    int cantidadObras;

    Usuario() : id(0), cantidadObras(0) {}

    Usuario(int id, const string& nombre, const string& correo, const string& contraseña,
            const string& rol = "Artista", int cantidadObras = 0)
        : id(id), nombre(nombre), correo(correo), contraseña(contraseña),
          rol(rol), cantidadObras(cantidadObras) {}

    string getSemaforo() const {
        if (rol == "Administrador") return "N/A";
        if (cantidadObras <= 2) return "Amarillo";
        if (cantidadObras <= 5) return "Azul";
        return "Verde";
    }

    string getColorHex() const {
        if (rol == "Administrador") return "#90a4ae";
        if (cantidadObras <= 2) return "#ffd54f";
        if (cantidadObras <= 5) return "#42a5f5";
        return "#66bb6a";
    }
};

class NodoUsuarioBST {
public:
    Usuario usuario;
    NodoUsuarioBST* izq;
    NodoUsuarioBST* der;

    explicit NodoUsuarioBST(const Usuario& u) : usuario(u), izq(nullptr), der(nullptr) {}
};

class ArbolUSuariosBST {
private:
    NodoUsuarioBST* raiz;

    static string normalizarTexto(const string& s) {
        string out;
        for (char c : s) {
            if (c != '\r' && c != '\n') {
                out += static_cast<char>(tolower(static_cast<unsigned char>(c)));
            }
        }
        return out;
    }

    NodoUsuarioBST* insertarRec(NodoUsuarioBST* nodo, const Usuario& u, bool& insertado) {
        if (nodo == nullptr) {
            insertado = true;
            return new NodoUsuarioBST(u);
        }
        if (u.id < nodo->usuario.id) {
            nodo->izq = insertarRec(nodo->izq, u, insertado);
        } else if (u.id > nodo->usuario.id) {
            nodo->der = insertarRec(nodo->der, u, insertado);
        } else {
            insertado = false;
        }
        return nodo;
    }

    NodoUsuarioBST* buscarRec(NodoUsuarioBST* nodo, int id) const {
        if (nodo == nullptr || nodo->usuario.id == id) {
            return nodo;
        }
        if (id < nodo->usuario.id) {
            return buscarRec(nodo->izq, id);
        }
        return buscarRec(nodo->der, id);
    }

    NodoUsuarioBST* buscarPorCorreoRec(NodoUsuarioBST* nodo, const string& correoNorm) const {
        if (nodo == nullptr) {
            return nullptr;
        }
        if (normalizarTexto(nodo->usuario.correo) == correoNorm) {
            return nodo;
        }
        NodoUsuarioBST* izq = buscarPorCorreoRec(nodo->izq, correoNorm);
        if (izq != nullptr) {
            return izq;
        }
        return buscarPorCorreoRec(nodo->der, correoNorm);
    }

    NodoUsuarioBST* encontrarMinimo(NodoUsuarioBST* nodo) const {
        while (nodo != nullptr && nodo->izq != nullptr) {
            nodo = nodo->izq;
        }
        return nodo;
    }

    NodoUsuarioBST* eliminarRec(NodoUsuarioBST* nodo, int id, bool& eliminado) {
        if (nodo == nullptr) {
            return nullptr;
        }
        if (id < nodo->usuario.id) {
            nodo->izq = eliminarRec(nodo->izq, id, eliminado);
        } else if (id > nodo->usuario.id) {
            nodo->der = eliminarRec(nodo->der, id, eliminado);
        } else {
            eliminado = true;
            if (nodo->izq == nullptr) {
                NodoUsuarioBST* temp = nodo->der;
                delete nodo;
                return temp;
            }
            if (nodo->der == nullptr) {
                NodoUsuarioBST* temp = nodo->izq;
                delete nodo;
                return temp;
            }
            NodoUsuarioBST* sucesor = encontrarMinimo(nodo->der);
            Usuario datosSucesor = sucesor->usuario;
            bool descartado = false;
            nodo->der = eliminarRec(nodo->der, datosSucesor.id, descartado);
            nodo->usuario = datosSucesor;
        }
        return nodo;
    }

    void imprimirFila(const Usuario& u) const {
        cout << "ID: " << u.id
             << " | Nombre: " << u.nombre
             << " | Correo: " << u.correo
             << " | Rol: " << u.rol
             << " | Obras: " << (u.rol == "Administrador" ? "N/A" : to_string(u.cantidadObras))
             << " (" << u.getSemaforo() << ")" << endl;
    }

    void preordenRec(NodoUsuarioBST* nodo) const {
        if (nodo == nullptr) return;
        imprimirFila(nodo->usuario);
        preordenRec(nodo->izq);
        preordenRec(nodo->der);
    }

    void inordenRec(NodoUsuarioBST* nodo) const {
        if (nodo == nullptr) return;
        inordenRec(nodo->izq);
        imprimirFila(nodo->usuario);
        inordenRec(nodo->der);
    }

    void postordenRec(NodoUsuarioBST* nodo) const {
        if (nodo == nullptr) return;
        postordenRec(nodo->izq);
        postordenRec(nodo->der);
        imprimirFila(nodo->usuario);
    }

    string escaparJson(const string& texto) const {
        string out;
        for (char c : texto) {
            if (c == '"' || c == '\\') out += '\\';
            if (c == '\n') out += "\\n";
            else if (c == '\r') out += "\\r";
            else out += c;
        }
        return out;
    }

    void agregarItemJson(const Usuario& u, string& json, bool& primero) const {
        if (!primero) json += ",";
        primero = false;
        json += "{\"id\":\"" + to_string(u.id) +
                "\",\"nombre\":\"" + escaparJson(u.nombre) +
                "\",\"correo\":\"" + escaparJson(u.correo) + "\"}";
    }

    void acumularPreordenJson(NodoUsuarioBST* nodo, string& json, bool& primero) const {
        if (nodo == nullptr) return;
        agregarItemJson(nodo->usuario, json, primero);
        acumularPreordenJson(nodo->izq, json, primero);
        acumularPreordenJson(nodo->der, json, primero);
    }

    void acumularInordenJson(NodoUsuarioBST* nodo, string& json, bool& primero) const {
        if (nodo == nullptr) return;
        acumularInordenJson(nodo->izq, json, primero);
        agregarItemJson(nodo->usuario, json, primero);
        acumularInordenJson(nodo->der, json, primero);
    }

    void acumularPostordenJson(NodoUsuarioBST* nodo, string& json, bool& primero) const {
        if (nodo == nullptr) return;
        acumularPostordenJson(nodo->izq, json, primero);
        acumularPostordenJson(nodo->der, json, primero);
        agregarItemJson(nodo->usuario, json, primero);
    }

    string escaparDot(const string& texto) const {
        string out;
        for (char c : texto) {
            if (c == '"' || c == '\\' || c == '{' || c == '}' || c == '|' || c == '<' || c == '>') {
                out += '\\';
            }
            out += c;
        }
        return out;
    }

    void generarDotRec(NodoUsuarioBST* nodo, ofstream& archivo) const {
        if (nodo == nullptr) return;

        const Usuario& u = nodo->usuario;
        string obrasTexto = (u.rol == "Administrador") ? "N/A" : to_string(u.cantidadObras);
        string semaforo = (u.rol == "Administrador") ? "Admin" : u.getSemaforo();

        archivo << "    nodo" << u.id << " [fillcolor=\"" << u.getColorHex() << "\", label=\"{"
                << "ID: " << u.id << " | "
                << escaparDot(u.nombre) << " | "
                << "Rol: " << escaparDot(u.rol) << " | "
                << "Obras: " << obrasTexto << " (" << escaparDot(semaforo) << ")"
                << "}\"];\n";

        if (nodo->izq != nullptr) {
            archivo << "    nodo" << u.id << " -> nodo" << nodo->izq->usuario.id << " [label=\"izq\"];\n";
            generarDotRec(nodo->izq, archivo);
        }
        if (nodo->der != nullptr) {
            archivo << "    nodo" << u.id << " -> nodo" << nodo->der->usuario.id << " [label=\"der\"];\n";
            generarDotRec(nodo->der, archivo);
        }
    }

    void destruirRec(NodoUsuarioBST* nodo) {
        if (nodo == nullptr) return;
        destruirRec(nodo->izq);
        destruirRec(nodo->der);
        delete nodo;
    }

    string extraerValorJson(const string& bloque, const string& clave) const {
        string patron = "\"" + clave + "\"";
        size_t posClave = bloque.find(patron);
        if (posClave == string::npos) return "";

        size_t posDosPuntos = bloque.find(':', posClave + patron.size());
        if (posDosPuntos == string::npos) return "";

        size_t i = posDosPuntos + 1;
        while (i < bloque.size() && (bloque[i] == ' ' || bloque[i] == '\t' || bloque[i] == '\n' || bloque[i] == '\r')) {
            i++;
        }
        if (i >= bloque.size()) return "";

        if (bloque[i] == '"') {
            i++;
            string valor;
            while (i < bloque.size() && bloque[i] != '"') {
                valor += bloque[i];
                i++;
            }
            return valor;
        } else {
            string valor;
            while (i < bloque.size() && bloque[i] != ',' && bloque[i] != '}' && bloque[i] != '\n' && bloque[i] != '\r') {
                if (bloque[i] != ' ' && bloque[i] != '\t') valor += bloque[i];
                i++;
            }
            return valor;
        }
    }

public:
    ArbolUSuariosBST() : raiz(nullptr) {}

    ~ArbolUSuariosBST() {
        destruirRec(raiz);
    }

    bool estaVacio() const { return raiz == nullptr; }

    bool insertar(const Usuario& u) {
        bool insertado = false;
        raiz = insertarRec(raiz, u, insertado);
        return insertado;
    }

    Usuario* buscar(int id) const {
        NodoUsuarioBST* encontrado = buscarRec(raiz, id);
        return encontrado != nullptr ? &encontrado->usuario : nullptr;
    }

    Usuario* buscarPorCorreo(const string& correo) const {
        NodoUsuarioBST* encontrado = buscarPorCorreoRec(raiz, normalizarTexto(correo));
        return encontrado != nullptr ? &encontrado->usuario : nullptr;
    }

    bool eliminar(int id) {
        bool eliminado = false;
        raiz = eliminarRec(raiz, id, eliminado);
        return eliminado;
    }

    bool actualizarCantidadObras(int id, int nuevaCantidad) {
        Usuario* u = buscar(id);
        if (u == nullptr || u->rol == "Administrador") return false;
        u->cantidadObras = nuevaCantidad;
        return true;
    }

    void mostrarPreorden() const { preordenRec(raiz); }
    void mostrarInorden() const { inordenRec(raiz); }
    void mostrarPostorden() const { postordenRec(raiz); }

    string obtenerRecorridoJson(const string& tipo) const {
        string items = "[";
        bool primero = true;
        if (tipo == "preorden") {
            acumularPreordenJson(raiz, items, primero);
        } else if (tipo == "postorden") {
            acumularPostordenJson(raiz, items, primero);
        } else {
            acumularInordenJson(raiz, items, primero);
        }
        items += "]";
        return "{\"ok\":true,\"estructura\":\"bst\",\"tipo\":\"" + escaparJson(tipo) + "\",\"items\":" + items + "}";
    }

    bool caragarJson(const string& ruta) {
        ifstream archivo(ruta);
        if (!archivo.is_open()) {
            cout << "No se pudo abrir el archivo JSON: " << ruta << endl;
            return false;
        }

        string contenido((istreambuf_iterator<char>(archivo)), istreambuf_iterator<char>());
        archivo.close();

        int cargados = 0;
        size_t pos = 0;
        while ((pos = contenido.find('{', pos)) != string::npos) {
            size_t fin = contenido.find('}', pos);
            if (fin == string::npos) break;

            string objeto = contenido.substr(pos, fin - pos + 1);
            string sId = extraerValorJson(objeto, "id");
            string nombre = extraerValorJson(objeto, "nombre");
            string correo = extraerValorJson(objeto, "correo");
            string contrasena = extraerValorJson(objeto, "contrasena");
            if (contrasena.empty()) contrasena = extraerValorJson(objeto, "contraseña");
            string rol = extraerValorJson(objeto, "rol");
            if (rol.empty()) rol = "Artista";
            string sObras = extraerValorJson(objeto, "obras");

            if (!sId.empty() && !nombre.empty() && !correo.empty()) {
                int id = atoi(sId.c_str());
                int obras = sObras.empty() ? 0 : atoi(sObras.c_str());
                if (insertar(Usuario(id, nombre, correo, contrasena, rol, obras))) {
                    cargados++;
                }
            }
            pos = fin + 1;
        }

        cout << "Usuarios cargados desde JSON: " << cargados << endl;
        return cargados > 0;
    }

    void generarGrafico(const string& nombreBase = "bst_usuarios") const {
        if (estaVacio()) {
            cout << "El BST de usuarios esta vacio." << endl;
            return;
        }

        string rutaDot = nombreBase + ".dot";
        string rutaPng = nombreBase + ".png";

        ofstream archivo(rutaDot);
        archivo << "digraph BST_Usuarios {\n";
        archivo << "    rankdir=TB;\n";
        archivo << "    node [shape=record, style=\"rounded,filled\", fontname=\"Arial\"];\n";
        generarDotRec(raiz, archivo);
        archivo << "}\n";
        archivo.close();

        string comando = "dot -Tpng \"" + rutaDot + "\" -o \"" + rutaPng + "\"";
        int res = system(comando.c_str());
        if (res == 0) {
            cout << "Reporte generado: " << rutaPng << endl;
        } else {
            cout << "Error al ejecutar Graphviz ('dot'). Verifica que este instalado y en el PATH." << endl;
        }
    }
};