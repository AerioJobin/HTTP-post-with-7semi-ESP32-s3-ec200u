/**
 * Project: 7Semi ESP32-S3 EC200U Professional Controller
 * Features: Diagnostics, Voice Dialing, HTTP POST, and Power Auto-Recovery
 */

#define MODEM_RX 12   // Internal link: ESP32 RX1 -> EC200U TX
#define MODEM_TX 13   // Internal link: ESP32 TX1 -> EC200U RX
#define MODEM_PWR 10  // GPIO 10 controls EC200U 4G ON/OFF

unsigned long lastSignalCheck = 0;

void setup() {
  Serial.begin(115200); // USB CDC Serial
  while (!Serial);

  // Initialize Hardware Serial 1 for the EC200U Modem
  // Baud rate typically 115200 for the Main UART
  Serial1.begin(115200, SERIAL_8N1, MODEM_RX, MODEM_TX);

  Serial.println(F("--- System Initializing ---"));
  powerOnModem();
  displayMenu();
}

void powerOnModem() {
  Serial.println(F("[!] Pulsing Power Key (GPIO 10)..."));
  pinMode(MODEM_PWR, OUTPUT);
  digitalWrite(MODEM_PWR, HIGH);
  delay(1000); // 1-second pulse to wake the EC200U
  digitalWrite(MODEM_PWR, LOW);
  Serial.println(F("[!] Waiting for modem RDY status..."));
}

void displayMenu() {
  Serial.println(F("\n=============================================="));
  Serial.println(F("   7SEMI EC200U INTERACTIVE CONSOLE"));
  Serial.println(F("=============================================="));
  Serial.println(F("DIAGNOSTICS:"));
  Serial.println(F("  S -> Check Signal & Registration"));
  Serial.println(F("  C -> Check SIM Status"));
  Serial.println(F("COMMUNICATION:"));
  Serial.println(F("  D[number] -> Voice Call (e.g., D9863074332)"));
  Serial.println(F("  H -> Hang Up Current Call"));
  Serial.println(F("DATA:"));
  Serial.println(F("  A -> Activate Internet Context (PDP)"));
  Serial.println(F("  P -> Perform HTTP POST Request"));
  Serial.println(F("==============================================\n"));
}

void loop() {
  // Listen for Modem Responses
  if (Serial1.available()) {
    String response = Serial1.readString();
    Serial.print(F("MODEM >> "));
    Serial.print(response);

    // AUTO-RECOVERY: Detect if modem shut down due to power drop
    if (response.indexOf("POWERED DOWN") >= 0) {
      Serial.println(F("\n[CRITICAL] Modem shut down. Check Power Source!"));
      Serial.println(F("[Action] Re-powering modem now..."));
      powerOnModem();
    }
  }

  // Handle User Input from Serial Monitor
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.length() == 0) return;
    
    char cmd = toupper(input[0]);

    switch (cmd) {
      case 'S':
        Serial.println(F("[Action] Requesting Signal (CSQ) and Network (CREG)..."));
        Serial1.println("AT+CSQ");   
        delay(100);
        Serial1.println("AT+CREG?"); 
        break;

      case 'C':
        Serial.println(F("[Action] Checking SIM..."));
        Serial1.println("AT+CPIN?");
        break;

      case 'A':
        Serial.println(F("[Action] Activating Data Gateway..."));
        Serial1.println("AT+QIACT=1"); 
        break;

      case 'P':
        executeHttpPost();
        break;

      case 'D': {
        String num = input.substring(1);
        Serial.println("Dialing Voice Call: " + num);
        Serial1.println("ATD" + num + ";"); 
        break;
      }

      case 'H':
        Serial1.println("ATH"); 
        break;

      default:
        displayMenu();
        break;
    }
  }
}

void executeHttpPost() {
  Serial.println(F("[Action] Initializing HTTP POST Sequence..."));
  
  // URL length must match characters (e.g., http://your-api-url.com is 23 chars)
  Serial1.println("AT+QHTTPURL=23,80"); 
  delay(500);
  Serial1.print("http://your-api-url.com");
  delay(1000);

  String body = "{\"sensor\":\"ESP32S3\",\"status\":\"online\"}";
  
  Serial1.print("AT+QHTTPPOST=");
  Serial1.print(body.length());
  Serial1.println(",80,80");
  delay(500);
  Serial1.print(body);
  
  Serial.println(F("[!] Data transmitted. Wait for MODEM response."));
}