# Resultados de la prueba de concepto

Banco aislado con NUCLEO-F429ZI, firmware v0.2.0, Zephyr 4.3.0, dos MAX485 y el traductor WCMCU-0108. USART6 recibe en PG9 a 115200 bit/s, 8N1. La placa usa `192.0.2.2/24` y el receptor del PC `192.0.2.1:4242`.

| Comprobación | Observación | Evidencia |
|---|---|---|
| Arranque y Ethernet, 17 de noviembre | LED y consola activos, enlace 100 Mb/s full-duplex según el MCU y heartbeats v0.2.0 recibidos por el PC. | [Registro del 17 de noviembre](figures/validation_2026-11-17.md) |
| Actividad del bus, 18 de noviembre | Tras conectar B4/A4, USART6 registró ráfagas de siete bytes `54 45 53 54 31 32 33` (`TEST123`). El analizador muestra transiciones en RO del MAX485 receptor, sin decodificación UART ni medida de amplitud. | [Capturas y extractos](figures/Evidencias_PoC_Gateway_2026-11-18.zip) |
| Reenvío RS-485 → UDP, 18 de noviembre | El receptor registró una primera trama válida y después las secuencias 10–19, todas con `TEST123` y `duplicate=False`. La secuencia 10 marcó discontinuidad y 11–19 fueron consecutivas. | [Capturas y extractos](figures/Evidencias_PoC_Gateway_2026-11-18.zip) |
| CRC alterado, 18 de noviembre | Se registró el envío de la secuencia 2 y su ausencia en la salida UDP capturada. Falta la traza del rechazo en el MCU vinculada al estímulo externo. | [Capturas y extractos](figures/Evidencias_PoC_Gateway_2026-11-18.zip) |
| Parser y codec | Las pruebas host cubren CRC, resincronización, secuencias y decodificación `GWUD`. El registro del 17 informa además de la autoprueba C en el MCU. | [Pruebas host](../scripts/tests) · [Registro del 17 de noviembre](figures/validation_2026-11-17.md) |

El registro del 17 describe el estado previo al cambio de canal del traductor, cuando se enviaron bytes desde el PC sin observar recepción por USART6. La evidencia del 18 actualiza ese estado y documenta el reenvío de tramas válidas. Las figuras de la [nota de aplicación](application_notes/AN-IGW-001_Industrial_Gateway.pdf) incluyen las capturas del analizador y del receptor.

- [Captura del analizador lógico](figures/capturas/03_Analizador_logico_UART.png) y [extractos de consola](figures/Registros_consola_extractos.txt).
- [Captura simultánea del transmisor y el receptor UDP](figures/capturas/04_Transmision_RS485_y_recepcion_UDP.png).

El ensayo cubre un trayecto unidireccional y una serie corta. Quedan pendientes la medición de latencia, el tráfico sostenido y la recuperación extremo a extremo ante desconexiones. CAN-FD, las E/S discretas, la alimentación de 24 V y la PCB académica quedan fuera del banco PoC.

[Reproducir el ensayo](../firmware/poc/README.md).
