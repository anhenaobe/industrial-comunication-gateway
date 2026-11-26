# Diagramas del gateway

## PCB académica Rev. 1

```mermaid
flowchart LR
    VIN["Entrada nominal de 24 V CC"] --> EF["Fusible, protección de polaridad y TPS26620"]
    EF --> B3["Buck LMR36015 · 3,3 V"]
    EF --> B5["Buck LMR36015 · 5 V"]
    B3 --> MCU["STM32H723VET6"]
    MCU <-->|RMII y MDIO| ETH["1 × Ethernet 10/100 Mb/s · DP83826I"]
    MCU <-->|UART y control de dirección| RS["1 × RS-485 half-duplex · THVD1420"]
    MCU <-->|FDCAN| CAN["1 × CAN-FD · ATA6561"]
    DI["2 entradas digitales aisladas · ISO1212"] --> MCU
    MCU --> DO["2 salidas protegidas de lado bajo · BSP75N"]
    B5 -->|mando a 5 V| DO
```

Los retornos, la distribución de 3,3 V y las conexiones de campo se detallan en los [esquemas de la nota de aplicación](../application_notes/AN-IGW-001_Industrial_Gateway.pdf) y en los [entregables Rev. 1](../../deliverables/README.md).

## Banco PoC v0.2.0

```mermaid
flowchart LR
    TX["PC · script emisor"] --> USB["USB-UART"]
    USB --> A["MAX485 emisor"]
    A -->|Bus A/B| B["MAX485 receptor"]
    B -->|RO a 5 V| LV["WCMCU-0108 · B4 a A4"]
    LV -->|3,3 V · PG9| UART["NUCLEO-F429ZI · ISR USART6"]
    UART --> RB["Ring buffer"]
    RB --> PARSER["Parser · versión, longitud y CRC"]
    PARSER -->|Trama válida| FIFO["Cola de 4 tramas"]
    FIFO --> ETH["Ethernet UDP · GWUD"]
    ETH --> RX["PC · receptor UDP"]
```

La consola ST-LINK por USART3 muestra el diagnóstico. El firmware emite heartbeats UDP además de los datagramas `GWUD`. Consulte la [guía de reproducción](../../firmware/poc/README.md) y los [resultados](../proof_of_concept.md).
