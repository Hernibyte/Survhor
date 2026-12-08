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
        └── Gamemodes/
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

- Namespaces
  - ?
- Modulos
  - ?
- Patrones principales
  - ?

#### Diagrama de los sistemas

- 

#### Gestion de escenas / Streaming de niveles

- 

---

### 4. Sistemas tecnicos principales

#### Camara

- Dynamic fixed camera (Camara fija dinamica)
- Dolly camera (Camara sobre rieles)
- 

#### Control del jugador

- Control tipo tanque
- Control moderno como alternativa
- Interaccion con objetos por proximidad
- Movimiento con inercia?

#### Inventario

- Capacidad limitada
- Tipos: Objetos claves, curativos, armas, de guardado, ...
- Combinacion de items
- 

#### Sistema de guardado

- Puntos especificos de guardado
- Formato de guardado?
- Proteccion contra corrupcion?
- Datos a guardar:
  - Configuracion grafica
  - ...

#### IA de enemigos

- Estados
  - Idle
- Percepcion
  - ?
- Pathfinding

#### Sistema de interaccion

- 

#### Gestion de recursos / items del mundo

- 

#### Audio

- 

#### UI/ HUD

-

#### Sistema de documentos / Notas

-

#### Iluminacion y atmosfera

-

#### Carga y streaming

-

---

### 5. Pipeline de assets

#### Formatos aceptados

- 

#### Converciones de nombres

-

#### Herramientas de importacion y validacion

-

#### Proceso de optimizacion

-

#### Control de versiones de assets

- Git LFS

---

### 6. Herramientas internas y editores

#### Herramientas custom que se van a necesitar

-

#### Prioridad de desarrollo de esas herramientas

- 

---

### 7. Rendimiento y optimizacion

#### Presupuestos de rendimiento

- 

#### Estrategias de optimizacion previstas

- 

#### Perfilado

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

- 

---

### 10. Riesgos tecnicos y dependecias

#### Lista de riesgos tecnicos

- 

#### Dependencias externas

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