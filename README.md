concepto:
  tenemos un archipielago con diversas islas, debemos llevar recursos a todas estas islas
  para hacer aquello, el objetivo de este proyecto es conectar las islas usando puentes, 
  - cada isla tiene una coordenada x,y (y un radio medio r)
  - informacion sobre cantidad de poblacion en cada isla
  - multiplicadores de costo segun el terreno cercano o requerido cruzar para llegar a la isla
el sistema termina computando una red de minimo costo de puentes conectando todo el archipielago

L_{max} describe una longitud maxima para un puente, 
habra un presupuesto maximo igualmente
- para verificar que prim == kruskal, se probara con presupuesto infinito

el costo para calcular un puente sera precio_base * distancia * factor_terreno
el costo total sera la suma de todos los puentes

requerimientos:
rf01: cargar mapas de archipielagos de archivos `.txt` o generar archipielagos aleatorios

rf02: ..

rf05: dibujar todo en `raylib`, en 2d con vista aerea, debe tener sliders para ajustar L_max, presupuesto, cambiar entre `prim` y `kruskal`, poder arrastrar islas, hacer click en un puente lo destruye para que el algoritmo reconstruya otro puente (de costo minimo) en otro lado

rf06: pasar todos los benchmarks



modulos:

- input     : toma la entrada por texto o genera un archipielago aleatorio
- modeling  : modela la informacion en structs
- analysis  : calcula ya sea con kruskal o prim puentes
- visualise : renderiza todo en raylib