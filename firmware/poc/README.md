# Reproducción de la PoC v0.2.0

El banco usa una NUCLEO-F429ZI (STM32F429ZIT6), Zephyr 4.3.0, dos módulos MAX485 de 5 V, un WCMCU-0108, un adaptador USB-UART y un PC con Ethernet. El [diagrama](../../docs/figures/README.md#banco-poc-v020), la [nota de aplicación](../../docs/application_notes/AN-IGW-001_Industrial_Gateway.pdf) y los [resultados](../../docs/proof_of_concept.md) documentan el montaje y el alcance del ensayo.

## Montaje

Cablear con el banco desenergizado. Usar tierra común en la cadena UART/MAX485, verificar las tensiones antes de conectar PG9 y mantener el bus A/B en los transceptores.

| Punto | Conexión |
|---|---|
| NUCLEO-F429ZI | USB ST-LINK en CN1 para alimentación, programación y consola USART3 por VCP. Ethernet en CN14. Revisar los puentes JP6/JP7 según la revisión de la placa. |
| Emisor | TX de USB-UART a DI del primer MAX485 con nivel compatible. VCC a 5 V y DE alto. Mantener /RE alto si RO queda sin uso. |
| Bus | A a A y B a B entre los dos MAX485. Verificar la rotulación y las terminaciones instaladas en los módulos. |
| Receptor | Segundo MAX485 a 5 V, DE bajo y /RE bajo. RO al canal B4 del WCMCU-0108. |
| Traductor | HV a 5 V, LV a 3,3 V y GND común. Si OE está expuesto y sin polarizar, llevarlo a nivel alto de 3,3 V. A4 va a PG9 (USART6 RX, CN10 pin 16 en MB1137). |
| Red aislada | NIC del PC en `192.0.2.1/24`, sin gateway. La placa usa `192.0.2.2/24` y envía a `192.0.2.1:4242`. Permitir UDP 4242 en el PC. |

[Manual de la NUCLEO-144 MB1137](https://www.st.com/resource/en/user_manual/um1974-stm32-nucleo144-boards-mb1137-stmicroelectronics.pdf).

## Compilar y programar

Instalar PlatformIO Core y conectar la Nucleo por ST-LINK. El [proyecto](platformio.ini) fija la plataforma STM32 19.5.0 y Zephyr 4.3.0. Desde la raíz del repositorio:

```powershell
pio run -d firmware/poc -e nucleo_f429zi_static
pio run -d firmware/poc -e nucleo_f429zi_static -t upload
pio device monitor -d firmware/poc -e nucleo_f429zi_static
```

Seleccionar el puerto ST-LINK VCP. La consola y el enlace serial del banco usan 115200 bit/s, 8N1. Tras reiniciar, buscar `Industrial Gateway PoC v0.2.0`, actividad de LED y consola, enlace e IPv4. La identificación de arranque se toma de [diagnostics.h](src/diagnostics.h). Los metadatos de proyecto CMake aún declaran 0.1.0 y se conservan como parte del firmware entregado.

El entorno `nucleo_f429zi_dhcp` requiere un servidor DHCP y un destino configurado explícitamente para enviar UDP. El [script nativo de Windows](build.ps1) compila ambos perfiles con los paquetes Zephyr, GNU Arm Embedded y DTC de PlatformIO. Con un entorno virtual activo que incluya west, CMake, Ninja y las dependencias de Zephyr, ejecutar desde la raíz:

```powershell
& .\firmware\poc\build.ps1 -Profile static -PythonEnv $env:VIRTUAL_ENV
```

Si PlatformIO usa otro directorio de paquetes, pasarlo con `-PackageRoot`. En un workspace west ya inicializado con Zephyr 4.3.0, también se puede usar:

```powershell
west build -b nucleo_f429zi/stm32f429xx firmware/poc -d firmware/poc/build-west-static -p always -- -DEXTRA_CONF_FILE=static.conf
west flash -d firmware/poc/build-west-static -r openocd
```

Para programar el ELF del script nativo estático con OpenOCD de PlatformIO en Windows:

```powershell
$pkg = "$env:USERPROFILE/.platformio/packages"
$elf = (Resolve-Path firmware/poc/build-static/zephyr/zephyr.elf).Path.Replace('\', '/')
& "$pkg/tool-openocd/bin/openocd.exe" -s "$pkg/tool-openocd/openocd/scripts" -f "$pkg/framework-zephyr/boards/st/nucleo_f429zi/support/openocd.cfg" -c "program {$elf} verify reset exit"
```

## Ejecutar el ensayo

Desde la raíz, instalar pyserial para el emisor e identificar los dos puertos. Dejar el receptor abierto en otra terminal y verificar que llegan heartbeats de la placa.

```powershell
python -m pip install pyserial==3.5
python -m serial.tools.list_ports
python scripts/poc_udp_receiver.py --bind 192.0.2.1 --port 4242
```

En otra terminal PowerShell, sustituir `COM12` por el puerto del USB-UART emisor. El puerto ST-LINK VCP sigue reservado a la consola.

```powershell
$port = "COM12"
python scripts/poc_rs485_sender.py --port $port --raw-test
python scripts/poc_rs485_sender.py --port $port --payload TEST123 --sequence 10 --repeat 10 --interval 0.2
python scripts/poc_rs485_sender.py --port $port --payload TEST123 --sequence 20 --corrupt-crc
python scripts/poc_rs485_sender.py --port $port --payload TEST123 --sequence 21
python -B -m unittest discover -s scripts/tests -v
```

En consola, buscar `hex=54 45 53 54 31 32 33` para la prueba de bytes. En el receptor, buscar `type=rs485` con secuencias 10–19 y payload `TEST123`. Para comprobar el rechazo externo durante una nueva ejecución, guardar el envío de 20, el diagnóstico `Frame rejected: CRC` del MCU y la recepción UDP de 21 con discontinuidad. La llegada se comprueba en la salida del receptor.

Si no hay bytes en consola, comprobar DE y /RE, A/B, GND común, B4/A4, OE y continuidad hasta PG9. Si hay bytes pero el PC aún no recibe UDP, comprobar enlace, IPv4, la NIC del PC, firewall y el puerto 4242. El receptor usa loopback si se omite `--bind`. Para recompilar tras cambiar la configuración Zephyr, limpiar el entorno seleccionado con `pio run -d firmware/poc -e nucleo_f429zi_static -t clean`.

## Trama y reenvío

La ISR de USART6 alimenta un ring buffer de 512 bytes. El hilo principal procesa los datos, descarta candidatos con cabecera o CRC inválido y permite la resincronización. El timeout de candidato es 100 ms.

| Campo serial | Codificación |
|---|---|
| SOF | `A5 5A` |
| Versión | `01` |
| Secuencia | uint32 big-endian, incremento modular |
| Longitud | uint16 big-endian, de 0 a 256 bytes |
| Payload | Bytes de datos, puede estar vacío |
| CRC | CRC-16/CCITT-FALSE big-endian (poly `0x1021`, init `0xFFFF`, sin reflexión, xorout `0`) |

El CRC cubre versión, secuencia, longitud y payload. El datagrama lleva `GWUD`, versión, flags, secuencia y longitud big-endian, y payload. El bit 0 marca duplicado y el bit 1 discontinuidad. La cola copia hasta cuatro tramas y descarta la más antigua si se llena. Los heartbeats UDP son mensajes de texto independientes. El protocolo puede consultarse en [frame.c](src/frame.c) y [poc_protocol.py](../../scripts/poc_protocol.py).
