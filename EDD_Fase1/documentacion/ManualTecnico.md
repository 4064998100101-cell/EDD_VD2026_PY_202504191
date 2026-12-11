# Documentación — PixelCanvas Pro (Fase 1)

**Universidad de San Carlos de Guatemala**  
**Facultad de Ingeniería — Escuela de Ciencias y Sistemas**  
**Curso:** Estructuras de Datos (0772) — Vacaciones Segundo Semestre 2026  
**Autor:** Santiago Benjamin Tzoc Ican  
**Carnet:** 202504191  
**Repositorio:** `EDD_VD2026_PY_202504191/EDD_Fase1`

---

# Parte I: Manual Técnico

## 1. Introducción y Objetivo del Sistema

**PixelCanvas Pro** es una plataforma de gestión, creación y catalogación de arte digital en formato *Pixel Art* desarrollada en **C++** sin utilizar librerías externas o contenedores estándar para su implementación interna. El sistema integra cuatro estructuras de datos no lineales y compuestas implementadas desde cero mediante punteros y asignación dinámica de memoria, conectadas con una interfaz web servida localmente por un servidor HTTP nativo en C++ y visualización gráfica en tiempo real mediante **Graphviz**.

## 2. Arquitectura General del Proyecto

El sistema se organiza en tres capas:

* **Capa de Estructuras de Datos (`C++17`):**
  * `ArbolBST.cpp`: Gestión jerárquica de usuarios y semáforo de actividad.
  * `ListaDeListas.cpp`: Gestión de carteras de artistas y sus sublistas de obras.
  * `MatrizDispersa.cpp`: Representación ortogonal por coordenadas de cada lienzo de píxeles.
  * `ArbolAVL.cpp`: Bitácora e historial balanceado de obras evaluadas por el administrador.
* **Capa de Servidor y API REST (`main.cpp`):**
  * Servidor HTTP implementado sobre sockets (`winsock2` / POSIX) en el puerto `8080`.
  * Expone endpoints JSON (`/api/login`, `/api/usuarios`, `/api/usuarios/eliminar`, `/api/obras`, `/api/obras/evaluar`, `/api/recorridos`, `/api/reportes`) y sirve los archivos estáticos (`index.html`, `styles.css`, `app.js` y reportes `.png`).
  * Incluye un analizador manual de JSON para la carga masiva de usuarios y la importación de capas de píxeles.
* **Capa de Presentación y Reportes (`HTML/CSS/JS` + `Graphviz`):**
  * Interfaz web con control de acceso por sesión y rol (`Administrador` y `Artista`).
  * Generación dinámica de archivos `.dot` compilados a `.png` mediante `dot -Tpng`.

### Estructura de Carpetas del Repositorio

```text
EDD_VD2026_PY_202504191/
└── EDD_Fase1/
    ├── backend/
    │   ├── main.cpp
    │   ├── ArbolBST.cpp
    │   ├── ArbolAVL.cpp
    │   ├── ListaDeListas.cpp
    │   └── MatrizDispersa.cpp
    ├── web/
    │   ├── index.html
    │   ├── styles.css
    │   └── app.js
    └── documentación/
        ├── Manual_Tecnico.md
        └── Manual_de_Usuario.md
```

## 3. Requisitos Técnicos y Compilación

* **Compilador:** `g++` con soporte para C++17 (MinGW-w64 en Windows o GCC en Linux).
* **Motor Gráfico:** Graphviz (`dot`) instalado y disponible en `PATH`.
* **Navegador Web:** Chrome, Edge o Firefox actualizado.

### Compilación y Ejecución (Windows)

```bat
g++ -std=c++17 main.cpp -o pixelcanvas.exe -lws2_32
pixelcanvas.exe
```

El servidor queda escuchando en `http://localhost:8080`.

## 4. Diseño e Implementación de Estructuras de Datos

### 4.1 Árbol Binario de Búsqueda (`ArbolUSuariosBST`)

Administra los usuarios del sistema (`Administrador` y `Artista`) ordenados por su identificador numérico (`id`).

* **Nodo (`NodoUsuarioBST`):** Contiene `Usuario dato` (`id`, `nombre`, `correo`, `contraseña`, `rol`, `cantidadObras`) y los punteros `izq` y `der`.
* **Operaciones principales:**
  * `insertar`: Inserción recursiva respetando el orden por `id` sin duplicados.
  * `buscar`: Búsqueda binaria por `id`.
  * `eliminar`: Eliminación recursiva contemplando hoja, un hijo y dos hijos (reemplazando por el sucesor inorden mínimo del subárbol derecho y protegiendo la cuenta administrativa global `ID: 100`).
  * `obtenerRecorridoJson`: Serializa los recorridos **Preorden**, **Inorden** y **Postorden** en formato JSON para su visualización tabular en el frontend.
* **Semáforo en Graphviz (`bst_usuarios.dot`):**
  * **Administrador:** Gris (`#90a4ae`, `Obras: N/A`).
  * **0 a 2 obras:** Amarillo (`#ffd54f`).
  * **3 a 5 obras:** Azul (`#42a5f5`).
  * **6 o más obras:** Verde (`#66bb6a`).

### 4.2 Lista de Listas (`ListaDeListasCarteras`)

Organiza la cartera de obras de cada artista mediante una estructura compuesta.

* **Cabecera Principal:** Lista **circular doblemente enlazada** (`NodoArtistaCabecera`) con punteros `siguiente` y `anterior`.
* **Lista Interna:** Cada cabecera mantiene `inicioObras` y `finObras` para una lista **doblemente enlazada** de nodos `NodoObra` (`idObra`, `titulo`, `estado` y `MatrizDispersa lienzo`).
* **Decisiones de diseño:**
  * Al agregar una obra, se registra automáticamente al artista si aún no existe en la lista circular y se actualiza su `cantidadObras` en el BST.
  * Al evaluar una obra (`Aceptado` o `Rechazado`), se conserva en la lista de listas actualizando su atributo `estado`.

### 4.3 Matriz Dispersa Ortogonal (`MatrizDispersa`)

Representa cada lienzo de *Pixel Art* guardando únicamente las celdas coloreadas en memoria.

* **Estructura ortogonal:** Nodo raíz, cabeceras ordenadas de filas y columnas doblemente enlazadas, y nodos `NodoPixel` (`fila`, `columna`, `color`) enlazados en cuatro direcciones (`arriba`, `abajo`, `izquierda`, `derecha`).
* **Decisiones de diseño:**
  * Insertar en una coordenada ya ocupada actualiza el `color` existente sin duplicar nodos.
  * En `generarGrafico` (`matriz_<idObra>.dot`), se alinean las filas con `rank=same` y se grafican tanto los píxeles como las celdas vacías del lienzo.

### 4.4 Árbol AVL (`ArbolAVLBitacora`)

Mantiene el historial y bitácora balanceada de todas las obras evaluadas por el administrador.

* **Nodo (`NodoAVL`):** Almacena `ObraEvaluada dato` (`idObra`, `nombre`, `estado`, `correo`), `int altura` y los punteros `izq` y `der`.
* **Factor de equilibrio y rotaciones:**
  $$FE(n) = \text{altura}(n.\text{der}) - \text{altura}(n.\text{izq})$$
  Aplica rotaciones simples y dobles cuando $|FE| > 1$ para conservar búsquedas e inserciones en $O(\log n)$, coloreando en verde los nodos aceptados y en rojo los rechazados en `avl_bitacora.dot`.

## 5. Endpoints de la API Interna

| Método | Ruta | Descripción | Estructura Principal |
| :--- | :--- | :--- | :--- |
| `POST` | `/api/login` | Autenticación de Administrador o Artista | `ArbolUSuariosBST` |
| `POST` | `/api/usuarios` | Registro individual o carga masiva JSON de usuarios | `ArbolUSuariosBST`, `ListaDeListasCarteras` |
| `POST` | `/api/usuarios/eliminar` | Eliminación de usuario por ID | `ArbolUSuariosBST` |
| `POST` | `/api/obras` | Registro de obra, carga de píxeles y generación de matriz | `ListaDeListasCarteras`, `MatrizDispersa` |
| `POST` | `/api/obras/evaluar` | Evaluación (`Aceptado` / `Rechazado`) y registro en bitácora | `ListaDeListasCarteras`, `ArbolAVLBitacora` |
| `GET` | `/api/recorridos` | Devuelve recorridos (`preorden`, `inorden`, `postorden`) en JSON | `ArbolUSuariosBST`, `ArbolAVLBitacora` |
| `GET` | `/api/reportes` | Regenera los reportes `.dot` y `.png` en Graphviz | Todas las estructuras |

---

# Parte II: Manual de Usuario

## 1. Inicio del Sistema

1. Asegúrese de tener **Graphviz** instalado en el sistema.
2. Inicie el ejecutable del servidor (`pixelcanvas.exe`).
3. Abra el navegador en `http://localhost:8080`.

## 2. Inicio de Sesión y Registro

Mientras no exista una sesión activa, solo estará accesible la pestaña **Inicio / Registro**.

* **Registro de Artista:** Complete `ID de Artista`, `Nombre Completo`, `Correo Electrónico` y `Contraseña`, luego presione **Crear Cuenta**.
* **Inicio de Sesión:** Ingrese sus credenciales y haga clic en **Iniciar Sesión**, o use **Ingresar como Administrador Global** (`pixeladmin@pixelart.org` / `VD2026`).

> **Captura de pantalla:**  
> `![Inicio de Sesión y Registro](screenshots/01_login_registro.png)`

## 3. Galería de Artista

Tras iniciar sesión como **Artista**, utilice la pestaña **Galería de Artista**:

1. Ingrese `ID del Artista`, `Nombre del Artista`, `ID de la Obra` y `Título de la Obra`.
2. Cargue un archivo `.json` o escriba el JSON de capas y píxeles (`fila`, `columna`, `color`).
3. Presione **Subir Obra y Generar Matriz** para guardar la obra y visualizar su matriz dispersa.

> **Captura de pantalla:**  
> `![Galería de Artista](screenshots/02_galeria_artista.png)`

## 4. Supervisión del Administrador

Al iniciar sesión como **Administrador**, acceda a **Supervisión Admin**:

* **Evaluación de Obras:** Escriba el `ID de Obra a Evaluar` y elija **Aceptar** o **Rechazar** para actualizar su estado y enviarla al Árbol AVL.
* **Gestión de Usuarios:** Registre o elimine usuarios por ID, o cargue un arreglo JSON de usuarios mediante **Carga Masiva**.

> **Captura de pantalla:**  
> `![Supervisión del Administrador](screenshots/03_supervision_admin.png)`

## 5. Reportes Gráficos y Recorridos

En **Reportes y Recorridos** puede consultar las estructuras y sus recorridos:

* **Reportes Graphviz:** Genere y visualice el **Árbol de Artistas (BST)**, **Inventario de Arte (Lista de Listas)**, **Bitácora de Arte (AVL)** o la **Matriz Dispersa** por ID de obra.
* **Recorridos en Tabla:** Seleccione el árbol (**AVL** o **BST**) y el recorrido (**Pre Orden**, **In Orden** o **Post Orden**) para ver los resultados en la tabla (`Id`, `Nombre`, `Correo`).

> **Capturas de pantalla:**  
> `![Reporte BST](screenshots/04_reporte_bst.png)`  
> `![Reporte Lista de Listas](screenshots/05_reporte_lista_listas.png)`  
> `![Reporte AVL](screenshots/06_reporte_avl.png)`  
> `![Reporte Matriz Dispersa](screenshots/07_reporte_matriz.png)`  
> `![Tabla de Recorridos](screenshots/08_recorridos_tabla.png)`