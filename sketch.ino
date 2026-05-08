/* * Tugas UTS - Sistem Monitoring Infrastruktur & Lingkungan
 * Nama : [ANNISAH_ISNAINI]
 * NIM  : [2522045]
 */

#define PIN_PH 32      
#define PIN_GAS 34     
#define LED_ALARM 12   
#define LED_NORMAL 14  

void setup() {
  Serial.begin(115200);
  
  pinMode(LED_ALARM, OUTPUT);
  pinMode(LED_NORMAL, OUTPUT);
  
  Serial.println("--- Sistem Monitoring Aktif ---");
}

void loop() {
  // Ambil data dari sensor analog
  int valPH = analogRead(PIN_PH);
  int valGas = analogRead(PIN_GAS);

  // Mapping ke nilai asli (pH 0-14, Gas 0-100%)
  float ph_fix = (valPH / 4095.0) * 14.0;
  float gas_pct = (valGas / 4095.0) * 100.0;

  // Print ke serial monitor untuk monitoring
  Serial.print("Data pH: ");
  Serial.print(ph_fix, 1);
  Serial.print(" | Polusi Gas: ");
  Serial.print(gas_pct, 0);
  Serial.println("%");

  // Logika peringatan dini
  // Alarm bunyi jika pH tidak ideal atau ada kebocoran gas > 30%
  if ((ph_fix < 6.0 || ph_fix > 9.0) || gas_pct > 30.0) {
    digitalWrite(LED_ALARM, HIGH);
    digitalWrite(LED_NORMAL, LOW);
    Serial.println(">>> ALERT: LINGKUNGAN TIDAK SEHAT <<<");
  } else {
    digitalWrite(LED_ALARM, LOW);
    digitalWrite(LED_NORMAL, HIGH);
    Serial.println(">>> Kondisi: Normal <<<");
  }
  
  delay(1800);
}
