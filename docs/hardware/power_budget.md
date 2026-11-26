# Presupuesto de potencia de Rev. 1

Este presupuesto estima el consumo en régimen permanente de la PCB académica. Las cifras combinan datos de fabricante y asignaciones de ingeniería. Los máximos de ficha se aplican a sus condiciones de ensayo y las reservas son márgenes del presupuesto. La frecuencia de operación, el consumo y la eficiencia de la PCB quedan pendientes de medición. Consulte la [sección 4.3 de AN-IGW-001](../application_notes/AN-IGW-001_Industrial_Gateway.pdf#page=6) y el [diagrama vectorial](../figures/power_distribution_rev1.svg).

## Distribución y asignaciones

J1 alimenta F1, D1 y U1. D2 deriva transitorios en la entrada. La salida protegida de U1 alimenta los dos LMR36015FBRNXR, U2 para 3,3 V y U3 para 5 V. El VCC y el VIO de U7 pertenecen a rieles distintos. Las entradas de campo de U8 retornan por `FIELD_COM`. J5 lleva la alimentación externa de las salidas y comparte GND con la electrónica. [BOM de montaje](../../deliverables/BOM.csv) · [Conectividad compilada](evidence/final_closure_rev1/final_compiled_nets.json).

| Riel | Elemento | Asignación (mA) | Potencia (mW) | Base y condición |
|---|---|---:|---:|---|
| 3,3 V | U4 · STM32H723VET6 | 430 | 1.419 | 220 mA típicos y 430 mA máximos por caracterización a $T_j=105\ ^\circ\mathrm{C}$ en la fila de 550 MHz, VOS0 con `CPU_FREQ_BOOST`, periféricos habilitados, datos en DTCM y código en flash con caché activa. [ST DS13313 Rev. 5, tabla 21, p. 99](https://www.st.com/resource/en/datasheet/stm32h723ve.pdf#page=99). |
| 3,3 V | U5 · DP83826IRHBR | 70 | 231 | RMII líder, 100BASE-TX, tráfico al 100 %, paquetes de 1.518 bytes y cable de 150 m. A 3,3 V, VDDA suma 44 típ. / 55 máx. y VDDIO 11 típ. / 15 máx., en mA. La suma es 55 típ. / 70 máx. para esa condición. El modelo presupone RMII operativo. [TI SNLS647I, §7.5, pp. 12–13](https://www.ti.com/lit/ds/symlink/dp83826i.pdf#page=12). |
| 3,3 V | U6 · THVD1420DR | 70 | 231 | Provisión para transmisión con carga. TI caracteriza $I_{CC}$ sin carga en 1,5 mA típ. y 1,8 mA máx. a 3,6 V con driver y receptor habilitados. La fila $V_{OD}$ usa 54 Ω y 50 pF. Como comprobación de orden de magnitud, $3{,}3/54=61{,}1$ mA para un puente resistivo ideal antes de sumar la polarización. Los 70 mA son una asignación de régimen, con una condición de cortocircuito separada en la ficha. [TI SLLSF78B, §5.7, pp. 6–7](https://www.ti.com/lit/ds/symlink/thvd1400.pdf#page=6). |
| 3,3 V | Y1/Y2 · KC2016Z25.0000C15XXK | 20 | 66 | 10 mA de provisión por reloj. Kyocera especifica hasta 7,3 mA sin carga para $2{,}8<V_{CC}\le3{,}63$ V. La provisión contempla la carga de salida como margen de ingeniería. [Kyocera, §4, fila $I_{CC}$, p. 3 del PDF](../../hardware/academic_rev1/libraries/sources/electrical_closure/KC2016Z25.0000C15XXK_e.pdf#page=3). |
| 3,3 V | U8 · ISO1212DBQR, VCC1 | 2 | 6,6 | Redondeo de 1,9 mA máx. para el dispositivo de dos canales, con 1,2 mA típ. y EN a VCC1. [TI SLLSEY7G, §5.9, fila $I_{CC1}$, p. 10](https://www.ti.com/lit/ds/symlink/iso1212.pdf#page=10). |
| 3,3 V | U7 · ATA6561-GAQW, VIO | 0,5 | 1,65 | 0,35 mA típ. y 0,50 mA máx. en dominante, TXD a 0 V. [Microchip DS20005991B, §2.0, fila $I_{IO\_rdom}$, p. 10](https://ww1.microchip.com/downloads/aemDocuments/documents/OTH/ProductDocuments/DataSheets/20005991B.pdf#page=10). |
| 3,3 V | Lógica y pasivos auxiliares | 10 | 33 | Provisión agrupada de ingeniería, incluido el mando GPIO de los dos NPN. |
| **3,3 V** | **Subtotal de componentes** | **602,5** | **1.988,25** | |
| 3,3 V | Reserva hasta 700 mA | 97,5 | 321,75 | Margen del presupuesto del riel. |
| 5 V | U7 · ATA6561-GAQW, VCC | 70 | 350 | 50 mA típ. y 70 mA máx. en modo normal dominante, TXD a 0 V. La tabla usa VCC de 4,5–5,5 V, VIO de 2,8–5,5 V, $R_L=60$ Ω, $C_L=100$ pF y $T_{vJ}$ de −40 a 150 °C. [Microchip DS20005991B, §2.0, fila $I_{VCC\_dom}$, p. 10](https://ww1.microchip.com/downloads/aemDocuments/documents/OTH/ProductDocuments/DataSheets/20005991B.pdf#page=10). |
| 5 V | Q1–Q4 y U10/U11 · mando de DO | 9 | 45 | Dos etapas activas, con 2 × 4,27 mA aproximados antes del redondeo. [Cálculo del mando](#mando-de-las-salidas-digitales). |
| 5 V | Pasivos auxiliares | 1 | 5 | Provisión agrupada de ingeniería. |
| **5 V** | **Subtotal de componentes** | **80** | **400** | |
| 5 V | Reserva hasta 100 mA | 20 | 100 | Margen del presupuesto del riel. |
| — | T1 · HX1188FNL y J2 · SS-7188S-A-NF | 0 | 0 | Sin riel de CC propio. El presupuesto del PHY cubre la energía de señal y sus pérdidas. [Plano de Pulse, rev. B](../../hardware/academic_rev1/libraries/sources/electrical_closure/HX1188FNL.pdf) · [Plano de Cinch](../../hardware/academic_rev1/libraries/sources/electrical_closure/SS-7188S-A-NF_drawing.pdf). |

La potencia de cada fila se calcula con $P\;(\mathrm{mW})=V\;(\mathrm{V})\,I\;(\mathrm{mA})$. Los subtotales de 1.988,25 y 400 mW dan **2,38825 W asignados**. El presupuesto conserva **2,81 W** $(3{,}3\cdot0{,}7+5\cdot0{,}1)$ y **0,42175 W** de reserva $(321{,}75+100\ \mathrm{mW})$, aproximadamente el 15 % del presupuesto de rieles.

## Mando de las salidas digitales

Con GPIO alto, Q1 o Q3 (MMBT3904-7-F) baja la compuerta de Q2 o Q4 (DMP2035U-7) a través de R25 o R28 (100 Ω). El PMOS aplica 5 V a IN de U10 o U11 (BSP75NTA). R26/R29 polarizan la compuerta desde 5 V (4,7 kΩ). R27/R31 descargan IN a GND (2,49 kΩ). La base del NPN recibe corriente por R32/R33 (4,7 kΩ), del lado de 3,3 V, con R24/R30 (10 kΩ) de pull-down del GPIO. [Conectividad compilada](evidence/final_closure_rev1/final_compiled_nets.json) · [BOM](../../deliverables/BOM.csv).

Por canal a 5 V, la ficha del BSP75N da 0,7 mA típicos y 1,2 mA máximos en IN a 25 °C. El resistor de 2,49 kΩ aporta $5/2490=2{,}01$ mA. Para la asignación se toma $5/4700=1{,}06$ mA en el camino de compuerta y colector, despreciando los 100 Ω y la caída del NPN. Con los 100 Ω nominales y sin la caída del NPN, esa rama resulta en $5/(4700+100)=1{,}04$ mA. La aproximación de presupuesto da $1{,}2+2{,}01+1{,}06\approx4{,}27$ mA por canal. El presupuesto asigna 9 mA para ambos. El cálculo es estático y el consumo dinámico depende de la conmutación. [BSP75N DS33016 Rev. 7-2, tabla Electrical Characteristics, $I_{IN}$, p. 4](../../hardware/academic_rev1/libraries/sources/bsp75n_closure/BSP75N.pdf#page=4) · [MMBT3904 DS30036 Rev. 27-2, filas $V_{CE(sat)}$ y $V_{BE(sat)}$, p. 4](../../hardware/academic_rev1/libraries/sources/autonomous_closure/MMBT3904.pdf#page=4) · [DMP2035U DS31830 Rev. 11-2, filas $R_{DS(on)}$ y $Q_g$, p. 2](../../hardware/academic_rev1/libraries/sources/autonomous_closure/DMP2035U.pdf#page=2).

## Corriente en J1 y arranque

Para cada tensión $V_{J1}$, sea $P_r$ la potencia de los rieles (2,38825 W con componentes o 2,81 W con reserva). El modelo usa eficiencia agregada $\eta=0{,}75$, caída $V_D=0{,}6$ V en D1, $R=0{,}8$ Ω para U1 en caliente y $I_q=0{,}482$ mA. El valor de $\eta$ es una hipótesis de trabajo para ambos LMR36015 en FPWM. La caída y la resistencia son valores del modelo. Para U1, TI especifica 343 µA típicos y 482 µA máximos de $I_{Q(ON)}$ con SHDN a 2 V en las condiciones de su tabla. [TI LMR36015 SNVSB49D, §§7 y 9](https://www.ti.com/lit/ds/symlink/lmr36015.pdf) · [Vishay 88987, tabla Primary Electrical Characteristics, p. 2](../../hardware/academic_rev1/libraries/sources/SS3P6L_88987.pdf#page=2) · [TI TPS2662x SLVSDT4F, §7.5, pp. 6–7](../../hardware/academic_rev1/libraries/sources/tps26620/tps2662.pdf#page=6).

La corriente $I_b$ es la que cruza la resistencia de paso hacia los bucks. Se usa la raíz menor y se suma la polarización para estimar la corriente en J1:

$$
\begin{aligned}
(V_{J1}-V_D-RI_b)I_b &= P_r/\eta, \\
I_b &= \frac{2P_r/\eta}{V_{J1}-V_D+\sqrt{(V_{J1}-V_D)^2-4R P_r/\eta}}, \\
I_{J1} &= I_b+I_q .
\end{aligned}
$$

| Entrada J1 (V) | Componentes (mA, aprox.) | Con reserva (mA, aprox.) |
|---:|---:|---:|
| 18 | 185 | 218 |
| 24 | 137 | 161 |
| 30 | 109 | 128 |

A 24 V y con la asignación a componentes, $24I_{J1}\approx3{,}29$ W, $P_r(1/\eta-1)\approx0{,}80$ W en los bucks y $24I_{J1}-P_r/\eta\approx0{,}11$ W en la protección según el modelo. La aproximación ideal de 208 mA para 2,81 W a 18 V omite D1, la resistencia de paso y la polarización. La comparación con el ajuste nominal de U1 de 0,499 A, calculado con R2 = 13,3 kΩ, se limita al régimen y las hipótesis indicadas. [TI TPS2662x SLVSDT4F, §7.5 y ecuación 3](../../hardware/academic_rev1/libraries/sources/tps26620/tps2662.pdf).

El arranque conserva el cálculo de la nota. Con C3 = 10 nF, ganancia típica de 24,6 V/V y corriente típica de 1,98 µA, la pendiente resulta en 4,87 V/ms. La carga ideal inicial de los 19,68 µF nominales posteriores a U1 consume aproximadamente 96 mA. Los valores históricos de 105 mA típicos y 141 mA en el escenario rápido usan 21,648 µF de cota, con pendientes distintas. El valor histórico de 359 mA añade 218 mA de régimen al escenario rápido como estimación preliminar de margen. La carga efectiva, el inicio de conmutación de los bucks y la impedancia de entrada requieren caracterización para estimar el pico real. [TI SLVSDT4F, control de rampa dVdT, p. 18](../../hardware/academic_rev1/libraries/sources/tps26620/tps2662.pdf#page=18) · [Cálculos históricos del TPS26620](evidence/tps26620/calculations.json).

## Alimentación de campo

- **Entradas digitales.** Para 562 Ω de `RSENSE`, TI da 2,25 mA típicos por canal activo mediante la ecuación 1. Con dos señales a 24 V, la estimación desde el campo es $2\cdot24\cdot2{,}25\ \mathrm{mA}=0{,}108$ W. Las filas de límite de entrada en §5.9 indican condiciones específicas de tensión, resistencia y temperatura. El consumo de VCC1 se cuenta en 3,3 V. [TI SLLSEY7G, §5.9 y §8.2.1.2.1, ecuación 1](https://www.ti.com/lit/ds/symlink/iso1212.pdf#page=21).
- **Salidas digitales.** J5.1 entrega `DO_EXT_PLUS` a las cargas por J6/J7. La corriente retorna por los drains de U10/U11 y GND. La potencia demandada a la fuente de campo es $V_{\mathrm{campo}}(I_{DO1}+I_{DO2})$. El presupuesto de J1 solo asigna el mando. [Conectividad compilada](evidence/final_closure_rev1/final_compiled_nets.json).

## Relación con los registros históricos

- El cierre eléctrico anterior daba 619,2 mA a 3,3 V y 83,4 mA a 5 V. Su cálculo del RS-485 usaba 60 + 1,8 mA y el de VCC1 usaba 1,9 mA. La asignación aprobada usa 70 y 2 mA, respectivamente, baja la provisión auxiliar de 3,3 V de 35 a 10 mA y mantiene 20 mA para los dos relojes. El subtotal vigente es 602,5 mA. [Cálculos históricos](evidence/electrical_closure/electrical_calculations.json) · [Derivación histórica de rieles](evidence/electrical_closure/review_decisions.py#L121-L128).
- El cálculo histórico de 5 V correspondía al traductor SN74LVC2T45, con 2,4 mA de entradas BSP75N, 1 mA de pull-downs de 10 kΩ y 10 mA de conmutación y auxiliares, además de 70 mA de CAN. Esa revisión dejó pendiente demostrar que el traductor alcanzara bajo carga los 4,5 V que exige la función de protección del BSP75N. Rev. 1 usa NPN y PMOS, pull-downs de 2,49 kΩ en IN, resistencias de compuerta y las nuevas asignaciones de 9 mA de mando y 1 mA de auxiliares. El subtotal vigente es 80 mA. Las reservas hasta 700 y 100 mA conservan el presupuesto de rieles de 2,81 W. [Decisión histórica del traductor](evidence/electrical_closure/review_decisions.py#L75-L80) · [BOM vigente](../../deliverables/BOM.csv).
- La suma histórica de dos cargas de 0,5 A al modelo de entrada corresponde a una hipótesis de alimentación anterior. En la Rev. 1, `DO_EXT_PLUS` procede de J5 y queda fuera del balance de J1. [Cálculo histórico de entrada](evidence/electrical_closure/review_decisions.py#L146-L148) · [Conectividad compilada](evidence/final_closure_rev1/final_compiled_nets.json).
