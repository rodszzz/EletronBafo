#pragma once
#include <Arduino.h>

// ============================================================
//  PINOS
// ============================================================
#define I2C_SDA_PIN        25
#define I2C_SCL_PIN        26
#define OLED_ADDRESS       0x3C   // se o display não acender, tente 0x3D
// Chip do display OLED:
//   1 = SH1106  (a maioria dos módulos de 1,3" - mesmo os vendidos como "SSD1306")
//   0 = SSD1306 (módulos de 0,96")
// Driver errado causa ruído, linhas deslocadas ou só a 1ª linha aparecendo.
#define OLED_CONTROLLER_SH1106  1
#define OLED_I2C_CLOCK_HZ  100000 // 100 kHz: mais robusto a fios longos/ruído
#define OLED_WIDTH         128
#define OLED_HEIGHT        64

#define MQ3_ADC_PIN        39   // GPIO39 (SVN / VN) - entrada analógica (ADC1_CH3) do MQ-3
                                // (saída AOUT do módulo SEMPRE via divisor: o ADC aceita no máx. ~3.1V)
#define BATTERY_ADC_PIN    36   // GPIO36 (SVP / VP) - saída do divisor de tensão da bateria (ADC1_CH0)
// Se seu módulo usar outros pinos ADC1 livres (ex: GPIO34, GPIO35), troque aqui.
// (Evite pinos do ADC2 como GPIO2, 4, 12-15, 25-27, pois entram em conflito com o Wi-Fi).

// ============================================================
//  WI-FI (ESP32 como Access Point)
// ============================================================
#define AP_SSID            "BAFOMETRO"
#define AP_PASSWORD         "bafometro123"   // mínimo 8 caracteres, ou "" para rede aberta
#define AP_MAX_CONNECTIONS  4

// ============================================================
//  MQ-3 - AQUECIMENTO E LEITURA
// ============================================================
// Datasheet recomenda "burn-in" de várias horas na primeira vez que o sensor
// é ligado (uma única vez na vida do sensor). O tempo abaixo é o
// pré-aquecimento feito a CADA vez que o equipamento liga, para estabilizar
// a leitura antes de usar.
#define WARMUP_TIME_MS          (60UL * 1000UL)   // 60s - ajuste conforme necessário

// Janela de amostragem quando a pessoa sopra no sensor
#define TEST_SAMPLING_TIME_MS   (5UL * 1000UL)    // duração padrão (5s); o site pode mudar a cada teste
#define TEST_MIN_SEC            2                 // limites aceitos pelo campo "tempo de medição" do site
#define TEST_MAX_SEC            30
#define TEST_SAMPLE_INTERVAL_MS 50                // intervalo entre amostras

// Cada "amostra" é a média de várias leituras do ADC (reduz ruído elétrico)
#define MQ3_ADC_OVERSAMPLE      8
// O pico do teste é calculado sobre a média móvel das últimas N amostras,
// para que uma única leitura com ruído não vire o resultado
// (4 amostras x 50 ms = janela de 200 ms)
#define MQ3_PEAK_SMOOTHING      4

// Resolução do ADC do ESP32 (12 bits = 0-4095) e tensão de referência
#define ADC_RESOLUTION      4095.0
#define ADC_VREF            3.3

// --- Curva do MQ-3 -------------------------------------------------------
// A conversão "raw ADC -> ppm reais de álcool" exige calibração com gás de
// concentração conhecida (equipamento de bancada específico), o que foge do
// escopo de firmware. O que este código faz é converter para TENSÃO e depois
// para um "nível relativo" (0.0 a 1.0) e uma categoria, usando limiares de
// tensão. Ajuste MQ3_VOLTAGE_MIN/MAX e os limiares de categoria testando o
// sensor com álcool em gel, bafo, etc., e comparando com um bafômetro de
// referência, se quiser aumentar a precisão.
#define MQ3_VOLTAGE_BASELINE   0.20   // tensão aprox. em ar limpo (valor reserva, ver abaixo)
#define MQ3_VOLTAGE_MAX        2.4    // tensão considerada "nível máximo" da escala (com divisor 10k/10k no AOUT, máx. ~2,5V no pino)

// Baseline automático: nos últimos segundos do aquecimento o firmware mede a
// tensão em ar limpo e usa essa média como baseline (o MQ-3 varia bastante
// com temperatura/umidade). Se a medida sair fora da faixa abaixo (ex.:
// alguém soprando durante o aquecimento ou sensor desconectado), usa
// MQ3_VOLTAGE_BASELINE.
#define MQ3_AUTO_BASELINE          1
#define MQ3_BASELINE_WINDOW_MS     (10UL * 1000UL)  // últimos 10s do warmup
#define MQ3_BASELINE_MIN_VALID     0.02
#define MQ3_BASELINE_MAX_VALID     1.50

// Limiares de categoria (em tensão, após subtrair o baseline)
#define MQ3_THRESHOLD_ATENCAO  0.35
#define MQ3_THRESHOLD_ALTERADO 0.75

// --- Modo de calibração --------------------------------------------------
// Deixe em 1 enquanto estiver calibrando o MQ-3 (imprime raw/tensão no
// Serial Monitor continuamente, ignorando o warmup). Volte pra 0 e regrave
// antes de usar o bafômetro normalmente.
#define CALIBRATION_MODE 0
#define CALIBRATION_PRINT_INTERVAL_MS 300

// ============================================================
//  BATERIA - DIVISOR DE TENSÃO E TABELA DE CALIBRAÇÃO
// ============================================================
// 1 = monta o circuito com LiPo + divisor no GPIO36: lê, mostra no OLED e no site.
// 0 = versão alimentada por USB/fonte, sem bateria: nada é lido nem mostrado.
#define BATTERY_ENABLED 0

// FATOR DO DIVISOR DE TENSÃO
// Ex: se o divisor é R1 (para o + da bateria) e R2 (para o GND), com o ponto
// médio indo pro ADC:
//   V_adc = V_bateria * R2 / (R1 + R2)
//   BATTERY_DIVIDER_RATIO = (R1 + R2) / R2
// Coloque aqui o valor teórico e depois AJUSTE-O na calibração de bancada
// (ver README, seção "Calibração da bateria").
#define BATTERY_DIVIDER_RATIO   2.0   // exemplo: R1=R2 -> divide por 2, então ratio=2.0

// Fator de correção fino, obtido comparando a leitura da ESP32 com a
// tensão real aplicada pela fonte de bancada. Comece em 1.0 e ajuste.
#define BATTERY_CALIBRATION_FACTOR  1.0

// Quantas amostras de ADC são feitas a cada leitura de bateria, para
// suavizar ruído
#define BATTERY_ADC_SAMPLES   16

// TABELA DE FAIXAS (voltagem -> percentual), do maior para o menor.
// Preencha/ajuste estes pontos aplicando cada tensão na fonte de bancada no
// lugar da bateria e conferindo se BATTERY_CALIBRATION_FACTOR está fazendo a
// ESP32 reportar a mesma tensão da fonte. Os percentuais abaixo seguem uma
// curva típica de descarga de LiPo 1S (3.7V nominal) - ajuste se sua bateria
// for diferente.
struct BatteryPoint {
  float voltage;
  uint8_t percentage;
};

static const BatteryPoint BATTERY_TABLE[] = {
  {4.20, 100},
  {4.00,  90},
  {3.90,  80},
  {3.80,  70},
  {3.70,  60},
  {3.60,  50},
  {3.50,  40},
  {3.40,  30},
  {3.30,  20},
  {3.20,  10},
  {3.00,   0},
};
static const int BATTERY_TABLE_SIZE = sizeof(BATTERY_TABLE) / sizeof(BatteryPoint);

// ============================================================
//  HISTÓRICO (SPIFFS)
// ============================================================
// Um registro JSON por linha (JSON Lines). O arquivo antigo (/history.json,
// um único array) é convertido automaticamente no primeiro boot.
#define HISTORY_FILE_PATH         "/history.jsonl"
#define LEGACY_HISTORY_FILE_PATH  "/history.json"
#define MAX_HISTORY_RECORDS  500   // registros mantidos (~120 bytes cada no SPIFFS)
#define HISTORY_TRIM_SLACK    20   // só reescreve o arquivo ao passar MAX + isto

// ============================================================
//  DISPLAY - INTERVALO DE ATUALIZAÇÃO
// ============================================================
#define DISPLAY_UPDATE_INTERVAL_MS  250

// Nomes maiores que isso são cortados na tela de resultado do OLED
// ("Nome: " + 15 caracteres = 21 caracteres = 126 px)
#define OLED_NAME_MAX_CHARS  15

// ============================================================
//  RESULTADO
// ============================================================
#define RESULT_DISPLAY_TIME_MS (10UL * 1000UL) // volta pro READY sozinho depois disso
