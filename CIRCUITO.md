# Circuito do Bafômetro ESP32 — Guia de montagem

Referência para remontar o circuito do zero. Os pinos abaixo batem com `src/config.h`.

## Lista de materiais

| Qtd | Item | Observação |
|---|---|---|
| 1 | ESP32 DevKit (30 ou 38 pinos) | alimentada pelo pino VIN/5V |
| 1 | Módulo sensor MQ-3 (4 pinos: VCC, GND, DOUT, AOUT) | usa só VCC, GND e **AOUT** |
| 1 | Display OLED 1,3" 128x64, I2C, 4 pinos, driver **SSD1306** | o código já é compatível |
| 1 | Bateria LiPo 3,7V 1S | de preferência com 1000 mAh ou mais |
| 1 | Módulo carregador **TP4056 com proteção** (6 terminais) | com DW01 + 8205A |
| 1 | Módulo boost (step-up) ajustável, ex.: MT3608 | saída regulada em 5,0V |
| 1 | Chave liga/desliga | entre o TP4056 e o boost |
| 2 | Resistor 10 kΩ | divisor do MQ-3 |
| 2 | Resistor 100 kΩ | divisor da bateria |
| 1 | Capacitor eletrolítico 470–1000 µF / 10V | na saída do boost |
| 1 | Capacitor 100 nF (opcional) | filtro no GPIO39 |
| — | Protoboard, jumpers, multímetro | multímetro é obrigatório para o passo 1 |

## Diagrama

```
 USB-C ─► TP4056 ──────────────────────────────────────────────────────────┐
          IN                                                               │
          B+ ◄──► LiPo (+)                                                 │
          B- ◄──► LiPo (−)                                                 │
          OUT+ ──┬──[chave]──► BOOST IN+                                   │
                 │                                                         │
                 └──[100k]──┬──► ESP32 GPIO36 (VP)   (leitura da bateria)  │
                            └──[100k]──► GND                               │
          OUT− ─────────────► GND COMUM ◄──────────────────────────────────┘

 BOOST OUT+ (5,0V) ──┬──► ESP32 VIN (5V)
                     ├──► MQ-3 VCC
                     └──► capacitor 470–1000 µF ──► GND
 BOOST OUT−/IN− ─────────► GND COMUM

 MQ-3 AOUT ──[10k]──┬──► ESP32 GPIO39 (VN)
                    ├──[10k]──► GND
                    └──[100 nF]──► GND (opcional)
 MQ-3 GND ──► GND COMUM
 MQ-3 DOUT ─► (não ligar)

 OLED VCC ──► ESP32 3V3
 OLED GND ──► GND COMUM
 OLED SDA ──► ESP32 GPIO21
 OLED SCL ──► ESP32 GPIO22
```

> **Todos os GNDs precisam estar ligados juntos** (bateria, boost, ESP32, MQ-3, OLED).
> GND separado foi uma das causas prováveis de o sensor "não ler nada".

## Tabela de ligações

| Origem | Destino | Função |
|---|---|---|
| LiPo + | TP4056 B+ | bateria |
| LiPo − | TP4056 B− | bateria |
| TP4056 OUT+ | chave → Boost IN+ | energia liga/desliga |
| TP4056 OUT− | Boost IN− / GND comum | terra |
| Boost OUT+ (5,0V) | ESP32 VIN | alimenta a ESP32 |
| Boost OUT+ (5,0V) | MQ-3 VCC | alimenta o aquecedor |
| Boost OUT− | GND comum | terra |
| MQ-3 AOUT | 10k → GPIO39, com 10k → GND | leitura de álcool |
| TP4056 OUT+ | 100k → GPIO36, com 100k → GND | medição da bateria |
| OLED SDA | GPIO21 | I2C |
| OLED SCL | GPIO22 | I2C |
| OLED VCC | 3V3 | alimentação do display |

## Pinos na ESP32 WROOM de 30 pinos

O display é I2C e usa só 2 pinos de dados. **Os melhores são o GPIO21 (SDA) e o GPIO22 (SCL)**:
são os pinos I2C padrão da placa, não são pinos de boot e não dependem do Wi-Fi. Por isso o código
já usa esses dois e **não precisa mudar nada**.

Vista de cima, USB para baixo (marcações da placa 30 pinos tipo DOIT DevKit V1):

```
        ESQUERDA                      DIREITA
   EN  ●                          ●  D23
   VP  ●  GPIO36 ← (bateria)      ●  D22  ← OLED SCL
   VN  ●  GPIO39 ← MQ-3 AOUT      ●  TX0
   D34 ●                          ●  RX0
   D35 ●                          ●  D21  ← OLED SDA
   D32 ●                          ●  D19
   D33 ●                          ●  D18
   D25 ●                          ●  D5
   D26 ●                          ●  TX2 (17)
   D27 ●                          ●  RX2 (16)
   D14 ●                          ●  D4
   D12 ●                          ●  D2
   D13 ●                          ●  D15
   GND ●  ← GND comum             ●  GND  ← GND comum
   VIN ●  ← 5V (MQ-3 VCC)         ●  3V3  ← OLED VCC
                  [ USB ]
```

Regras para escolher pinos nesta placa:

- **Use GPIO36 (VP) e GPIO39 (VN) para as leituras analógicas.** São entradas do ADC1, que funciona com o Wi-Fi ligado.
  Também servem GPIO32–35. Evite os pinos do ADC2 (4, 12–15, 25–27), que param de ler com o Wi-Fi ativo.
- **GPIO34–39 só funcionam como entrada** e não têm resistor interno; ótimo para o MQ-3, impossível para o display.
- **Não existem GPIO37 e GPIO38 nesta placa.** O README antigo mandava ligar o MQ-3 no GPIO37, o que explica a leitura nula.
- **Evite para o display** os pinos de boot (0, 2, 12, 15, 5) e os da serial (TX0/RX0 = 1/3), usados na gravação.
- **Alternativa de I2C**, se os pinos 21/22 estiverem ocupados: SDA no GPIO18 e SCL no GPIO19. Neste caso troque
  `I2C_SDA_PIN` e `I2C_SCL_PIN` em `src/config.h`; o resto do código segue igual.

## Por que cada decisão

- **MQ-3 em 5V:** o aquecedor interno precisa de 5V e ~150 mA. Em 3,3V o sensor não esquenta direito e a saída fica perto de zero.
- **Divisor 10k/10k no AOUT:** com 5V, o AOUT pode chegar perto de 5V, e a ESP32 aguenta no máximo 3,3V. O divisor reduz pela metade (máx. ~2,5V).
- **GPIO39 e GPIO36:** são pinos do ADC1, que funcionam junto com o Wi-Fi. Os pinos do ADC2 (2, 4, 12–15, 25–27) não funcionam com o Wi-Fi ligado.
- **Divisor 100k/100k na bateria:** a LiPo chega a 4,2V e o ADC aceita no máximo 3,3V. O divisor entrega 2,1V no máximo e bate com `BATTERY_DIVIDER_RATIO = 2.0`.
- **Capacitor na saída do boost:** o Wi-Fi da ESP32 gera picos de corrente que podem derrubar a tensão e reiniciar a placa.
- **TP4056 com proteção:** corta a bateria em subtensão, sobrecorrente e curto. Sem proteção, a LiPo pode ser danificada ou pegar fogo.

## Ajustes necessários em `src/config.h`

Nesta versão com bateria, mude também `#define BATTERY_ENABLED 1` (o padrão do firmware agora é `0`, sem bateria).

Depois de montar o divisor 10k/10k no MQ-3, a tensão máxima na ESP32 é ~2,5V. Troque:

```c
#define MQ3_VOLTAGE_MAX   2.4   // já aplicado no firmware
```

Os limiares `MQ3_THRESHOLD_ATENCAO` (0,35) e `MQ3_THRESHOLD_ALTERADO` (0,75) são em tensão **no pino da ESP32**
(já depois do divisor). Calibre-os soprando álcool de verdade, como descrito no `README.md`.

O display SSD1306 de 128x64 e o endereço `0x3C` já estão corretos. Se o display não acender, tente `0x3D`
em `OLED_ADDRESS`.

## Corrente e autonomia

| Consumidor | Corrente em 5V |
|---|---|
| ESP32 com Wi-Fi AP | 150–250 mA |
| Aquecedor do MQ-3 | ~150 mA |
| OLED | ~20 mA |
| **Total em 5V** | **~400 mA** |

Na bateria (3,7V), com a perda do boost, isso vira ~600–700 mA. Uma LiPo de 1000 mAh dura **cerca de 1,5 hora**.
Para durar mais, use uma bateria maior.

## Montagem e teste por etapas

**Não ligue tudo de uma vez.** Siga a ordem:

1. **Regular o boost (obrigatório, antes de ligar qualquer coisa nele).**
   - Ligue só LiPo → TP4056 → chave → boost.
   - Meça a saída com o multímetro e gire o trimpot até **5,0V**.
   - Muitos MT3608 saem de fábrica com 12V ou mais, o que queima a ESP32 e o MQ-3.
2. **Ligar a ESP32.** Conecte o boost ao VIN e o GND. A rede Wi-Fi `BAFOMETRO` (senha `bafometro123`) deve aparecer no celular.
3. **Testar o MQ-3 sozinho.**
   - Ligue VCC e GND, e meça o AOUT com o multímetro (sem o divisor ainda).
   - Em ar limpo, depois de alguns minutos, deve ficar entre ~0,1V e 1V.
   - Aproxime um algodão com álcool: a tensão tem que subir bastante.
   - Se não subir, o problema é o sensor ou a alimentação, não a ESP32.
4. **Montar o divisor 10k/10k.** Meça no ponto do meio: deve dar metade do AOUT.
5. **Ligar o ponto do meio ao GPIO39.** Em `config.h`, coloque `CALIBRATION_MODE 1`, grave e abra o monitor serial (`pio device monitor`).
   Ele mostra `RAW` e `V` continuamente. Volte para `0` depois de calibrar.
6. **Ligar o divisor da bateria no GPIO36.** Compare a tensão mostrada no site com a medida no multímetro e ajuste `BATTERY_CALIBRATION_FACTOR`.
7. **Ligar o OLED por último.**

## Cuidados de segurança

1. **Desligue a chave antes de plugar o USB do PC na ESP32** para gravar. Em várias placas o 5V do USB e o VIN se encontram, e o boost pode mandar corrente de volta para o PC.
2. **Corrente de carga do TP4056.** O padrão é 1A. Se a bateria tiver menos de 1000 mAh, troque o resistor R_PROG (ex.: 2,4 kΩ para ~500 mA).
3. **Carregue com a chave desligada.** Com o aparelho ligado, o TP4056 pode nunca terminar a carga.
4. **Polaridade.** Inverter + e − queima tudo. Confira com o multímetro antes de conectar a bateria.
5. **Nunca perfure, dobre ou curto-circuite a LiPo.** Pare de usar se ela inchar.
6. **Ventilação do MQ-3.** O sensor esquenta; não cubra nem encoste fios no corpo metálico dele.

## Problemas comuns

| Sintoma | Causa provável |
|---|---|
| Leitura do MQ-3 sempre 0 | GND não compartilhado, MQ-3 em 3,3V, ou fio no DOUT em vez do AOUT |
| Leitura do MQ-3 sempre no máximo | divisor ausente ou sensor ainda frio no início |
| ESP32 reinicia ao conectar no Wi-Fi | falta o capacitor ou o boost não aguenta a corrente |
| Display apagado | SDA/SCL trocados, ou endereço `0x3D` |
| Bateria mostra 0% ou valor absurdo | divisor com resistores diferentes de 100k/100k, ou GPIO36 mal ligado |
| Rede Wi-Fi não aparece | ESP32 sem 5V suficiente (boost desregulado) |
