# Hardware académico Rev. 1

El proyecto Altium Rev. 1 integra el STM32H723VET6 y las interfaces del [diagrama funcional](../../docs/figures/README.md#pcb-académica-rev-1). Para revisar el diseño, consulte la [nota de aplicación Rev. 1.1](../../docs/application_notes/AN-IGW-001_Industrial_Gateway.pdf) y los [entregables de Rev. 1](../../deliverables/README.md).

- [Proyecto Altium](Industrial_Gateway_Academic.PrjPcb) y [PCB de dos capas](PCB1.PcbDoc).
- Esquemáticos nativos: [jerarquía](TopLevel.SchDoc), [alimentación](Power.SchDoc), [MCU](MCU.SchDoc), [comunicaciones](Ethernet.SchDoc) y [E/S de campo](Field_IO.SchDoc).
- [BOM nativa](Industrial_Gateway_Academic.BomDoc) y [bibliotecas](libraries). Para abrir el proyecto con las dependencias y las salidas de fabricación en su estructura de entrega, extraiga el [paquete Rev. 1](../../gateway_entregables.zip) completo y abra el proyecto ubicado en `ALTIUM/` desde Altium Designer.

## Estado y limitaciones

La PCB se conserva como diseño académico sin validación física. Se entregan los archivos de fabricación y el DRC archivado, con el alcance documentado en los [informes de Altium](../../deliverables/altium_reports.md). La variante `Rev1_Assembly` tiene 140 posiciones, 132 montadas y 8 DNP.

La nota identifica una condición de arranque pendiente. El DP83826I arranca en MII con la configuración guardada de ModeSelect, mientras el circuito conecta RMII. Queda pendiente comprobar la selección de RMII por MDIO y la referencia de 50 MHz en Rev. 1. La prueba física de Ethernet se hizo con el PHY de la NUCLEO-F429ZI. También quedan pendientes alimentación, CAN-FD, E/S, retornos, EMC y calificación de fabricación.

Los directorios de respaldo, las bibliotecas archivadas y las [evidencias de ingeniería](../../docs/hardware/evidence/README.md) conservan el historial del diseño CAD.
