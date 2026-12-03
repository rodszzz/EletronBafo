# Bafômetro ESP32 — EletronJun

Firmware completo em PlatformIO/Arduino para o bafômetro: ESP32 + MQ-3 +
SSD1306 + monitoramento de bateria + web app local (ESP32 como Access
Point).

## Estrutura do projeto

```
bafometro_firmware/
├── platformio.ini
├── data/
│   └── index.html        <- interface web (ÚNICA fonte - edite aqui)
├── tools/
│   └── embed_html.py     <- gera src/index_html.h a partir do index.html a cada build
└── src/
    ├── config.h           <- TODOS os ajustes ficam aqui
    ├── app_state.h
    ├── main.cpp            <- máquina de estados principal
    ├── display_manager.*   <- tudo que aparece no OLED
    ├── mq3_sensor.*         <- leitura/classificação do MQ-3
    ├── battery_monitor.*    <- leitura e % da bateria
    ├── storage_manager.*    <- histórico (JSON Lines) no SPIFFS
    ├── web_server_manager.* <- Access Point + servidor HTTP
    └── index_html.h         <- GERADO automaticamente, não edite
```

## Ligações (conforme o que você já fez)

| Sinal                         | Pino ESP32 |
|--------------------------------|-----------|
| MQ-3 AOUT (após divisor)       | GPIO39 / VN (ADC1_CH3) — `MQ3_ADC_PIN` em `config.h` |
| Divisor da bateria             | GPIO36 (ADC1_CH0) — ajuste em `config.h` se usar outro |
| OLED SDA                       | GPIO21 |
| OLED SCL                       | GPIO22 |

> Importante: use sempre pinos do **ADC1** (32-39) para leituras analógicas
> quando o Wi-Fi estiver ativo. O ADC2 conflita com o rádio Wi-Fi da ESP32 e
> trava as leituras.

## Como gravar

1. Abra a pasta `bafometro_firmware` no VS Code com a extensão PlatformIO
   (ou `pio` pelo terminal).
2. Grave o firmware:
   ```
   pio run --target upload
   ```
   A página web já vai embutida no firmware (o `tools/embed_html.py` gera o
   `src/index_html.h` a partir do `data/index.html` antes de compilar).
   **Não é preciso rodar `uploadfs`** — e não rode: ele regrava o SPIFFS
   inteiro e **apaga o histórico** salvo.
3. Abra o monitor serial (`pio device monitor`) para ver o IP do Access
   Point (deve ser `192.168.4.1`).
4. No celular, conecte na rede Wi-Fi `BAFOMETRO` (senha em
   `config.h`) e abra `http://192.168.4.1` no navegador.

## Fluxo de uso

1. **Aquecimento** — ao ligar, a tela mostra a contagem regressiva do
   pré-aquecimento do MQ-3 (`WARMUP_TIME_MS` em `config.h`, padrão 60s).
   Nos últimos 10s o firmware mede o ar limpo e usa como **baseline**
   (`MQ3_AUTO_BASELINE`). Ninguém deve soprar no sensor nesse período.
2. **Pronto** — tela e app mostram que está pronto. No celular, digite o
   nome da pessoa e toque em "Iniciar teste".
3. **Teste** — janela de 5s (`TEST_SAMPLING_TIME_MS`) amostrando o sensor
   continuamente (cada amostra = média de 8 leituras do ADC); o firmware
   guarda o **pico da média móvel de 200 ms** — um ruído isolado não vira
   o resultado.
4. **Resultado** — mostra na tela e no app a categoria (Sóbrio / Atenção /
   Alterado) e salva no histórico persistente (SPIFFS), com nome, tensão,
   leitura crua e categoria. Depois de 10s volta sozinho para "Pronto" (ou
   na hora, tocando em "Realizar Novo Teste").
5. **Placar de líderes** — o site mostra um pódio com o maior nível de cada
   participante (nomes iguais, com ou sem acento/maiúscula, contam como a
   mesma pessoa; testes anônimos não entram no placar).

## Calibração do MQ-3 (importante ler)

Não existe forma de converter ADC em "ppm reais de álcool" sem calibração
com gás de concentração conhecida — isso exige equipamento de laboratório
específico (câmara de gás calibrada), fora do escopo de um firmware.

O que este firmware faz é uma **escala relativa** (0–100%) baseada na
tensão de saída do sensor, com 3 categorias (`MQ3_THRESHOLD_ATENCAO` e
`MQ3_THRESHOLD_ALTERADO` em `config.h`). Para deixar mais realista sem
equipamento de laboratório:

1. Deixe o sensor aquecer normalmente.
2. Com ar limpo (ninguém por perto), anote a tensão mostrada — esse é o
   `MQ3_VOLTAGE_BASELINE` (usado só como reserva: normalmente o baseline é
   medido sozinho no fim do aquecimento e aparece no app, na tela de
   resultado).
3. Peça pra alguém soprar álcool em gel/bafo após bebida controlada
   (ou use um cotonete com álcool 70% a alguns cm do sensor como proxy) e
   veja até onde a tensão sobe — ajuste `MQ3_VOLTAGE_MAX` e os dois
   thresholds a partir disso.
4. Esse é um ajuste **relativo**, útil para brincadeira de festa — não
   serve como bafômetro oficial/legal.

## Calibração da bateria por faixas (com fonte de bancada)

Essa é a parte que você pediu, passo a passo:

### Passo 1 — Calibrar o fator do divisor de tensão

1. Desconecte a bateria e ligue a **fonte de bancada** no lugar dela,
   respeitando a polaridade do conector.
2. Ajuste a fonte para uma tensão conhecida dentro da faixa de operação,
   por exemplo **3.70V** (tensão nominal de uma LiPo 1S).
3. Grave um firmware de teste (ou use o Serial Monitor — veja o snippet
   abaixo) que imprima `battery.readVoltage()` continuamente.
4. Compare o valor lido pela ESP32 com o valor real mostrado na fonte de
   bancada. Ajuste `BATTERY_CALIBRATION_FACTOR` em `config.h`:
   ```
   BATTERY_CALIBRATION_FACTOR = tensao_real_na_fonte / tensao_lida_pela_esp32
   ```
5. Repita a leitura — agora `readVoltage()` deve bater com a fonte.
   Um snippet rápido para isso (pode colar temporariamente no `loop()`):
   ```cpp
   Serial.printf("Raw ADC: %d | Tensao lida: %.3f V\n",
                 battery.readRawADC(), battery.readVoltage());
   delay(500);
   ```

### Passo 2 — Definir a tabela de faixas (voltagem → percentual)

Com o fator de calibração já correto, ajuste a fonte de bancada para cada
tensão de interesse da curva de descarga da sua bateria (os valores padrão
em `BATTERY_TABLE`, em `config.h`, já seguem uma curva típica de LiPo 1S
3.7V — 4.2V=100% até 3.0V=0%). Se sua bateria for diferente, repita para
cada ponto:

1. Ajuste a fonte para a tensão do ponto (ex: 3.80V).
2. Confirme no Serial Monitor que `readVoltage()` mostra ~3.80V.
3. Defina o percentual que você quer atribuir a essa faixa (pode manter
   os valores padrão, que já seguem a curva de descarga usual de LiPo,
   ou usar uma tabela de descarga específica do fabricante da sua
   bateria, se tiver).
4. Repita para as demais faixas e atualize o array `BATTERY_TABLE` em
   `config.h`.

O firmware faz **interpolação linear** entre os pontos da tabela, então
você não precisa de uma faixa pra cada 0.01V — 8 a 12 pontos já dão uma
curva suave.

## Endpoints HTTP (usados pela página web, mas também acessíveis direto)

| Método | Rota              | Descrição |
|--------|-------------------|-----------|
| GET    | `/`               | Interface web |
| GET    | `/status`         | JSON com estado atual (aquecimento/pronto/testando/resultado, bateria, etc.) |
| POST   | `/test/start`     | Body `{"name":"Fulano","duration_sec":5}` — inicia um teste (nome vazio = "Anonimo"; `duration_sec` opcional, 2–30 s, padrão 5) |
| POST   | `/test/reset`     | Sai da tela de resultado e volta para "Pronto" |
| GET    | `/history`        | Array JSON com todo o histórico salvo no SPIFFS |
| POST   | `/history/clear`  | Body `{"confirm":"APAGAR"}` — apaga todo o histórico |

O `/status` traz `history_rev`, que muda sempre que o histórico muda — o
site só baixa `/history` de novo quando ele muda.

O histórico fica em `/history.jsonl` (um registro por linha, até
`MAX_HISTORY_RECORDS`, mantendo os mais recentes). Um `/history.json` de
versões antigas do firmware é convertido automaticamente no primeiro boot.

## Ajustes rápidos mais comuns (tudo em `src/config.h`)

- `WARMUP_TIME_MS` — tempo de pré-aquecimento do MQ-3.
- `TEST_SAMPLING_TIME_MS` — duração da janela de sopro.
- `AP_SSID` / `AP_PASSWORD` — nome e senha da rede Wi-Fi da ESP32.
- `BATTERY_ENABLED` — `1` lê e mostra a bateria (OLED e site); `0` (padrão) para a versão sem bateria.
- `BATTERY_TABLE` — tabela de calibração da bateria (ver seção acima).
- `MQ3_VOLTAGE_BASELINE` / `MQ3_VOLTAGE_MAX` / thresholds — calibração do
  sensor de álcool.
