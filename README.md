<div align="center">

# 🍺 EletronBafo

**Bafômetro com ESP32 + sensor MQ-3, histórico em memória flash e interface web local**

![ESP32](https://img.shields.io/badge/ESP32-Arduino-blue?logo=espressif)
![PlatformIO](https://img.shields.io/badge/PlatformIO-build-orange?logo=platformio)
![Sensor](https://img.shields.io/badge/sensor-MQ--3-green)
![Licença](https://img.shields.io/badge/licen%C3%A7a-ver%20LICENSE-lightgrey)

<img src="docs/projeto.webp" alt="Foto do projeto EletronBafo montado" width="640">

</div>

---

## 📖 Sobre o projeto

Este projeto foi um **estudo de software embarcado em uma ESP32**, com três focos:

1. **Persistência de dados em memória flash**: o histórico de testes é gravado no SPIFFS e sobrevive a reinicializações e quedas de energia.
2. **Regulação do sensor MQ-3 para uso como bafômetro**: pré-aquecimento, baseline automático em ar limpo, média de leituras, pico por média móvel e classificação por faixas.
3. **Tratamento posterior dos dados**: o histórico é exposto por uma API HTTP e consumido por uma página web (servida pela própria ESP32) que mostra resultados e um placar de líderes.

> ⚠️ **Aviso:** a escala é relativa (0 a 100%), sem calibração com gás de concentração conhecida. É um projeto educacional e de brincadeira, **não serve como bafômetro oficial ou legal**.

## ✨ Funcionalidades

- Máquina de estados: aquecimento → pronto → teste → resultado
- Baseline automático do MQ-3 nos últimos 10 s do pré-aquecimento
- Janela de teste de 5 s, usando o pico da média móvel de 200 ms (ruído isolado não vira resultado)
- Classificação em três categorias: **Sóbrio**, **Atenção** e **Alterado**
- Histórico persistente em `/history.jsonl` (SPIFFS), mantendo os registros mais recentes
- ESP32 como **Access Point Wi-Fi** com servidor HTTP e web app embutido no firmware
- Placar de líderes (pódio) por participante
- Display OLED SSD1306 mostrando todo o fluxo
- Monitoramento opcional de bateria LiPo, com calibração por faixas e interpolação linear

## 🧰 Hardware

| Componente | Observação |
|---|---|
| ESP32 DevKit | 30 ou 38 pinos |
| Sensor MQ-3 | usa VCC, GND e AOUT (com divisor de tensão) |
| Display OLED 1,3" I2C | driver SSD1306 |
| Bateria LiPo 1S + TP4056 + boost | opcional, para a versão portátil |

| Sinal | Pino ESP32 |
|---|---|
| MQ-3 AOUT (após divisor) | GPIO39 / VN (ADC1_CH3) |
| Divisor da bateria | GPIO36 (ADC1_CH0) |
| OLED SDA | GPIO21 |
| OLED SCL | GPIO22 |

> Use sempre pinos do **ADC1** (32 a 39) para leituras analógicas com o Wi-Fi ativo. O ADC2 conflita com o rádio.

## 📊 Análise dos dados coletados

Os testes ficam salvos na memória flash e podem ser exportados para análise posterior. Abaixo, uma planilha feita com os dados reais coletados pelo projeto, com placar de posições, evolução por horário e testes por categoria.

<div align="center">
<a href="docs/analise_dados.pdf"><img src="docs/analise_dados.png" alt="Planilha com gráficos e placar dos dados coletados" width="900"></a>

<sub>Clique na imagem para abrir o <a href="docs/analise_dados.pdf">PDF completo</a>.</sub>
</div>

## 🔋 Montagem com bateria

O guia completo (lista de materiais, diagrama, tabela de ligações, ajustes de `config.h`, autonomia, montagem por etapas, cuidados de segurança e problemas comuns) está em:

👉 **[CIRCUITO.md: guia de montagem com bateria](CIRCUITO.md)**

Para a calibração da bateria com fonte de bancada, veja a seção correspondente em [docs/FIRMWARE.md](docs/FIRMWARE.md#calibração-da-bateria-por-faixas-com-fonte-de-bancada).

Nessa versão, ative a leitura da bateria em `src/config.h`:

```cpp
#define BATTERY_ENABLED 1
```

## 🚀 Como gravar

Requer [PlatformIO](https://platformio.org/) (extensão do VS Code ou CLI `pio`).

```bash
git clone https://github.com/rodszzz/EletronBafo.git
cd EletronBafo
pio run --target upload
pio device monitor
```

- A página web é embutida no firmware: `tools/embed_html.py` gera `src/index_html.h` a partir de `data/index.html` antes de cada build.
- **Não rode `uploadfs`.** Ele regrava o SPIFFS inteiro e apaga o histórico salvo.
- Conecte o celular à rede Wi-Fi `BAFOMETRO` (senha em `src/config.h`) e abra `http://192.168.4.1`.

## 🗂️ Estrutura

```
EletronBafo/
├── platformio.ini
├── CIRCUITO.md            <- guia de montagem com bateria
├── docs/
│   ├── FIRMWARE.md        <- documentação detalhada do firmware e calibrações
│   └── projeto.webp
├── data/index.html        <- interface web (única fonte, edite aqui)
├── tools/embed_html.py    <- embute o HTML no firmware
└── src/
    ├── config.h           <- todos os ajustes
    ├── main.cpp           <- máquina de estados
    ├── mq3_sensor.*       <- leitura e classificação do MQ-3
    ├── storage_manager.*  <- histórico em flash (SPIFFS)
    ├── web_server_manager.* <- Access Point + HTTP
    ├── display_manager.*  <- OLED
    ├── battery_monitor.*  <- bateria
    └── index_html.h       <- gerado automaticamente
```

## 🌐 API HTTP

| Método | Rota | Descrição |
|---|---|---|
| GET | `/` | Interface web |
| GET | `/status` | Estado atual, bateria e `history_rev` |
| POST | `/test/start` | Inicia um teste (`{"name":"Fulano","duration_sec":5}`) |
| POST | `/test/reset` | Volta para "Pronto" |
| GET | `/history` | Histórico completo em JSON |
| POST | `/history/clear` | Apaga o histórico (`{"confirm":"APAGAR"}`) |

## 📚 Documentação

- [CIRCUITO.md](CIRCUITO.md): montagem com bateria
- [docs/analise_dados.pdf](docs/analise_dados.pdf): planilha com gráficos e placar dos dados coletados
- [docs/FIRMWARE.md](docs/FIRMWARE.md): fluxo de uso, calibração do MQ-3, calibração da bateria e ajustes em `config.h`

## 📄 Licença

Veja o arquivo [LICENSE](LICENSE).
