#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <limits>
#include <cctype>

#include "ArbolBST.cpp"
#include "MatrizDispersa.cpp"
#include "ListaDeListas.cpp"
#include "ArbolAVL.cpp"

using namespace std;

namespace {

void limpiarEntrada() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string normalizarRol(const string& rolRaw) {
    string limpio;
    for (char c : rolRaw) {
        if (!isspace(static_cast<unsigned char>(c))) {
            limpio += static_cast<char>(tolower(static_cast<unsigned char>(c)));
        }
    }
    if (limpio == "administrador" || limpio == "admin") {
        return "Administrador";
    }
    return "Artista";
}

string extraerCampoJson(const string& bloque, const string& clave) {
    string patron = "\"" + clave + "\"";
    size_t pos = bloque.find(patron);
    if (pos == string::npos) return "";

    size_t dosPuntos = bloque.find(':', pos + patron.size());
    if (dosPuntos == string::npos) return "";

    size_t i = dosPuntos + 1;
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

int cargarUsuariosDesdeJson(const string& ruta,
                            ArbolUSuariosBST& bstUsuarios,
                            ListaDeListasCarteras& carteras) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo JSON: " << ruta << "\n";
        return 0;
    }

    stringstream buffer;
    buffer << archivo.rdbuf();
    string contenido = buffer.str();
    archivo.close();

    int agregados = 0;
    size_t pos = 0;
    while ((pos = contenido.find('{', pos)) != string::npos) {
        size_t fin = contenido.find('}', pos);
        if (fin == string::npos) break;

        string objeto = contenido.substr(pos, fin - pos + 1);
        string sId = extraerCampoJson(objeto, "id");
        string nombre = extraerCampoJson(objeto, "nombre");
        string correo = extraerCampoJson(objeto, "correo");
        string contrasena = extraerCampoJson(objeto, "contrasena");
        if (contrasena.empty()) {
            contrasena = extraerCampoJson(objeto, "contraseña");
        }
        string rolRaw = extraerCampoJson(objeto, "rol");
        string rol = rolRaw.empty() ? "Artista" : normalizarRol(rolRaw);
        string sObras = extraerCampoJson(objeto, "obras");

        if (!sId.empty() && !nombre.empty() && !correo.empty()) {
            int id = atoi(sId.c_str());
            int obras = (rol == "Administrador" || sObras.empty()) ? 0 : atoi(sObras.c_str());

            if (bstUsuarios.insertar(Usuario(id, nombre, correo, contrasena, rol, obras))) {
                if (rol == "Artista") {
                    carteras.registrarArtista(id, nombre);
                }
                agregados++;
            }
        }
        pos = fin + 1;
    }

    cout << "Usuarios agregados desde JSON: " << agregados << "\n";
    return agregados;
}

void menuArtista(ArbolUSuariosBST& bstUsuarios, ListaDeListasCarteras& carteras) {
    int op = -1;
    while (op != 0) {
        cout << "\n--- MENU ARTISTA ---\n"
             << "1. Registrar artista manualmente\n"
             << "2. Agregar usuario/admin desde JSON\n"
             << "3. Crear obra en cartera\n"
             << "4. Cargar lienzo desde JSON a una obra\n"
             << "5. Generar grafico de matriz de una obra\n"
             << "0. Volver\n"
             << "Opcion: ";
        if (!(cin >> op)) { limpiarEntrada(); continue; }
        limpiarEntrada();

        if (op == 1) {
            int id;
            string nombre, correo, pass;
            cout << "ID: "; cin >> id; limpiarEntrada();
            cout << "Nombre: "; getline(cin, nombre);
            cout << "Correo: "; getline(cin, correo);
            cout << "Contrasena: "; getline(cin, pass);

            if (bstUsuarios.insertar(Usuario(id, nombre, correo, pass, "Artista", 0))) {
                carteras.registrarArtista(id, nombre);
                cout << "Artista registrado.\n";
            } else {
                cout << "No se pudo registrar (ID duplicado).\n";
            }
        } else if (op == 2) {
            string ruta;
            cout << "Ruta del archivo JSON (artistas o admins): ";
            getline(cin, ruta);
            cargarUsuariosDesdeJson(ruta, bstUsuarios, carteras);
        } else if (op == 3) {
            int idArt;
            string idObra, titulo;
            cout << "ID del artista: "; cin >> idArt; limpiarEntrada();
            Usuario* u = bstUsuarios.buscar(idArt);
            if (!u || u->rol != "Artista") {
                cout << "Artista no encontrado.\n";
                continue;
            }
            cout << "ID de obra: "; getline(cin, idObra);
            cout << "Titulo: "; getline(cin, titulo);
            carteras.agregarObra(u->id, u->nombre, idObra, titulo, "En Revision");
            if (NodoArtistaCabecera* art = carteras.buscarArtista(u->id)) {
                bstUsuarios.actualizarCantidadObras(u->id, art->cantidadObras);
            }
            cout << "Obra agregada.\n";
        } else if (op == 4) {
            string idObra, ruta;
            cout << "ID de obra: "; getline(cin, idObra);
            cout << "Ruta JSON de lienzo: "; getline(cin, ruta);
            NodoObra* obra = carteras.buscarObra(idObra);
            if (!obra) {
                cout << "Obra no encontrada.\n";
            } else {
                carteras.cargarLienzoDesdeJSON(obra, ruta);
            }
        } else if (op == 5) {
            string idObra, base;
            cout << "ID de obra: "; getline(cin, idObra);
            cout << "Nombre base de reporte: "; getline(cin, base);
            NodoObra* obra = carteras.buscarObra(idObra);
            if (!obra) {
                cout << "Obra no encontrada.\n";
            } else {
                obra->lienzo.generarGrafico(base);
            }
        }
    }
}

void menuAdmin(ArbolUSuariosBST& bstUsuarios,
               ListaDeListasCarteras& carteras,
               ArbolAVLBitacora& avlBitacora) {
    string correo, pass;
    cout << "Correo admin: "; getline(cin, correo);
    cout << "Contrasena: "; getline(cin, pass);
    if (correo != "pixeladmin@pixelart.org" || pass != "VD2026") {
        cout << "Credenciales invalidas.\n";
        return;
    }

    int op = -1;
    while (op != 0) {
        cout << "\n--- MENU ADMINISTRADOR ---\n"
             << "1. Evaluar obra (Aceptado / Rechazado -> AVL)\n"
             << "2. Carga masiva de usuarios/admins desde JSON\n"
             << "3. Eliminar usuario del BST\n"
             << "4. Ver recorridos BST (Pre / In / Post)\n"
             << "5. Ver recorridos AVL Bitacora (Pre / In / Post)\n"
             << "6. Generar graficos Graphviz\n"
             << "0. Cerrar sesion admin\n"
             << "Opcion: ";
        if (!(cin >> op)) { limpiarEntrada(); continue; }
        limpiarEntrada();

        if (op == 1) {
            string idObra;
            int decision;
            cout << "ID de obra a evaluar: "; getline(cin, idObra);
            cout << "1 = Aceptado | 2 = Rechazado: "; cin >> decision; limpiarEntrada();
            NodoObra* obra = carteras.buscarObra(idObra);
            if (!obra) {
                cout << "Obra no encontrada.\n";
                continue;
            }
            string estado = (decision == 1) ? "Aceptado" : "Rechazado";
            carteras.actualizarEstadoObra(idObra, estado);
            avlBitacora.insertar(ObraEvaluada(idObra, obra->titulo, estado));
            cout << "Obra evaluada como " << estado << " y registrada en AVL.\n";
        } else if (op == 2) {
            string ruta;
            cout << "Ruta del archivo JSON: "; getline(cin, ruta);
            cargarUsuariosDesdeJson(ruta, bstUsuarios, carteras);
        } else if (op == 3) {
            int id;
            cout << "ID de usuario a eliminar: "; cin >> id; limpiarEntrada();
            if (id == 100) {
                cout << "No se puede eliminar al administrador global.\n";
            } else if (bstUsuarios.eliminar(id)) {
                cout << "Usuario eliminado del BST.\n";
            } else {
                cout << "Usuario no encontrado.\n";
            }
        } else if (op == 4) {
            cout << "[BST Preorden]\n"; bstUsuarios.mostrarPreorden();
            cout << "[BST Inorden]\n"; bstUsuarios.mostrarInorden();
            cout << "[BST Postorden]\n"; bstUsuarios.mostrarPostorden();
        } else if (op == 5) {
            cout << "[AVL Preorden]\n"; avlBitacora.mostrarPreorden();
            cout << "[AVL Inorden]\n"; avlBitacora.mostrarInorden();
            cout << "[AVL Postorden]\n"; avlBitacora.mostrarPostorden();
        } else if (op == 6) {
            bstUsuarios.generarGrafico("bst_usuarios");
            carteras.generarGrafico("lista_de_listas");
            avlBitacora.generarGrafico("avl_bitacora");
        }
    }
}

} // namespace

int main() {
    ArbolUSuariosBST bstUsuarios;
    ListaDeListasCarteras carteras;
    ArbolAVLBitacora avlBitacora;

    // Administrador global requerido por el enunciado
    bstUsuarios.insertar(Usuario(100, "admin_sys", "pixeladmin@pixelart.org", "VD2026", "Administrador", 0));

    int opcion = -1;
    while (opcion != 0) {
        cout << "\n=== PIXELCANVAS PRO ===\n"
             << "1. Acceso / Acciones de Artista\n"
             << "2. Acceso Administrador\n"
             << "0. Salir\n"
             << "Seleccione una opcion: ";
        if (!(cin >> opcion)) {
            limpiarEntrada();
            continue;
        }
        limpiarEntrada();

        switch (opcion) {
            case 1:
                menuArtista(bstUsuarios, carteras);
                break;
            case 2:
                menuAdmin(bstUsuarios, carteras, avlBitacora);
                break;
            case 0:
                cout << "Saliendo de PixelCanvas Pro...\n";
                break;
            default:
                cout << "Opcion no valida.\n";
                break;
        }
    }

    return 0;
}