# Manual de Usuario — PixelCanvas Pro (Fase 1)

**Universidad de San Carlos de Guatemala**  
**Facultad de Ingeniería — Escuela de Ciencias y Sistemas**  
**Curso:** Estructuras de Datos (0772) — Vacaciones Segundo Semestre 2026  
**Autor:** Santiago Benjamin Tzoc Ican  
**Carnet:** 202504191

---

## 1. Requisitos e Inicio del Sistema

1. Verifique tener **Graphviz** (`dot`) instalado en su equipo.
2. Ejecute el servidor en C++ desde la terminal en la carpeta del proyecto:
   ```bat
   pixelcanvas.exe
   ```
3. Abra su navegador web e ingrese a:
   ```text
   http://localhost:8080
   ```

---

## 2. Pantalla de Inicio de Sesión y Registro

Mientras no exista una sesión activa, únicamente se mostrarán y habilitarán los controles de **Inicio / Registro**.

### 2.1 Registro de Nuevo Artista
1. En el panel **¿Nuevo Artista? Regístrese**, complete los campos:
   * **ID de Artista:** Identificador numérico único (ejemplo: `50`).
   * **Nombre Completo:** Nombre o alias del artista (ejemplo: `carlos_p`).
   * **Correo Electrónico:** Correo del artista (ejemplo: `carlos_p@pixel.org`).
   * **Contraseña:** Clave de acceso.
2. Haga clic en **Crear Cuenta** para registrar al usuario en el sistema.

### 2.2 Inicio de Sesión
* **Cuenta de Artista:** Ingrese su correo y contraseña y presione **Iniciar Sesión**.
* **Administrador Global:** Haga clic en **Ingresar como Administrador Global** o ingrese manualmente:
  * **Correo:** `pixeladmin@pixelart.org`
  * **Contraseña:** `VD2026`

> **Captura de pantalla:**  
> `![Pantalla de Inicio de Sesión y Registro](screenshots/01_login_registro.png)`

---

## 3. Módulo de Artista — Galería y Carga de Obras

Al iniciar sesión como **Artista**, se habilitan las vistas **Galería de Artista** y **Reportes y Recorridos**, además del botón **Cerrar Sesión**.

### 3.1 Subir una Obra y Generar su Matriz Dispersa
1. Ingrese los datos de identificación:
   * **ID del Artista** y **Nombre del Artista**.
   * **ID de la Obra** (ejemplo: `ART-010`) y **Título de la Obra** (ejemplo: `Guernica`).
2. Seleccione un archivo `.json` con el botón de carga de archivo o pegue directamente el JSON de capas y píxeles (`fila`, `columna`, `color`):
   ```json
   [
     {
       "id_capa": 1,
       "pixeles": [
         { "fila": 0, "columna": 2, "color": "#FF0000" },
         { "fila": 0, "columna": 3, "color": "#FF0000" },
         { "fila": 1, "columna": 2, "color": "#00AA00" }
       ]
     }
   ]
   ```
3. Presione **Subir Obra y Generar Matriz** para guardar la obra en la cartera del artista y visualizar la imagen de su **Matriz Dispersa**.
4. Use **Limpiar** si desea vaciar los campos de la obra actual.

> **Captura de pantalla:**  
> `![Galería de Artista y Matriz Dispersa](screenshots/02_galeria_artista.png)`

---

## 4. Módulo de Administrador — Supervisión y Gestión

Al iniciar sesión con el rol de **Administrador**, se habilita la pestaña **Supervisión Admin**.

### 4.1 Gestión de Obras de Arte (Bitácora AVL)
1. Escriba el **ID de Obra a Evaluar**.
2. Seleccione **Aceptar** o **Rechazar**.
3. El estado de la obra se actualiza en la cartera y se registra en el **Árbol AVL** de bitácora.

### 4.2 Gestión de Usuarios y Carga Masiva (BST)
* **Registrar Usuario:** Complete `ID`, `Nombre`, `Correo`, `Contraseña` y `Rol` (`Artista` o `Administrador`) y haga clic en **Registrar**.
* **Eliminar Usuario:** Indique el `ID` numérico y presione **Eliminar** (el administrador global `ID: 100` permanece protegido).
* **Carga Masiva JSON:** Cargue un archivo `.json` o edite el arreglo de usuarios en el área de texto y presione **Carga Masiva** para insertar los registros en el BST.

> **Captura de pantalla:**  
> `![Panel de Supervisión del Administrador](screenshots/03_supervision_admin.png)`

---

## 5. Reportes Gráficos y Recorridos

En la pestaña **Reportes y Recorridos** puede inspeccionar las estructuras y sus recorridos:

### 5.1 Reportes Visuales con Graphviz
* **Árbol de Artistas (BST):** Muestra la estructura de usuarios con el semáforo de colores según la cantidad de obras.
* **Inventario de Arte (Lista de Listas):** Muestra las cabeceras de artistas y sus listas internas de obras.
* **Bitácora de Arte (AVL):** Muestra el historial balanceado de obras evaluadas y su factor de equilibrio (`FE`).
* **Generar / Ver Matriz:** Ingrese el **ID Obra para Matriz Dispersa** y haga clic en **Generar / Ver Matriz** para ver el lienzo ortogonal de esa obra.

> **Capturas de pantalla de reportes:**  
> `![Reporte BST](screenshots/04_reporte_bst.png)`  
> `![Reporte Lista de Listas](screenshots/05_reporte_lista_listas.png)`  
> `![Reporte AVL](screenshots/06_reporte_avl.png)`  
> `![Reporte Matriz Dispersa](screenshots/07_reporte_matriz.png)`

### 5.2 Recorridos de Estructuras en Tabla
1. Seleccione el árbol (**AVL** o **BST**).
2. Elija el tipo de recorrido (**Pre Orden**, **In Orden** o **Post Orden**).
3. Revise los resultados cargados en la tabla con las columnas **Id**, **Nombre** y **Correo**.

> **Captura de pantalla:**  
> `![Tabla de Recorridos AVL y BST](screenshots/08_recorridos_tabla.png)`
