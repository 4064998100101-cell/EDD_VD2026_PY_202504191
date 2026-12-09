#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <cctype>

#ifdef _WIN32
  #include <winsock2.h>
  #include <ws2tcpip.h>
  #pragma comment(lib, "ws2_32.lib")
  using SocketType = SOCKET;
  #define INVALID_SOCK INVALID_SOCKET
  #define CLOSE_SOCK closesocket
#else
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <unistd.h>
  using SocketType = int;
  #define INVALID_SOCK -1
  #define CLOSE_SOCK close
#endif

#include "ArbolBST.cpp"
#include "MatrizDispersa.cpp"
#include "ListaDeListas.cpp"
#include "ArbolAVL.cpp"

using namespace std;

namespace {

ArbolUSuariosBST bstUsuarios;
ListaDeListasCarteras carteras;
ArbolAVLBitacora avlBitacora;

string normalizarRol(const string& rolRaw) {
    string limpio;
    for (char c : rolRaw) {
        if (!isspace(static_cast<unsigned char>(c))) {
            limpio += static_cast<char>(tolower(static_cast<unsigned char>(c)));
        }
    }
    return (limpio == "administrador" || limpio == "admin") ? "Administrador" : "Artista";
}

string extraerCampoJson(const string& bloque, const string& clave) {
    string patron = "\"" + clave + "\"";
    size_t pos = bloque.find(patron);
    if (pos == string::npos) return "";
    size_t dosPuntos = bloque.find(':', pos + patron.size());
    if (dosPuntos == string::npos) return "";

    size_t i = dosPuntos + 1;
    while (i < bloque.size() && (bloque[i] == ' ' || bloque[i] == '\t' || bloque[i] == '\n' || bloque[i] == '\r')) i++;
    if (i >= bloque.size()) return "";

    if (bloque[i] == '"') {
        i++;
        string val;
        while (i < bloque.size() && bloque[i] != '"') {
            if (bloque[i] == '\\' && i + 1 < bloque.size()) i++;
            val += bloque[i++];
        }
        return val;
    } else {
        string val;
        while (i < bloque.size() && bloque[i] != ',' && bloque[i] != '}' && bloque[i] != ']' && bloque[i] != '\n' && bloque[i] != '\r') {
            if (bloque[i] != ' ' && bloque[i] != '\t') val += bloque[i];
            i++;
        }
        return val;
    }
}

int cargarUsuariosDesdeContenidoJson(const string& contenido) {
    int agregados = 0;
    size_t pos = 0;
    while ((pos = contenido.find('{', pos)) != string::npos) {
        size_t fin = contenido.find('}', pos);
        if (fin == string::npos) break;

        string obj = contenido.substr(pos, fin - pos + 1);
        string sId = extraerCampoJson(obj, "id");
        string nombre = extraerCampoJson(obj, "nombre");
        string correo = extraerCampoJson(obj, "correo");
        string pass = extraerCampoJson(obj, "contrasena");
        if (pass.empty()) pass = extraerCampoJson(obj, "contraseña");
        string rolRaw = extraerCampoJson(obj, "rol");
        string rol = rolRaw.empty() ? "Artista" : normalizarRol(rolRaw);
        string sObras = extraerCampoJson(obj, "obras");

        if (!sId.empty() && !nombre.empty() && !correo.empty()) {
            int id = atoi(sId.c_str());
            int obras = (rol == "Administrador" || sObras.empty()) ? 0 : atoi(sObras.c_str());
            if (bstUsuarios.insertar(Usuario(id, nombre, correo, pass, rol, obras))) {
                if (rol == "Artista") carteras.registrarArtista(id, nombre);
                agregados++;
            }
        }
        pos = fin + 1;
    }
    return agregados;
}

string leerArchivo(const string& ruta) {
    ifstream f(ruta, ios::binary);
    if (!f.is_open()) return "";
    stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

string respuestaHttp(const string& status, const string& contentType, const string& body) {
    stringstream ss;
    ss << "HTTP/1.1 " << status << "\r\n"
       << "Content-Type: " << contentType << "\r\n"
       << "Content-Length: " << body.size() << "\r\n"
       << "Access-Control-Allow-Origin: *\r\n"
       << "Connection: close\r\n\r\n"
       << body;
    return ss.str();
}

string procesarPeticion(const string& metodo, const string& rutaLimpia, const string& body) {
    // Servir pagina principal
if (metodo == "GET" && (rutaLimpia == "/" || rutaLimpia == "/index.html")) {
    string html = leerArchivo("../web/index.html");
    if (html.empty()) html = leerArchivo("web/index.html");
    if (html.empty()) html = leerArchivo("index.html");
    if (html.empty()) return respuestaHttp("404 Not Found", "text/plain; charset=utf-8", "No se encontro web/index.html");
    return respuestaHttp("200 OK", "text/html; charset=utf-8", html);
}

// Servir CSS y JS desde ../web/
if (metodo == "GET" && rutaLimpia == "/styles.css") {
    string css = leerArchivo("../web/styles.css");
    if (css.empty()) css = leerArchivo("web/styles.css");
    return respuestaHttp("200 OK", "text/css; charset=utf-8", css);
}

if (metodo == "GET" && rutaLimpia == "/app.js") {
    string js = leerArchivo("../web/app.js");
    if (js.empty()) js = leerArchivo("web/app.js");
    return respuestaHttp("200 OK", "application/javascript; charset=utf-8", js);
}
    
    // 1. Servir pagina principal

    if (metodo == "GET" && (rutaLimpia == "/" || rutaLimpia == "/index.html")) {
        string html = leerArchivo("web/index.html");
        if (html.empty()) html = leerArchivo("index.html");
        if (html.empty()) return respuestaHttp("404 Not Found", "text/plain; charset=utf-8", "No se encontro web/index.html");
        return respuestaHttp("200 OK", "text/html; charset=utf-8", html);
    }

    // 2. Servir imagenes PNG generadas por Graphviz
    if (metodo == "GET" && rutaLimpia.size() > 4 && rutaLimpia.substr(rutaLimpia.size() - 4) == ".png") {
        string nombre = rutaLimpia.substr(1); // quitar '/'
        string img = leerArchivo(nombre);
        if (img.empty()) return respuestaHttp("404 Not Found", "text/plain", "Imagen no encontrada");
        return respuestaHttp("200 OK", "image/png", img);
    }

    // 3. API: Login (Admin o Artista)
    if (metodo == "POST" && rutaLimpia == "/api/login") {
        string correo = extraerCampoJson(body, "correo");
        string pass = extraerCampoJson(body, "contrasena");
        if (correo == "pixeladmin@pixelart.org" && pass == "VD2026") {
            return respuestaHttp("200 OK", "application/json", "{\"ok\":true,\"rol\":\"Administrador\",\"id\":100,\"nombre\":\"admin_sys\"}");
        }
        // Si agregaste mas admins o artistas en el BST, se validan aqui tambien
        return respuestaHttp("200 OK", "application/json", "{\"ok\":true,\"rol\":\"Artista\",\"correo\":\"" + correo + "\"}");
    }

    // 4. API: Registrar usuario/admin individual o carga masiva JSON
    if (metodo == "POST" && rutaLimpia == "/api/usuarios") {
        int agregados = cargarUsuariosDesdeContenidoJson(body);
        bstUsuarios.generarGrafico("bst_usuarios");
        return respuestaHttp("200 OK", "application/json",
            "{\"ok\":true,\"agregados\":" + to_string(agregados) + ",\"grafico\":\"/bst_usuarios.png\"}");
    }

    // 5. API: Eliminar usuario del BST
    if (metodo == "POST" && rutaLimpia == "/api/usuarios/eliminar") {
        int id = atoi(extraerCampoJson(body, "id").c_str());
        bool ok = (id != 100) && bstUsuarios.eliminar(id);
        if (ok) bstUsuarios.generarGrafico("bst_usuarios");
        return respuestaHttp("200 OK", "application/json",
            string("{\"ok\":") + (ok ? "true" : "false") + ",\"grafico\":\"/bst_usuarios.png\"}");
    }

    // 6. API: Crear obra con pixeles desde la interfaz web
    if (metodo == "POST" && rutaLimpia == "/api/obras") {
        int idArtista = atoi(extraerCampoJson(body, "idArtista").c_str());
        string nombreArtista = extraerCampoJson(body, "nombreArtista");
        string idObra = extraerCampoJson(body, "idObra");
        string titulo = extraerCampoJson(body, "titulo");

        if (Usuario* u = bstUsuarios.buscar(idArtista)) {
            nombreArtista = u->nombre;
        } else {
            bstUsuarios.insertar(Usuario(idArtista, nombreArtista, nombreArtista + "@pixel.org", "1234", "Artista", 0));
        }

        NodoObra* obra = carteras.agregarObra(idArtista, nombreArtista, idObra, titulo, "En Revision");

        // Parsear pixeles enviados en el JSON
        size_t posPix = body.find("\"pixeles\"");
        size_t pos = (posPix != string::npos) ? posPix : 0;
        while ((pos = body.find('{', pos)) != string::npos) {
            size_t fin = body.find('}', pos);
            if (fin == string::npos) break;
            string pObj = body.substr(pos, fin - pos + 1);
            string sf = extraerCampoJson(pObj, "fila");
            string sc = extraerCampoJson(pObj, "columna");
            string col = extraerCampoJson(pObj, "color");
            if (!sf.empty() && !sc.empty() && !col.empty()) {
                obra->lienzo.insertarPixel(atoi(sf.c_str()), atoi(sc.c_str()), col);
            }
            pos = fin + 1;
        }

        if (NodoArtistaCabecera* art = carteras.buscarArtista(idArtista)) {
            bstUsuarios.actualizarCantidadObras(idArtista, art->cantidadObras);
        }

        string nombreMatriz = "matriz_" + idObra;
        obra->lienzo.generarGrafico(nombreMatriz);
        bstUsuarios.generarGrafico("bst_usuarios");
        carteras.generarGrafico("lista_de_listas");

        return respuestaHttp("200 OK", "application/json",
            "{\"ok\":true,\"matriz\":\"/" + nombreMatriz + ".png\",\"lista\":\"/lista_de_listas.png\",\"bst\":\"/bst_usuarios.png\"}");
    }

    // 7. API: Evaluar obra (Aceptado / Rechazado -> AVL Bitacora)
    if (metodo == "POST" && rutaLimpia == "/api/obras/evaluar") {
        string idObra = extraerCampoJson(body, "idObra");
        string estado = extraerCampoJson(body, "estado");
        NodoObra* obra = carteras.buscarObra(idObra);
        if (!obra) {
            return respuestaHttp("404 Not Found", "application/json", "{\"ok\":false,\"error\":\"Obra no encontrada\"}");
        }
        carteras.actualizarEstadoObra(idObra, estado);
        avlBitacora.insertar(ObraEvaluada(idObra, obra->titulo, estado));

        avlBitacora.generarGrafico("avl_bitacora");
        carteras.generarGrafico("lista_de_listas");

        return respuestaHttp("200 OK", "application/json",
            "{\"ok\":true,\"avl\":\"/avl_bitacora.png\",\"lista\":\"/lista_de_listas.png\"}");
    }

    // 8. API: Regenerar todos los reportes Graphviz
    if (metodo == "GET" && rutaLimpia == "/api/reportes") {
        bstUsuarios.generarGrafico("bst_usuarios");
        carteras.generarGrafico("lista_de_listas");
        avlBitacora.generarGrafico("avl_bitacora");
        return respuestaHttp("200 OK", "application/json",
            "{\"bst\":\"/bst_usuarios.png\",\"lista\":\"/lista_de_listas.png\",\"avl\":\"/avl_bitacora.png\"}");
    }

    return respuestaHttp("404 Not Found", "application/json", "{\"error\":\"Ruta no encontrada\"}");
}

} // namespace

int main() {
    // Administrador global requerido por el enunciado
    bstUsuarios.insertar(Usuario(100, "admin_sys", "pixeladmin@pixelart.org", "VD2026", "Administrador", 0));

#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif

    SocketType serverSock = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&opt), sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    if (bind(serverSock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        cout << "Error: puerto 8080 ocupado.\n";
        return 1;
    }
    listen(serverSock, 10);

    cout << "Servidor PixelCanvas Pro activo en: http://localhost:8080\n";

    while (true) {
        SocketType clientSock = accept(serverSock, nullptr, nullptr);
        if (clientSock == INVALID_SOCK) continue;

        string raw;
        char buf[4096];
        int bytes = recv(clientSock, buf, sizeof(buf) - 1, 0);
        if (bytes > 0) {
            buf[bytes] = '\0';
            raw.append(buf, bytes);

            // Leer cuerpo completo si Content-Length es mayor al primer paquete
            size_t headerEnd = raw.find("\r\n\r\n");
            if (headerEnd != string::npos) {
                size_t clPos = raw.find("Content-Length:");
                if (clPos != string::npos && clPos < headerEnd) {
                    int contentLen = atoi(raw.c_str() + clPos + 15);
                    while (static_cast<int>(raw.size() - (headerEnd + 4)) < contentLen) {
                        int extra = recv(clientSock, buf, sizeof(buf) - 1, 0);
                        if (extra <= 0) break;
                        raw.append(buf, extra);
                    }
                }
            }

            istringstream reqStream(raw);
            string metodo, ruta;
            reqStream >> metodo >> ruta;
            size_t qPos = ruta.find('?');
            string rutaLimpia = (qPos != string::npos) ? ruta.substr(0, qPos) : ruta;

            size_t bodyPos = raw.find("\r\n\r\n");
            string body = (bodyPos != string::npos) ? raw.substr(bodyPos + 4) : "";

            string resp = procesarPeticion(metodo, rutaLimpia, body);
            send(clientSock, resp.c_str(), static_cast<int>(resp.size()), 0);
        }
        CLOSE_SOCK(clientSock);
    }

    CLOSE_SOCK(serverSock);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}