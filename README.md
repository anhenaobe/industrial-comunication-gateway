# Industrial Communication Gateway

<p align="center">
  <img src="docs/figures/pcb_rev1_front.png" alt="Cara superior de la PCB académica Rev. 1" width="48%">
  <img src="docs/figures/pcb_rev1_back.png" alt="Cara inferior de la PCB académica Rev. 1" width="48%">
</p>
<p align="center"><sub>Vistas CAD de la PCB académica Rev. 1. Fabricación y validación física pendientes.</sub></p>

Gateway académico que concentra señales y enlaces de campo y los conecta a una red Ethernet. La entrega incluye el **diseño electrónico Rev. 1** en Altium y una **prueba de concepto independiente v0.2.0** que demuestra el trayecto RS-485 → UDP en una NUCLEO-F429ZI con Zephyr.

## Diseño académico Rev. 1

| Bloque | Especificación de diseño |
|---|---|
| Procesamiento | STM32H723VET6 |
| Alimentación | 24 V CC nominales, protección principal TPS26620 y dos buck LMR36015 independientes de 3,3 V y 5 V |
| Red | 1 puerto Ethernet 10/100 Mb/s |
| Buses de campo | 1 puerto RS-485 half-duplex y 1 puerto CAN-FD |
| E/S discretas | 2 entradas digitales aisladas y 2 salidas digitales protegidas de lado bajo |
| PCB | Rev. 1 académica, dos capas de cobre |

- [Nota de aplicación AN-IGW-001 Rev. 1.1](docs/application_notes/AN-IGW-001_Industrial_Gateway.pdf) — circuitos, cálculos, esquemas, montaje y reproducción.
- [Presupuesto de potencia y trazabilidad](docs/hardware/power_budget.md) · [Diagrama vectorial](docs/figures/power_distribution_rev1.svg) · [§4.3 de AN-IGW-001, p. 5](docs/application_notes/AN-IGW-001_Industrial_Gateway.pdf#page=6).
- [Diagrama funcional](docs/figures/README.md#pcb-académica-rev-1) y [proyecto Altium Rev. 1](hardware/academic_rev1/README.md).
- [Entregables de hardware](deliverables/README.md) — esquemas PDF, BOM, Gerbers, taladros, Draftsman y modelos 3D.

## Prueba de concepto v0.2.0

La NUCLEO-F429ZI recibe tramas a través de dos MAX485 y un traductor de nivel. Zephyr 4.3.0 delimita la trama, verifica el CRC y reenvía su secuencia y payload por Ethernet UDP. El [diagrama del banco](docs/figures/README.md#banco-poc-v020) y la [guía de reproducción](firmware/poc/README.md) incluyen el cableado, la compilación, la programación y los comandos del PC.

El ensayo del 18 de noviembre de 2026 registró bytes `TEST123` en USART6 y diez tramas válidas consecutivas por UDP (secuencias 10–19). La prueba de CRC por software está registrada. En el ensayo externo se observó el envío de la trama alterada y su ausencia en la captura UDP, y queda pendiente correlacionar ese estímulo con un rechazo explícito del MCU. [Resultados y evidencias originales](docs/proof_of_concept.md).

## Alcance de validación

La evidencia física corresponde al banco NUCLEO-F429ZI. En la PCB académica quedan pendientes la puesta en marcha, la alimentación a 24 V, el arranque RMII, las interfaces de campo, las E/S y EMC. En la PoC quedan pendientes la medición de latencia, el tráfico sostenido y la recuperación extremo a extremo después de desconectar Ethernet. [Estado y limitaciones de Rev. 1](hardware/academic_rev1/README.md#estado-y-limitaciones).
