# Entregables de hardware Rev. 1

[Descargar el paquete Rev. 1](../gateway_entregables.zip). Extraer la carpeta completa y abrir `ALTIUM/Industrial_Gateway_Academic.PrjPcb` en Altium Designer. El paquete contiene el mismo PCB y los mismos cinco esquemáticos nativos que el proyecto del repositorio.

| Entregable | Acceso |
|---|---|
| Proyecto, PCB y librerías | [Archivos nativos](../hardware/academic_rev1/README.md) y carpeta `ALTIUM/` del ZIP |
| Esquemáticos | [PDF consolidado](Gateway_Schematics.pdf) y archivos nativos en `SCHEMATICS/` |
| Lista de materiales `Rev1_Assembly` | [CSV](BOM.csv) y planilla XLSX en `BOM/` |
| Fabricación de PCB | Gerbers y taladros en `GERBERS/Gerber_Files/` y `GERBERS/NC_Drill/` del ZIP |
| Plano Draftsman | [PDF de fabricación](PCB1_Fabrication_Rev1.pdf) y documento nativo en `DRAFTSMAN/` |
| Modelo 3D | STEP y PDF 3D en `3D/` |
| Informes Altium | [DRC y comparación de footprints en Markdown](altium_reports.md) |
| Nota de aplicación | [AN-IGW-001 Rev. 1.1](../docs/application_notes/AN-IGW-001_Industrial_Gateway.pdf) |

El contorno es de 97,075 × 69,300 mm, con dos capas de cobre. El taladrado archivado registra 274 PTH y 2 NPTH. El plano Draftsman describe el apilado guardado en CAD. El modelo 3D incluye representaciones aproximadas y faltan modelos identificables de algunos componentes. Para calificar la fabricación quedan pendientes la puesta en marcha eléctrica y las comprobaciones de apilado, impedancia y ajuste mecánico.

La BOM lista 60 grupos con 132 posiciones montadas y 8 DNP (C11, C20, C65, R6, R9, R34, R35 y R36). La descripción agrupada de C4–C6 y C13–C15 menciona 45 µF nominales para tres condensadores. Cada riel añade el cuarto condensador de 15 µF (C7 o C21), con 60 µF nominales por riel según el esquema y la nota.

Los 37 archivos de carga presentes coinciden con sus SHA-256 de `SHA256SUMS.txt`. El índice interno conserva dos entradas documentales ausentes del ZIP (`DELIVERY_MANIFEST.md` y `BOM/README.md`). Esta página presenta su contenido de consulta.
