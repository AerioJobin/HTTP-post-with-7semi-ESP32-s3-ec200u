/**
 * Project: 7Semi ESP32-S3 EC200U Professional HTTP POST
 * Description: Interactive tool for sending 4G LTE data payloads.
 */

#define MODEM_RX 12   // Internal link [cite: 841, 912]
#define MODEM_TX 13   // Internal link [cite: 841, 914]
#define MODEM_PWR 10  // 4G ON/OFF Control [cite: 841, 918]

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // Initialize Hardware Serial 1 for the EC200U Modem [cite: 745, 970]
  Serial1.begin(115200, SERIAL_8N1, MODEM_RX, MODEM_TX);

  // Power on the modem [cite: 918, 1213]
  pinMode(MODEM_PWR, OUTPUT);
  digitalWrite(MODEM_PWR, HIGH);
  delay(1000); 
  digitalWrite(MODEM_PWR, LOW);

  displayGuide();
}

void displayGuide() {
  Serial.println(F("\n=============================================="));
  Serial.println(F("   7SEMI HTTP POST STEP-BY-STEP GUIDE"));
  Serial.println(F("=============================================="));
  Serial.println(F("STEP 1: Check SIM Status (Type 'C')"));
  Serial.println(F("STEP 2: Check Network Signal (Type 'S')"));
  Serial.println(F("STEP 3: Activate Data Context (Type 'A')"));
  Serial.println(F("STEP 4: Execute HTTP POST (Type 'P')"));
  Serial.println(F("----------------------------------------------"));
  Serial.println(F("OTHER: H = Hangup | V = Set Volume | M = Menu"));
  Serial.println(F("==============================================\n"));
}

void loop() {
  if (Serial1.available()) {
    String response = Serial1.readString();
    Serial.print(F("MODEM >> "));
    Serial.println(response);
  }

  if (Serial.available()) {
    char input = toupper(Serial.read());
    
    switch (input) {
      case 'C': 
        Serial.println(F("[Action] Checking SIM..."));
        Serial1.println("AT+CPIN?"); // [cite: 760, 1267]
        break;
      case 'S': 
        Serial.println(F("[Action] Checking Signal Strength..."));
        Serial1.println("AT+CSQ"); // [cite: 1211, 1267]
        break;
      case 'A': 
        Serial.println(F("[Action] Activating Data Gateway..."));
        Serial1.println("AT+QIACT=1"); // [cite: 723, 1267]
        break;
      case 'P': 
        startHttpPost(); 
        break;
      case 'M': 
        displayGuide(); 
        break;
    }
  }
}

void startHttpPost() {
  Serial.println(F("[Action] Starting POST Sequence..."));
  
  // Step A: Set URL (Length 23 characters for example)
  Serial1.println("AT+QHTTPURL=23,80"); // [cite: 723, 1267]
  delay(500);
  Serial1.print("http://your-api-url.com");
  delay(1000);

  // Step B: Send JSON Data
  String data = "{\"sensor\":\"ESP32S3\",\"status\":\"OK\"}";
  Serial1.print("AT+QHTTPPOST=");
  Serial1.print(data.length());
  Serial1.println(",80,80"); // [cite: 723, 1267]
  delay(500);
  Serial1.print(data);
  
  Serial.println(F("[!] Data transmitted. Check Modem response for status."));
}