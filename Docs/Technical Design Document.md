# Tachnical Design Document

Arquitectura el motor, herramientas, requisitos tecnicos, pipeline de assets, plataformas objetivo.

---

### 1. Informacion general

#### Nombre del proyecto

- Survhor

#### Version del documento

- 0.0.1

#### Fecha del documento

- 12/7/2026

#### Autores / Responsables tecnicos

- Hernan Gossa
- Iker Noya

#### Motor grafico

- Unreal Engine 5.8

#### Plataformas objetivo

- PC
- Others

#### Requisitos minimos y recomendados de hardware

- 
- 

---

### 2. Objetivos tecnicos y restricciones

#### Objetivo de rendimiento

- 60 fps
- Bajo uso de memoria
- Tiempos de carga cortos

#### Restricciones importantes

- Camara fija
- Inventario muy limitado

#### Prioridades tecnicas

- Estabilidad

---

### 3. Arquitecture general del proyecto

#### Estructuras de carpetas del proyecto
<!-- ├──  └──  │ --> 

```
Content/
└── Survhor/
    ├── Art/
    ├── Levels/
    └── Blueprints/
        ├── Characters/
        ├── Gamemodes/
        └── Inputs/
            ├── MappingContext/
            └── Actions/

Source/
└── Survhor/
    ├── Public/
    │   ├── Characters/
    │   ├── Sistems/
    │   ├── Components/
    │   └── IA/
    └── Private/
        ├── Characters/
        ├── Sistems/
        ├── Components/
        └── IA/
```

#### Organizacion del codigo 
<!-- namespaces, modulos, patrones principales: ECS, MVC, Singleton controledos, etc. -->

- Namespaces
  - ?
- Modulos
  - ?
- Patrones principales
  - ?

#### Diagrama de los sistemas 
<!-- Diagramas de alto nivel de los sistemas principales y como se comunican  -->

- 

#### Gestion de escenas / Streaming de niveles
<!--  -->

- 

---

### 4. Sistemas tecnicos principales

#### Camara
<!-- tipo de camara, transiciones, colisiones de camara, prioridad de tomas -->

- Dynamic fixed camera (Camara fija dinamica)
- Dolly camera (Camara sobre rieles)
- 

#### Control del jugador
<!-- Tank controls o control moderno, aceleracion, gravedad, deteccion de interactividad -->

- Control tipo tanque
- Control moderno como alternativa
- Interaccion con objetos por proximidad
- Movimiento con inercia?

#### Inventario
<!-- Capacidad limitada, tipos de objetos, stack, combinacion de items, UI tecnica -->

- Capacidad limitada
- Tipos: Objetos claves, curativos, armas, de guardado, ...
- Combinacion de items
- 

#### Sistema de guardado
<!-- Puntos de guardado, formato de save, que se guarda exactamente, proteccion contra corrupcion -->

- Puntos especificos de guardado
- Formato de guardado?
- Proteccion contra corrupcion?
- Datos a guardar:
  - Configuracion grafica
  - Inventario
  - Enemigos muertos
  - Vida del jugador
  - Vida de los enemigos

#### IA de enemigos
<!-- Estados (idle, patrol, chase, search, attack), percepcion (vision, oido), pathfinding -->
 <!-- no se si hace falta que haya audicion, hay que evaluar si es realmente necesario -->
- Estados
  - Idle
- Percepcion
  - ?
- Pathfinding

#### Sistema de interaccion
<!-- Raycast / triggers, prompts, uso de objetos en el mundo -->

- 

#### Gestion de recursos / items del mundo
<!-- Spawning, persistencia de objetos recogidos, estado de puertas/interruptores -->

- 

#### Audio
<!-- Gestor de audio 2D/3D, priooridades, mixers, sistema de tension (msucia dinamica simple) -->

- 

#### UI/ HUD
<!-- Inventario, mensajes, pantallas de estado, menus (incluyendo menu de pausa y de guardado) -->

-

#### Sistema de documentos / Notas
<!-- Lectura, almacenamiento y visualizacion de textores del lore -->

-

#### Iluminacion y atmosfera
<!-- Luces dinamicas vs estaticas, niebla, post-procesado, optimizaciones -->

-

#### Carga y streaming
<!-- Como se cargan las zonas, pre-carga, gestion de memoria -->

-

---

### 5. Pipeline de assets

#### Formatos aceptados
<!-- modelos, texturas, audio, animaciones -->

- 

#### Converciones de nombres
<!--  -->

-

#### Herramientas de importacion y validacion

-

#### Proceso de optimizacion
<!-- LODs, atlases, compresion -->

-

#### Control de versiones de assets

- Git LFS

---

### 6. Herramientas internas y editores

#### Herramientas custom que se van a necesitar
<!-- editor de camaras fiajes, colocador de items, editor de puntos de guardado, visualizador de IA -->

-

#### Prioridad de desarrollo de esas herramientas

- 

---

### 7. Rendimiento y optimizacion

#### Presupuestos de rendimiento
<!-- draw calls, memoria, CPU, GPU -->

- 

#### Estrategias de optimizacion previstas

- 

#### Perfilado
<!-- Que herramientas se usaran -->

- 

#### Objetivos de tamaño de build y tiempos de carga

- 

---

### 8. Guardado, persistencia y datos

#### Formato de los archivos de guardado

- 

#### Datos que se serializan

- 

#### Sistema de configuracion del jugador
<!-- opciones graficas, controles, etc. -->

- 

#### Localizacion

- 

---

### 9. Control de calidad tecnica

#### Pruebas automatizadas previstas

- 

#### Criterios de aceptacion tecnicos

- 

#### Gestion de bugs criticos
<!-- crashes, perdida de progreso, softlocks -->

- 

---

### 10. Riesgos tecnicos y dependecias

#### Lista de riesgos tecnicos
<!-- ej. el sistema de camara fija puede generar problemas de jugabilidad -->

- 

#### Dependencias externas
<!-- plugins, middleware, librerias -->

- 

#### Plan de mitigacion

- 

---

### 11. Anexos

#### Diagramas de flujo de sistemas complejos

- 

#### Pseudocodigo de sistemas criticos

- 

#### Referencias tecnicas

- 

#### Decisiones descartadas y por que

- 
