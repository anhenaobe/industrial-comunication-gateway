# Informes archivados de Altium

Los informes originales se incluyen en el [paquete Rev. 1](../gateway_entregables.zip), en la carpeta `ALTIUM/Project Outputs for Industrial_Gateway_Academic/`. Las tablas siguientes conservan los datos de los informes sin los enlaces de navegación locales de Altium.

## Comprobación de reglas de diseño

El informe guardado del 16 de noviembre de 2026 registra 0 violaciones detectadas y 0 exenciones en las reglas listadas. El registro identifica el PCB de la exportación de las 16:33. El paquete posterior contiene el PCB de la nota de aplicación y conserva ese informe. En ambas exportaciones coinciden los datos de los nueve Gerbers y los taladros. Cambian los identificadores del conjunto Gerber y la fecha del registro DRR. La comprobación archivada cubre las reglas de la tabla. La puesta en marcha y la calificación de fabricación siguen pendientes.

| Regla | Violaciones |
|---|---:|
| Clearance Constraint (Gap=5.906mil) (InComponent('U4') OR InComponent('U3') OR InComponent('U2') OR InComponent('U8') OR InComponent('D3') OR InComponent('U5')),(All)
 | 0 |
| Clearance Constraint (Gap=11.811mil) (InNetClass('PWR_24V')),(All)
 | 0 |
| Clearance Constraint (Gap=145.669mil) (InNetClass('FIELD_ISO')),((Not InNetClass('FIELD_ISO')) And (Not InComponent('U8')))
 | 0 |
| Clearance Constraint (Gap=39.37mil) (InNetClass('CHASSIS')),(InNet('GND'))
 | 0 |
| Clearance Constraint (Gap=11.811mil) (InNetClass('DO_PWR')),(All)
 | 0 |
| Clearance Constraint (Gap=6mil) (All),(All)
 | 0 |
| Short-Circuit Constraint (Allowed=No) (All),(All)
 | 0 |
| Un-Routed Net Constraint ( (All) )
 | 0 |
| Modified Polygon (Allow modified: No), (Allow shelved: No)
 | 0 |
| Width Constraint (Min=11.811mil) (Max=118.11mil) (Preferred=59.055mil) (InNetClass('PWR_24V'))
 | 0 |
| Width Constraint (Min=6mil) (Max=100mil) (Preferred=10mil) (All)
 | 0 |
| Width Constraint (Min=11.811mil) (Max=78.74mil) (Preferred=39.37mil) (InNetClass('BUCK_SW'))
 | 0 |
| Width Constraint (Min=11.811mil) (Max=118.11mil) (Preferred=39.37mil) (InNetClass('DO_PWR'))
 | 0 |
| Width Constraint (Min=9.843mil) (Max=31.496mil) (Preferred=23.622mil) (InNetClass('ETH_DIFF'))
 | 0 |
| Width Constraint (Min=11.811mil) (Max=118.11mil) (Preferred=39.37mil) (InNetClass('PWR_3V3'))
 | 0 |
| Width Constraint (Min=11.811mil) (Max=118.11mil) (Preferred=39.37mil) (InNetClass('5V'))
 | 0 |
| Routing Topology Rule(Topology=Shortest) (All)
 | 0 |
| Power Plane Connect Rule(Relief Connect )(Expansion=20mil) (Conductor Width=10mil) (Air Gap=10mil) (Entries=4) (All)
 | 0 |
| Minimum Annular Ring (Minimum=3mil) (All)
 | 0 |
| Hole Size Constraint (Min=12mil) (Max=200mil) (All)
 | 0 |
| Hole To Hole Clearance (Gap=17.716mil) (All),(All)
 | 0 |
| Minimum Solder Mask Sliver (Gap=3mil) (All),(All)
 | 0 |
| Silk To Solder Mask (Clearance=0.1mil) (IsPad),(All)
 | 0 |
| Silk to Silk (Clearance=2mil) (All),(All)
 | 0 |
| Net Antennae (Tolerance=0mil) (All)
 | 0 |
| Board Clearance Constraint (Gap=0mil) (All)
 | 0 |
| Height Constraint (Min=0mil) (Max=1000mil) (Prefered=500mil) (All)
 | 0 |

## Comparación de footprints

El informe del 10 de noviembre de 2026 enumera 136 coincidencias de una etapa anterior al paquete de entrega. El listado refleja los componentes cotejados en esa ejecución. Para la población final, consulte la [BOM Rev. 1](BOM.csv).

| Designador | Footprint en PCB | Footprint de referencia | Biblioteca de referencia |
|---|---|---|---|
| C1 | GW_0805_KEMET_NOMINAL | GW_0805_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C2 | GW_C5750_TDK_REFLOW | GW_C5750_TDK_REFLOW | Gateway_Academic.PcbLib |
| C3 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C4 | GW_C3225_TDK_REFLOW | GW_C3225_TDK_REFLOW | Gateway_Academic.PcbLib |
| C5 | GW_C3225_TDK_REFLOW | GW_C3225_TDK_REFLOW | Gateway_Academic.PcbLib |
| C6 | GW_C3225_TDK_REFLOW | GW_C3225_TDK_REFLOW | Gateway_Academic.PcbLib |
| C7 | GW_C3225_TDK_REFLOW | GW_C3225_TDK_REFLOW | Gateway_Academic.PcbLib |
| C8 | GW_0805_KEMET_NOMINAL | GW_0805_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C9 | GW_0805_KEMET_NOMINAL | GW_0805_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C10 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C11 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C12 | GW_C5750_TDK_REFLOW | GW_C5750_TDK_REFLOW | Gateway_Academic.PcbLib |
| C13 | GW_C3225_TDK_REFLOW | GW_C3225_TDK_REFLOW | Gateway_Academic.PcbLib |
| C14 | GW_C3225_TDK_REFLOW | GW_C3225_TDK_REFLOW | Gateway_Academic.PcbLib |
| C15 | GW_C3225_TDK_REFLOW | GW_C3225_TDK_REFLOW | Gateway_Academic.PcbLib |
| C16 | GW_0805_KEMET_NOMINAL | GW_0805_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C17 | GW_0805_KEMET_NOMINAL | GW_0805_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C18 | GW_0805_KEMET_NOMINAL | GW_0805_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C19 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C20 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C21 | GW_C3225_TDK_REFLOW | GW_C3225_TDK_REFLOW | Gateway_Academic.PcbLib |
| C22 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C23 | GW_SAMSUNG_CL10_1608_REFLOW | GW_SAMSUNG_CL10_1608_REFLOW | Gateway_Academic.PcbLib |
| C24 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C25 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C26 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C27 | GW_0805_KEMET_NOMINAL | GW_0805_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C28 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C29 | GW_SAMSUNG_CL10_1608_REFLOW | GW_SAMSUNG_CL10_1608_REFLOW | Gateway_Academic.PcbLib |
| C30 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C31 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C32 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C33 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C34 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C35 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C36 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C37 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C38 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C39 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C40 | GW_SAMSUNG_CL10_1608_REFLOW | GW_SAMSUNG_CL10_1608_REFLOW | Gateway_Academic.PcbLib |
| C41 | GW_SAMSUNG_CL21_2012_REFLOW | GW_SAMSUNG_CL21_2012_REFLOW | Gateway_Academic.PcbLib |
| C42 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C43 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C44 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C45 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C46 | GW_C1206_KEMET_C1076_DENSITY_B | GW_C1206_KEMET_C1076_DENSITY_B | Gateway_Academic.PcbLib |
| C47 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C48 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C49 | GW_SAMSUNG_CL10_1608_REFLOW | GW_SAMSUNG_CL10_1608_REFLOW | Gateway_Academic.PcbLib |
| C50 | GW_SAMSUNG_CL21_2012_REFLOW | GW_SAMSUNG_CL21_2012_REFLOW | Gateway_Academic.PcbLib |
| C51 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C52 | GW_C1206_KEMET_C1076_DENSITY_B | GW_C1206_KEMET_C1076_DENSITY_B | Gateway_Academic.PcbLib |
| C53 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C54 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C55 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C56 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C57 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C58 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C59 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C60 | GW_C5750_TDK_REFLOW | GW_C5750_TDK_REFLOW | Gateway_Academic.PcbLib |
| C61 | GW_0805_KEMET_NOMINAL | GW_0805_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C62 | GW_SAMSUNG_CL10_1608_REFLOW | GW_SAMSUNG_CL10_1608_REFLOW | Gateway_Academic.PcbLib |
| C63 | GW_0603_KEMET_NOMINAL | GW_0603_KEMET_NOMINAL | Gateway_Academic.PcbLib |
| C65 | GW_C1206_KEMET_C1076_DENSITY_B | GW_C1206_KEMET_C1076_DENSITY_B | Gateway_Academic.PcbLib |
| C66 | GW_C5750_TDK_REFLOW | GW_C5750_TDK_REFLOW | Gateway_Academic.PcbLib |
| C67 | GW_C5750_TDK_REFLOW | GW_C5750_TDK_REFLOW | Gateway_Academic.PcbLib |
| D1 | GW_SS3P6L_VISHAY_88987 | GW_SS3P6L_VISHAY_88987 | Gateway_Academic.PcbLib |
| D2 | GW_TDS3311P_SEMTECH | GW_TDS3311P_SEMTECH | Gateway_Academic.PcbLib |
| D3 | GW_DQA0010A_TI | GW_DQA0010A_TI | Gateway_Academic.PcbLib |
| D4 | GW_SM712_BOURNS | GW_SM712_BOURNS | Gateway_Academic.PcbLib |
| F1 | GW_0451_LITTELFUSE | GW_0451_LITTELFUSE | Gateway_Academic.PcbLib |
| J1 | GW_TB002_500_2P_SAMESKY | GW_TB002_500_2P_SAMESKY | Gateway_Academic.PcbLib |
| J2 | GW_SS7188SANF_STEWART | GW_SS7188SANF_STEWART | Gateway_Academic.PcbLib |
| J3 | GW_WRPHD_6X1_254_WURTH | GW_WRPHD_6X1_254_WURTH | Gateway_Academic.PcbLib |
| J4 | GW_TB002_500_3P_SAMESKY | GW_TB002_500_3P_SAMESKY | Gateway_Academic.PcbLib |
| J5 | GW_TB002_500_2P_SAMESKY | GW_TB002_500_2P_SAMESKY | Gateway_Academic.PcbLib |
| J6 | GW_TB002_500_2P_SAMESKY | GW_TB002_500_2P_SAMESKY | Gateway_Academic.PcbLib |
| J7 | GW_TB002_500_2P_SAMESKY | GW_TB002_500_2P_SAMESKY | Gateway_Academic.PcbLib |
| J8 | GW_WRPHD_2X1_254_WURTH | GW_WRPHD_2X1_254_WURTH | Gateway_Academic.PcbLib |
| J9 | GW_TB002_500_3P_SAMESKY | GW_TB002_500_3P_SAMESKY | Gateway_Academic.PcbLib |
| J10 | GW_TB002_500_3P_SAMESKY | GW_TB002_500_3P_SAMESKY | Gateway_Academic.PcbLib |
| L1 | GW_XAL4030_COILCRAFT | GW_XAL4030_COILCRAFT | Gateway_Academic.PcbLib |
| L2 | GW_XAL4040_COILCRAFT | GW_XAL4040_COILCRAFT | Gateway_Academic.PcbLib |
| Q1 | GW_MMBT3904_BEC_DIODES | GW_MMBT3904_BEC_DIODES | Gateway_Academic.PcbLib |
| Q2 | GW_DMP2035U_GSD_DIODES | GW_DMP2035U_GSD_DIODES | Gateway_Academic.PcbLib |
| Q3 | GW_MMBT3904_BEC_DIODES | GW_MMBT3904_BEC_DIODES | Gateway_Academic.PcbLib |
| Q4 | GW_DMP2035U_GSD_DIODES | GW_DMP2035U_GSD_DIODES | Gateway_Academic.PcbLib |
| R1 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R2 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R3 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R4 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R5 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R6 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R7 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R8 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R9 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R10 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R11 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R12 | GW_CRCW0805_VISHAY_20035_REFLOW | GW_CRCW0805_VISHAY_20035_REFLOW | Gateway_Academic.PcbLib |
| R13 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R14 | GW_CRCW0805_VISHAY_20035_REFLOW | GW_CRCW0805_VISHAY_20035_REFLOW | Gateway_Academic.PcbLib |
| R15 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R16 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R17 | GW_CRCW0805_VISHAY_20035_REFLOW | GW_CRCW0805_VISHAY_20035_REFLOW | Gateway_Academic.PcbLib |
| R18 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R19 | GW_CRCW0805_VISHAY_20035_REFLOW | GW_CRCW0805_VISHAY_20035_REFLOW | Gateway_Academic.PcbLib |
| R20 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R21 | GW_MM204_FIRSTOHM | GW_MM204_FIRSTOHM | Gateway_Academic.PcbLib |
| R22 | GW_MM204_FIRSTOHM | GW_MM204_FIRSTOHM | Gateway_Academic.PcbLib |
| R23 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R24 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R25 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R26 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R27 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R28 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R29 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R30 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R31 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R32 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R33 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R34 | GW_RC0603_YAGEO_REFLOW | GW_RC0603_YAGEO_REFLOW | Gateway_Academic.PcbLib |
| R35 | GW_CRCW1206_VISHAY_20035_REFLOW | GW_CRCW1206_VISHAY_20035_REFLOW | Gateway_Academic.PcbLib |
| R36 | GW_CRCW1206_VISHAY_20035_REFLOW | GW_CRCW1206_VISHAY_20035_REFLOW | Gateway_Academic.PcbLib |
| T1 | GW_HX1188FNL_PULSE | GW_HX1188FNL_PULSE | Gateway_Academic.PcbLib |
| U1 | GW_DRC0010J_TI_TPS2662_EPU | GW_DRC0010J_TI_TPS2662_EPU | Gateway_Academic.PcbLib |
| U2 | GW_RNX0012A_TI | GW_RNX0012A_TI | Gateway_Academic.PcbLib |
| U3 | GW_RNX0012A_TI | GW_RNX0012A_TI | Gateway_Academic.PcbLib |
| U4 | GW_LQFP100_ST_1L | GW_LQFP100_ST_1L | Gateway_Academic.PcbLib |
| U5 | GW_RHB0032M_TI | GW_RHB0032M_TI | Gateway_Academic.PcbLib |
| U6 | GW_SOIC8_1P27_5P4 | GW_SOIC8_1P27_5P4 | Gateway_Academic.PcbLib |
| U7 | GW_SOIC8_1P27_5P4 | GW_SOIC8_1P27_5P4 | Gateway_Academic.PcbLib |
| U8 | GW_DBQ0016A_TI | GW_DBQ0016A_TI | Gateway_Academic.PcbLib |
| U10 | GW_BSP75N_SOT223_DN_DIODES | GW_BSP75N_SOT223_DN_DIODES | Gateway_Academic.PcbLib |
| U11 | GW_BSP75N_SOT223_DN_DIODES | GW_BSP75N_SOT223_DN_DIODES | Gateway_Academic.PcbLib |
| Y1 | GW_KC2016Z_KYOCERA | GW_KC2016Z_KYOCERA | Gateway_Academic.PcbLib |
| Y2 | GW_KC2016Z_KYOCERA | GW_KC2016Z_KYOCERA | Gateway_Academic.PcbLib |
